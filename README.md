# Deskies · Mochi 0.2

Mochi is a pixel-art orange tabby who explores the Windows desktop. He naps with his tail tucked around him, stretches when he wakes, chases a nearby moving pointer and climbs the exposed sides of windows. He can ride a moving window or tumble off when it disappears.

## Playing with Mochi

| Gesture or right-click command | What happens |
| --- | --- |
| Click | Pet him for a heart. A sleeping Mochi wakes and stretches. |
| Drag and release | Pick him up, then let gravity choose his next landing. |
| Move a visible cursor nearby | He follows along the floor or ledge, brakes and reaches out a paw. |
| Chase cursor | Toggle automatic pursuit for this session. A hidden pointer never starts a chase. |
| Take a nap / Wake up | Take a 15-second nap or wake up early. Automatic naps last 8–17 seconds. |
| Stretch | Yawn, extend the front paws and lift the tail. |
| Climb window | From the floor, walk to a clear side, spring to the frame, climb and pull up over the rim. |
| Stay here / Resume roaming | Pause or resume independent movement. Gravity and moving surfaces still apply. |
| Jump / Quit Deskies | Jump from a surface or exit the app. |

For climbing, use a restored window with at least 132 px of space above it, 117 px to one side, and at least 135 px of visible height. Another window covering the route can prevent a climb. The command is unavailable when Mochi is off the floor or has no reachable side.

## Cloud build and verification

The source is C. The Windows x64 application uses Win32 and DWM. The cloud build uses GNU Make, a C compiler, Zig 0.13.0 for Windows cross-compilation, and FFmpeg with libx264.

| Target | Output or checks |
| --- | --- |
| `make windows` | Unsigned, standalone `build/Deskies.exe` |
| `make test` | Motion, interaction, sprite and preview assertions, plus a trajectory log |
| `make sanitize` | AddressSanitizer and UndefinedBehaviorSanitizer for the portable simulation and preview |
| `make preview` | `build/Mochi.gif` and `build/Mochi.mp4` |
| `make smoke` | Optional Wine 10 / Xvfb integration test on a disposable 1280×800 display. Requires wine64, xvfb-run and xauth. |

The 14-second preview uses the same movement and pixel renderer as the application. It shortens the initial nap, schedules a climb and supplies a simulated cursor, moving window and petting event. The sunset wallpaper, checklist and taskbar appear only in the preview.

## Project layout

- `motion.h` handles the activity state, steering, collisions and window tracking independently of the artwork.
- `pixel.h` draws the 48×48 poses, expressions and effects. The desktop displays them at 3× scale.
- `desktop.c` connects the simulation to the transparent Windows overlay, menu and input.
- `preview.c` draws the demonstration scene. `test.c` exercises the portable code.
- `tests/windows_smoke.c` checks the compiled app against a separate Win32 test window inside a virtual display.

## Scope

This prototype uses the primary monitor's work area. It samples cursor location and window geometry in memory. It does not move the pointer, read window contents, inject into games, use the network, register for startup or save data. Pixel transparency allows clicks through empty space. The visible pet accepts clicks.

The integration test covers Wine on Linux. Native Windows 10/11 display scaling, exclusive fullscreen games and protected desktops remain unverified.
