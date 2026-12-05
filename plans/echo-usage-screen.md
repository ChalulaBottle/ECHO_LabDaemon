# ECHO usage screen (replaces the upstream Clawdmeter usage layout)

Operator, 2026-12-04: approved replacing the usage screen (upstream layout: orange Clawd icon in the corner,
serif "Usage" title, green or orange bars, the orange "Baking..." spinner line) with the ECHO format from the
profile review mockup (section 2), and said "flash it". The board was not plugged in, so this build is
prepared for the flash, not flashed. A new way of measuring usage comes later: the data fields stay the
same (current percent, current reset, weekly percent, weekly reset).

## RESUME STATE

- **Status:** PLAN COMMITTED, code not started.
- **Exact next action:** implement the screen in `firmware/src/ui.cpp` (plus a small frame painter in
  `firmware/src/splash.cpp`), build lcd_4 and amoled_216, commit, push.
- **Branch:** `feat/echo-usage-screen`, from `release/increment-4` at 7a6eb9d. The 4 inch board was last
  flashed from 1b15905 (2026-10-28, the 131 row table); 1b15905 is an ancestor of 7a6eb9d and
  `git diff 1b15905 7a6eb9d -- firmware` is empty, so the firmware base is exactly what the board runs.
- **Files:** `firmware/src/ui.cpp` (usage screen), `firmware/src/splash.cpp` and `splash.h` (paint one
  frame of a named creature into a caller's RGB565 buffer, so ui.cpp never includes the 12 MB table header).
- **Build:** from `firmware`, `$env:PLATFORMIO_OFFLINE = "1"`, then
  `& "$env:USERPROFILE\.platformio\penv\Scripts\pio.exe" run -e waveshare_lcd_4` (and `-e waveshare_amoled_216`,
  which shares the large layout). lcd_4 had 9,365 bytes of app partition left before this change.
- **Flash (not done yet):** plug the board in, find its port (USB VID_303A, the native USB JTAG; it was COM11),
  then from `firmware`: `$env:PLATFORMIO_OFFLINE = "1"`;
  `& "$env:USERPROFILE\.platformio\penv\Scripts\pio.exe" run -e waveshare_lcd_4 -t upload --upload-port COM11`.
  If the upload does not take, hold BOOT while plugging in USB (download mode) and run it again. NVS keeps its
  place in max_app_8MB, so the Bluetooth bond and brightness survive; no re-pair expected.
- **Verification:** serial 115200, `stats` toggles to the usage screen; check the teal creature top left,
  "USAGE" and "ECHO LABDAEMON", two cards with teal bars, the braille strip and "ECHO" at the foot, no orange.
  Capture with the serial `screenshot` command into `docs/media/lcd4/usage-echo-device.png`.
- **Render:** the project has no PC renderer (every `*-device.png` is a capture from the board over serial),
  so the capture waits for the flash.
