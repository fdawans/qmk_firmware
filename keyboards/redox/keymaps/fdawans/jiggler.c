// Human-like mouse jiggler (see jiggler.h).
// Ideas taken from open-source jigglers: random pauses instead of a fixed period, short
// eased movements made of small steps with a little jitter, occasional scroll, and a bias
// back towards the starting point so the cursor never drifts off to a screen edge.
#include "jiggler.h"
#include <stdlib.h>

#define IDLE_MIN_MS 15000 // pause between bursts of activity
#define IDLE_MAX_MS 90000
#define GAP_MIN_MS 150 // pause between moves inside a burst
#define GAP_MAX_MS 1200
#define STEP_MS 12          // one mouse report every 12 ms while moving (~80 Hz)
#define MAX_DRIFT 250       // px from the start point before moves are pulled back
#define FIRST_DELAY_MS 3000 // first burst a few seconds after switching on

// Desktop click routine. Set JG_CLICKS to 0 to disable it.
// Risk: the keyboard cannot see the screen. If a window stays visible after Win+M (always-on-top
// window, dialog, full-screen app, remote desktop), the click lands near that window's top-right
// corner, which is where its Close button is.
#define JG_CLICKS 1
#define CLICK_MIN_MS 600000UL  // 10 min
#define CLICK_MAX_MS 1200000UL // 20 min
#define CORNER_REPORTS 40      // big moves to reach the top-right corner
#define CORNER_IN_PX 40        // then move this far back in (left and down)

typedef enum { JG_OFF, JG_WAIT, JG_MOVE, JG_SCROLL_BACK, JG_C_MIN, JG_C_CORNER, JG_C_IN, JG_C_CLICK, JG_C_RESTORE } jg_state_t;

static jg_state_t state = JG_OFF;
static uint32_t   next_at;
static uint8_t    moves_left; // moves left in the current burst
static int16_t    tgt_x, tgt_y; // current move, relative
static int16_t    sent_x, sent_y; // part of it already sent
static uint8_t    step, steps;
static int16_t    drift_x, drift_y; // net offset since switching on
static int8_t     scroll_back; // wheel amount to undo
static uint32_t   click_at;    // when the next desktop click is due
static bool       minimized;   // windows currently minimised by us
static uint8_t    corner_left;

static uint32_t rnd(uint32_t lo, uint32_t hi) {
    // rand() only goes up to 32767 on AVR and Windows: combine two calls for long ranges
    uint32_t r = ((uint32_t)rand() << 15) ^ (uint32_t)rand();
    return lo + r % (hi - lo + 1);
}

static bool chance(uint8_t one_in) {
    return rand() % one_in == 0;
}

static bool due(uint32_t now) {
    return (int32_t)(now - next_at) >= 0; // safe across timer wrap-around
}

static int16_t pick_axis(int16_t dist, int16_t drift) {
    int16_t v = (int16_t)rnd(0, (uint32_t)dist);
    if (drift > MAX_DRIFT) return (int16_t)-v; // too far right/down: come back
    if (drift < -MAX_DRIFT) return v;
    return chance(2) ? v : (int16_t)-v;
}

static void plan_move(void) {
    // Mostly small drifts, sometimes a bigger move
    int16_t dist = chance(5) ? (int16_t)rnd(60, 180) : (int16_t)rnd(6, 40);
    tgt_x  = pick_axis(dist, drift_x);
    tgt_y  = pick_axis(dist, drift_y);
    sent_x = sent_y = 0;
    step   = 0;
    int16_t span = (tgt_x < 0 ? -tgt_x : tgt_x) + (tgt_y < 0 ? -tgt_y : tgt_y);
    steps  = (uint8_t)(span / 6);
    if (steps < 6) steps = 6;
    if (steps > 40) steps = 40;
}

// Smoothstep easing in integers: position after i of n steps = total * (3i^2 n - 2i^3) / n^3
static int16_t eased(int16_t total, uint8_t i, uint8_t n) {
    int32_t ii = i, nn = n;
    return (int16_t)((int32_t)total * (3 * ii * ii * nn - 2 * ii * ii * ii) / (nn * nn * nn));
}

static void start_burst(uint32_t now) {
    moves_left = (uint8_t)rnd(1, 3);
    plan_move();
    state   = JG_MOVE;
    next_at = now;
}

