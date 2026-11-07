// PC simulation of jiggler.c (not part of the firmware).
// Build and run (QMK MSYS):  gcc -O2 -o jiggler_sim jiggler_sim.c jiggler.c && ./jiggler_sim
// Simulates one hour on a 1920x1080 screen with a 1 ms clock and checks the behaviour.
#include <stdio.h>
#include <stdlib.h>
#include "jiggler.h"

#define SCREEN_W 1920
#define SCREEN_H 1080

static uint32_t now;
static long     reports, quiet_keys, scroll_events, wheel_sum, max_step, edge_hits;
static long     cur_x = SCREEN_W / 2, cur_y = SCREEN_H / 2;
static uint32_t last_activity, gap_min = 0xFFFFFFFF, gap_max;
static long     bursts;
static int      trace = 12;
static int      win_minimized, bad_clicks, double_minimize;
static long     clicks, minimizes, restores, click_x, click_y;
static uint32_t last_click, click_gap_min = 0xFFFFFFFF;

static void activity(void) {
    if (last_activity && now - last_activity > 5000) { // a new burst after a pause
        uint32_t gap = now - last_activity;
        if (gap < gap_min) gap_min = gap;
        if (gap > gap_max) gap_max = gap;
        bursts++;
    }
    if (!last_activity) bursts++;
    last_activity = now;
}

void jg_mouse(int8_t dx, int8_t dy, int8_t wheel) {
    reports++;
    cur_x += dx;
    cur_y += dy;
    // the screen edge stops the cursor, like on a real PC
    if (cur_x < 0 || cur_x >= SCREEN_W || cur_y < 0 || cur_y >= SCREEN_H) {
        if (!win_minimized) edge_hits++; // only expected during the corner push
        cur_x = cur_x < 0 ? 0 : cur_x >= SCREEN_W ? SCREEN_W - 1 : cur_x;
        cur_y = cur_y < 0 ? 0 : cur_y >= SCREEN_H ? SCREEN_H - 1 : cur_y;
    }
    if (!win_minimized) { // normal moves must stay small; the corner push is allowed to be big
        if (abs(dx) > max_step) max_step = abs(dx);
        if (abs(dy) > max_step) max_step = abs(dy);
    }
    if (wheel) {
        scroll_events++;
        wheel_sum += wheel;
    }
    if (trace > 0) {
        trace--;
        printf("  t=%7.3fs  dx=%3d dy=%3d wheel=%2d  cursor=(%ld,%ld)\n", now / 1000.0, dx, dy, wheel, cur_x, cur_y);
    }
    activity();
}

void jg_quiet_key(void) {
    quiet_keys++;
    activity();
}

void jg_minimize_all(void) {
    if (win_minimized) double_minimize++;
    win_minimized = 1;
    minimizes++;
    activity();
}

void jg_restore_all(void) {
    win_minimized = 0;
    restores++;
    activity();
}

void jg_click(void) {
    if (!win_minimized) bad_clicks++; // a click must only happen on the bare desktop
    if (last_click && now - last_click < click_gap_min) click_gap_min = now - last_click;
    last_click = now;
    click_x    = cur_x;
    click_y    = cur_y;
    clicks++;
    activity();
}

int main(void) {
    int failures = 0;
    now = 1000;
    jiggler_toggle(now);
    printf("First reports:\n");
    for (; now < 1000 + 3600UL * 1000; now++) jiggler_task(now);

    printf("\nOne simulated hour on a %dx%d screen:\n", SCREEN_W, SCREEN_H);
    printf("  bursts of activity : %ld\n", bursts);
    printf("  pause between bursts: %.1f s .. %.1f s\n", gap_min / 1000.0, gap_max / 1000.0);
    printf("  mouse reports      : %ld (largest normal step %ld px)\n", reports, max_step);
    printf("  screen-edge hits   : %ld outside the corner push\n", edge_hits);
    printf("  scroll events      : %ld, net wheel %ld (0 = page put back)\n", scroll_events, wheel_sum);
    printf("  quiet F15 taps     : %ld\n", quiet_keys);
    printf("  desktop clicks     : %ld (minimise %ld, restore %ld), last at (%ld,%ld) = %ld px from the top-right\n",
           clicks, minimizes, restores, click_x, click_y, (SCREEN_W - 1 - click_x) + click_y);
    if (clicks > 1) printf("  shortest click gap : %.1f min\n", click_gap_min / 60000.0);

    if (bursts < 30 || bursts > 260) { printf("FAIL: burst count out of range\n"); failures++; }
    if (gap_min < 15000 || gap_max > 92000) { printf("FAIL: pause outside 15-90 s\n"); failures++; }
    if (gap_max < 70000) { printf("FAIL: long pauses never happen (random range too small?)\n"); failures++; }
    if (max_step > 20) { printf("FAIL: a normal step is too jumpy\n"); failures++; }
    if (edge_hits > 20) { printf("FAIL: cursor keeps hitting the screen edge\n"); failures++; }
    if (clicks < 2 || clicks > 6) { printf("FAIL: expected 3-6 desktop clicks per hour\n"); failures++; }
    if (bad_clicks) { printf("FAIL: %d click(s) while windows were not minimised\n", bad_clicks); failures++; }
    if (double_minimize) { printf("FAIL: minimised twice without restoring\n"); failures++; }
    if (clicks > 1 && click_gap_min < 600000) { printf("FAIL: clicks closer than 10 min\n"); failures++; }
    if (clicks && (SCREEN_W - 1 - click_x != 40 || click_y != 40)) { printf("FAIL: click not 40 px in from the corner\n"); failures++; }

    // Stopping must put back a pending scroll, restore windows and stop all output
    jiggler_stop();
    long before = reports;
    for (uint32_t end = now + 120000; now < end; now++) jiggler_task(now);
    if (reports != before || jiggler_is_on()) { printf("FAIL: output after stop\n"); failures++; }
    if (wheel_sum != 0) { printf("FAIL: scroll not restored (net %ld)\n", wheel_sum); failures++; }
    if (win_minimized) { printf("FAIL: windows left minimised after stop\n"); failures++; }

    // Stopping in the middle of a click routine must restore the windows
    now += 1000;
    jiggler_toggle(now);
    while (!win_minimized) jiggler_task(now++);
    for (int i = 0; i < 300; i++) jiggler_task(now++); // part-way through the corner push
    jiggler_stop();
    if (win_minimized) { printf("FAIL: stop during the click routine left windows minimised\n"); failures++; }

    // Timer wrap-around (32-bit ms counter wraps after ~49 days)
    now = 0xFFFFFFFFUL - 10000;
    jiggler_toggle(now);
    before = reports;
    for (int i = 0; i < 200000; i++, now++) jiggler_task(now);
    jiggler_stop();
    if (reports == before) { printf("FAIL: nothing happened across the timer wrap\n"); failures++; }

    printf(failures ? "\n%d check(s) FAILED\n" : "\nAll checks passed\n", failures);
    return failures != 0;
}
