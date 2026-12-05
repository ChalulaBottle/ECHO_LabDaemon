# ECHO usage screen (replaces the upstream Clawdmeter usage layout)

Operator, 2026-12-04: approved replacing the usage screen (upstream layout: orange Clawd icon in the corner,
serif "Usage" title, green or orange bars, the orange "Baking..." spinner line) with the ECHO format from the
profile review mockup (section 2), and said "flash it". The board was not plugged in, so this build is
prepared for the flash, not flashed. A new way of measuring usage comes later: the data fields stay the
same (current percent, current reset, weekly percent, weekly reset).

## RESUME STATE

- **Status:** BUILT, NOT FLASHED (2026-12-04). lcd_4 builds: Flash 8,224,639 of 8,257,536 bytes (99.6 percent,
  32,897 left; the plans give 9,365 left for the flashed build, not rebuilt here; the Clawd logo arrays and the spinner words are gone), RAM 125,060.
  amoled_216 (same large layout) builds: Flash 3,293,983 of 3,342,336 (98.6 percent). waveshare_amoled_216_c6 (the second board) was not built. Nothing flashed. Flash from this worktree, not the main checkout (still on release/increment-4, the old screen).
- **Exact next action:** plug the 4 inch board in and flash it (command below), then `stats` on serial and
  the device capture.
- **What changed on screen:** the orange Clawd icon is gone; the teal "echo idle" creature (20 cell lattice at
  3 px, 60 px, its own frames and holds, painted by `splash_paint_frame`, not the one mini creature) sits top
  left with "USAGE" (white) and "ECHO LABDAEMON" (grey) beside it in spaced uppercase DejaVu Sans Mono 18.
  Two cards (CURRENT, WEEKLY): near black fill 0x06090b, 1 px rim 0x1f2a2d, square corners, the percent in
  Mono 32 white, the label grey spaced uppercase on its baseline at the right, an 8 px bar teal 0x35e0c0 on
  track 0x11191b (teal at every level: no green, amber or red), "Resets in ..." grey Mono 18. The foot: six
  braille cells drawn as teal dots (the echoclub.org line, U+2827 2801 2813 280A 281D 281B) and "ECHO" in teal.
  The "Baking..." spinner line and its word list are removed. The pairing hint and the idle view are restyled
  in the same lettering ("TO PAIR", "WAITING FOR DATA"); the agents tag on the current card is grey.
- **Behaviour changes to know:** the daemon's clock no longer replaces the title (USAGE stays); the clock still
  feeds the morning coffee pick. The enterprise pace words lost their colours. The splash's agent badge (on the
  creature screen, not this one) is unchanged. Mono comes only in 18 and 32 px, so the small lettering is
  larger than the mockup's 11 to 15 px.
- **Branch:** `feat/echo-usage-screen`, from `release/increment-4` at 7a6eb9d. The 4 inch board was last
  flashed from 1b15905 (2026-10-28, the 131 row table); 1b15905 is an ancestor of 7a6eb9d and
  `git diff 1b15905 7a6eb9d -- firmware` is empty, so the firmware base is exactly what the board runs.
- **Files:** `firmware/src/ui.cpp` (usage screen), `firmware/src/theme.h` (ECHO tokens), `firmware/src/splash.cpp` and `splash.h` (paint one
  frame of a named creature into a caller's RGB565 buffer, so ui.cpp never includes the 12 MB table header).
- **Build:** from `firmware`, `$env:PLATFORMIO_OFFLINE = "1"`, then
  `& "$env:USERPROFILE\.platformio\penv\Scripts\pio.exe" run -e waveshare_lcd_4` (and `-e waveshare_amoled_216`,
  which shares the large layout). lcd_4 had 9,365 bytes of app partition left before this change.
- **Flash (not done yet):** plug the board in and find its port first:
  `Get-PnpDevice -PresentOnly | Where-Object InstanceId -match 'VID_303A' | Select FriendlyName, InstanceId`
  (the native USB JTAG and serial; it has been COM11, and the port has dropped and come back on another number
  before). Then from `firmware` in this branch's checkout: `$env:PLATFORMIO_OFFLINE = "1"`;
  `& "$env:USERPROFILE\.platformio\penv\Scripts\pio.exe" run -e waveshare_lcd_4 -t upload --upload-port COM11`
  (put the real port in place of COM11).
  If the upload does not take, hold BOOT while plugging in USB (download mode) and run it again. NVS keeps its
  place in max_app_8MB, so the Bluetooth bond and brightness survive; no re-pair expected.
- **Verification:** serial 115200, `stats` toggles to the usage screen (the cards show only while the BLE link is up and the tray is sending usage; otherwise TO PAIR or WAITING FOR DATA, so run the tray for the capture); check the teal creature top left,
  "USAGE" and "ECHO LABDAEMON", two cards with teal bars, the braille strip and "ECHO" at the foot, no orange.
  Capture with the serial `screenshot` command into `docs/media/lcd4/usage-echo-device.png`.
- **Render:** the project has no PC renderer (every `*-device.png` is a capture from the board over serial),
  so the capture waits for the flash.