static void end_burst(uint32_t now) {
    if (chance(4)) jg_quiet_key();
    if (chance(5)) {
        // scroll a notch or two, then scroll back a moment later
        int8_t w = (int8_t)rnd(1, 2);
        if (chance(2)) w = (int8_t)-w;
        jg_mouse(0, 0, w);
        scroll_back = (int8_t)-w;
        state       = JG_SCROLL_BACK;
        next_at     = now + rnd(400, 1500);
        return;
    }
    state   = JG_WAIT;
    next_at = now + rnd(IDLE_MIN_MS, IDLE_MAX_MS);
}

void jiggler_toggle(uint32_t now) {
    if (state != JG_OFF) {
        jiggler_stop();
        return;
    }
    srand((unsigned)now);
    drift_x = drift_y = 0;
    minimized = false;
    click_at  = now + rnd(CLICK_MIN_MS, CLICK_MAX_MS);
    state   = JG_WAIT;
    next_at = now + FIRST_DELAY_MS;
}

void jiggler_stop(void) {
    if (state == JG_SCROLL_BACK) jg_mouse(0, 0, scroll_back); // leave the page where it was
    if (minimized) jg_restore_all();                          // give the windows back
    minimized = false;
    state     = JG_OFF;
}

bool jiggler_is_on(void) {
    return state != JG_OFF;
}

void jiggler_task(uint32_t now) {
    if (state == JG_OFF || !due(now)) return;

    switch (state) {
        case JG_WAIT:
#if JG_CLICKS
            if ((int32_t)(now - click_at) >= 0) {
                jg_minimize_all();
                minimized = true;
                state     = JG_C_MIN;
                next_at   = now + 800; // let the windows minimise
                break;
            }
#endif
            start_burst(now);
            break;

        case JG_C_MIN:
            corner_left = CORNER_REPORTS;
            state       = JG_C_CORNER;
            next_at     = now;
            break;

        case JG_C_CORNER: // push to the top-right corner (the screen edge stops the cursor)
            jg_mouse(127, -127, 0);
            next_at = now + 8;
            if (--corner_left == 0) {
                state   = JG_C_IN;
                next_at = now + rnd(200, 500);
            }
            break;

        case JG_C_IN: // step back in from the corner, onto the empty desktop
            jg_mouse(-CORNER_IN_PX, CORNER_IN_PX, 0);
            state   = JG_C_CLICK;
            next_at = now + rnd(300, 700);
            break;

        case JG_C_CLICK:
            jg_click();
            state   = JG_C_RESTORE;
            next_at = now + rnd(400, 900);
            break;

        case JG_C_RESTORE:
            jg_restore_all();
            minimized = false;
            drift_x = drift_y = 0; // new resting point
            click_at = now + rnd(CLICK_MIN_MS, CLICK_MAX_MS);
            state    = JG_WAIT;
            next_at  = now + rnd(IDLE_MIN_MS, IDLE_MAX_MS);
            break;

        case JG_MOVE: {
            step++;
            int16_t x  = eased(tgt_x, step, steps);
            int16_t y  = eased(tgt_y, step, steps);
            int8_t  dx = (int8_t)(x - sent_x);
            int8_t  dy = (int8_t)(y - sent_y);
            sent_x = x;
            sent_y = y;
            // a hand is never perfectly straight: add a 1 px wobble now and then
            if (step < steps && chance(4)) {
                if (chance(2)) dx = (int8_t)(dx + (chance(2) ? 1 : -1));
                else dy = (int8_t)(dy + (chance(2) ? 1 : -1));
            }
            if (dx || dy) {
                jg_mouse(dx, dy, 0);
                drift_x += dx;
                drift_y += dy;
            }
            if (step >= steps) {
                if (--moves_left > 0) {
                    plan_move();
                    next_at = now + rnd(GAP_MIN_MS, GAP_MAX_MS);
                } else {
                    end_burst(now);
                }
            } else {
                next_at = now + STEP_MS + rnd(0, 6);
            }
            break;
        }

        case JG_SCROLL_BACK:
            jg_mouse(0, 0, scroll_back);
            scroll_back = 0;
            state       = JG_WAIT;
            next_at     = now + rnd(IDLE_MIN_MS, IDLE_MAX_MS);
            break;

        default:
            break;
    }
}
