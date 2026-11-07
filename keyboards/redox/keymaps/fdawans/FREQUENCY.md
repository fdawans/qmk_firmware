# Character frequency notes (for layout decisions)

French letter numbers are measured (source below). English numbers and all symbol statements are
approximate/qualitative: no complete symbol-frequency table could be retrieved (the Xah Lee page failed to load).
For your own mix of French/English/SQL, measure it:
`python symbol_freq.py <your project folder> sql py md`.

## French letters (measured: sttmedia.com, 1.7M characters of mixed literary text; letters only)
E 15.10, A 8.13, S 7.91, T 7.11, I 6.94, R 6.43, N 6.42, U 6.05, L 5.68, O 5.27, D 3.55, M 3.23, C 3.15,
P 3.03, **É 2.13**, V 1.83, H 1.08, G 0.97, F 0.96, B 0.93, Q 0.89, J 0.71, **À 0.54**, X 0.42, **È 0.35**,
Ê 0.24, Z 0.21, Y 0.19, K 0.16, Ô 0.07, Û 0.05, W 0.04, Â 0.03, Î 0.03, Ù 0.02, Ë/Œ 0.01, Ç/Ï < 0.01.
(The page counts uppercase forms; punctuation, digits and spaces are not on it.)

## English letters (approximate, widely published)
e 12.7, t 9.1, a 8.2, o 7.5, i 7.0, n 6.7, s 6.3, h 6.1, r 6.0, d 4.3, l 4.0, c 2.8, u 2.8, m 2.4, w 2.4,
f 2.2, g 2.0, y 2.0, p 1.9, b 1.5, v 1.0, k 0.8, j 0.15, x 0.15, q 0.10, z 0.07.

## Symbols
- French text: comma and period lead; the apostrophe is also very frequent (l', d', j', qu', n', s',
  c', m', t'), at a share comparable to é. Not measured by the searches, so check with your own files.
- Code: parentheses and comma lead; then `.`, `=`, `_`, `'`, `"`, `:`, then brackets and braces.
  SQL/dbt adds `*`, `{ }` (Jinja `{{ }}`, `{% %}`), `%`; BigQuery pipe syntax uses `|>`.
- Rare in both (published studies): `& < % @ # ^ backtick ~`.

## Implications for this keymap
- `é` (2.13%) is the 15th most frequent French letter, more than v, h, g, f, b, q, j; `à` and `è` rank above x, z, y, k.
- The apostrophe is probably more frequent than `&`, `"`, `@`, `#`, `%` and should be at least as
  easy as `é`: consider keeping it on BASE above the thumbs, not on SYM.
- AZERTY puts Z, Q, W, X on prime top/home keys although they are rare: keep (standard) or revisit later.

## Sources
- https://www.sttmedia.com/characterfrequency-french (French letters incl. accents)
- https://www.wikipedia.org/wiki/Letter_frequency
- https://www.cryptogram.org/downloads/LANAKI%20Crypto%20Lessons/LESSON7.pdf (French letter counts)
- https://backiee.wasmer.app/http_xahlee_info/comp/computer_language_char_distribution_html (code characters)
- https://docs.rs/crate/symfreq/latest (symbol-frequency tool, sample output)

## Layout check (French letter shares per BASE row, from the table above)
- Top row (A Z E R T Y U I O P): 58.5% of letters. Home row (Q S D F G H J K L M): 25.1%. Bottom row: 12.8%.
  AZERTY puts E, A, T, I, R, U, O on the top row and rare Q, F, G, H, J, K on the home row. Kept on purpose (standard layout).
- é (2.13%) on the bottom row next to the right thumb: OK, it is more frequent than v, h, g, f, b, q, j.
- à (0.54%) on SYM home pinky, è (0.35%) on BASE bottom row: proportionate.
- Prime BASE symbols , . ' ? match the most frequent punctuation in French text and SQL strings.
- SYM home rows hold = _ - * + $ & % and " (swapped with the rare #). - is also on BASE next to M.
