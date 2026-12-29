# Deskies · Mochi prototype 0.1

Windows 10/11 x64, primary monitor. A transparent always-on-top pixel cat roams the work area and jumps onto visible window tops. Leave about 135 pixels of space above a window. Fast movement, covering a ledge or minimizing a window can knock Mochi off. Maximized windows usually have no usable ledge.

Click Mochi for a heart. Drag and release to relocate him. Right-click for Stay here / Resume roaming, Jump or Quit Deskies. Transparent pixels pass clicks through. No installer, startup registration, networking, game integration or saved state. Exclusive fullscreen and protected desktops are outside this prototype's scope.

## Source

- desktop.c handles the Win32 layered window, mouse input and window geometry.
- motion.h handles collisions and roaming independently of artwork.
- pixel.h draws Mochi at 48×48 logical pixels.
- test.c runs portable physics checks. preview.c renders a simulated desktop using the same motion and art.

## Reproduce in cloud

Built with Zig 0.13.0 as a C cross-compiler. No third-party runtime required.

```sh
zig cc -target x86_64-windows-gnu -O2 -Wall -Wl,--subsystem,windows desktop.c -luser32 -lgdi32 -ldwmapi -o Deskies.exe
gcc -g -fsanitize=undefined,bounds test.c -lm -o /tmp/check && /tmp/check
gcc -O2 preview.c -lm -o /tmp/demo
/tmp/demo | ffmpeg -f rawvideo -pixel_format bgra -video_size 560x316 -framerate 20 -i - -filter_complex 'split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=none' Mochi.gif
```

Cross-compiled in Linux. Windows desktop integration, input, display scaling and focus behavior have not been tested live. The executable is unsigned.
