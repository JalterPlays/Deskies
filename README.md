# Deskies · Mochi 0.4

Mochi is a pixel-art orange tabby who explores the Windows desktop. He naps with his tail tucked around him, stretches when he wakes, chases a nearby moving pointer and climbs the exposed sides of windows. He can ride a moving window or tumble off when it disappears.

## Control panel

The panel opens alongside Mochi. Drag the peach title bar to move it. His portrait and the line under his name follow what he's doing. Click his portrait to pet him.

| Meter | How to read it |
| --- | --- |
| **Hunger** | 0% means full. Appetite grows slowly during a session. Each bite removes 15 points, so a full meal takes off 45. If he leaves the bowl, only completed bites count. |
| **Happiness** | Petting him, eating and catching toys raise his spirits. His mood drifts down slowly while he's awake, a little faster when he's very hungry. |
| **Energy** | Running, batting the ball and pouncing use energy. A nap restores three points per second. Dropping to 15% brings his next nap forward, while play and **Stay here** still take priority. |

Choose **Feed**, **Toss ball**, **Bed** or **Laser**. While he's sleeping, **Bed** becomes **Wake up**. Move the pointer off the panel to show the laser dot and use **Stop** to switch it off. **Put away** clears all toys and furniture. The right-click commands below also update the meters.

Tab and Shift+Tab cycle through the controls. Arrow keys move through them in order. Enter or Space activates a focused control. The three percentages also appear in the window title for assistive tools.

**Esc** or **×** hides the panel while Mochi stays on the desktop. Right-click Mochi and choose **Open control panel**, or launch Deskies again to bring it back. Minimizing keeps the panel on the taskbar. **Quit Deskies** ends the session. A fresh session starts at 63% hunger, 58% happiness and 76% energy. All three levels stay in memory and reset on quit.

## Toys and furniture

Right-click Mochi to bring out a toy or a piece of furniture. The desktop starts clear each session.

| Menu command | How to use it |
| --- | --- |
| **Throw ball** | Click the ball for another toss, or drag and flick it. The faster the release, the farther it goes. Hold it still before letting go for a straight drop. Mochi chases it and bats it twice. |
| **Fill food bowl** | Mochi approaches the mint bowl, takes three bites and gives you a heart. Click the bowl to serve another helping. |
| **Send to bed** | Click the cushion to call Mochi for a nap. He also looks for it when he gets sleepy on his own. Click him to wake him. |
| **Laser pointer** | Move the cursor to guide a glowing dot. Try a low sweep for a paw swipe or a higher one for a jump. Aim just above a clear window top to lead Mochi there. Toggle the command again to stop, or leave the pointer still for ten seconds. |

Drag the bowl or bed above a wide, clear window edge and release. It lands on the sill, rides along when the window moves, and falls if the ledge goes away. The ball can bounce off window tops, the bowl and the bed. Furniture only moves when you drag it or its support changes.

Right-click any physical object and choose **Put this away** to remove it. Right-click Mochi and choose **Put everything away** to clear the desktop and switch off the laser. The laser lets clicks through. It works independently of **Chase cursor**, which controls casual pursuit.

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
| Stay here / Resume roaming | Pause or resume independent movement. Explicit play commands, gravity and moving surfaces still work. |
| Jump / Quit Deskies | Jump from a surface or exit the app. |

For climbing, use a restored window with at least 132 px of space above it, 117 px to one side, and at least 135 px of visible height. Another window covering the route can prevent a climb. The command is unavailable when Mochi is off the floor or has no reachable side.

## Cloud build and verification

The source is C. The Windows x64 application uses Win32 and DWM. The cloud build uses GNU Make, a C compiler, Zig 0.13.0 for Windows cross-compilation, and FFmpeg with libx264.

| Target | Output or checks |
| --- | --- |
| `make windows` | Unsigned, standalone `build/Deskies.exe` |
| `make test` | Motion, interaction, sprite, meter, button layout and preview checks, plus a trajectory log |
| `make sanitize` | AddressSanitizer and UndefinedBehaviorSanitizer for the portable simulation and preview |
| `make preview` | `build/Mochi.gif` and `build/Mochi.mp4` |
| `make smoke` | Optional Wine 10 / Xvfb integration test on a disposable 1280×800 display. Requires wine64, xvfb-run and xauth. |

The 26-second preview renders 650 frames at 25 fps. Scripted pointer movements and clicks drive the same panel, simulation, meters and sprites as the app. The moonlit bedroom, activity bar and dedicated play area on the right are preview scenery. The Windows app places the movable panel, Mochi and his objects directly over your desktop.

## Project layout

- `motion.h` handles the activity state, steering, collisions and window tracking independently of the artwork.
- `care.h` tracks the three levels. `controls.h` connects panel actions, activity labels and meter animation to the pet.
- `panel.h`, `letters.h` and `icons.h` draw the panel. `win_panel.h` hosts it in a separate Win32 window with named buttons and keyboard support.
- `toys.h` handles object physics, pointer play, eating, bed use and interruptions. `props.h` draws the object layers.
- `pixel.h` draws the 48×48 poses, expressions and effects. The desktop displays them at 3× scale.
- `desktop.c` connects the simulation to the transparent Windows overlay, menu and input.
- `preview.c` draws the demonstration scene. `test.c`, `tests/objects.c` and `tests/panel.c` exercise the portable code.
- `tests/windows_smoke.c` checks the compiled app on a virtual display. It exercises a movable Win32 ledge, popup commands, transparent layers, panel controls, keyboard navigation and reopening a running session.

## Scope

This prototype uses the primary monitor's work area. It samples cursor location and window geometry in memory. It does not move the pointer, read window contents, inject into games, use the network, register for startup or save data. Pixel transparency allows clicks through empty space. The visible pet, ball, bowl and bed accept clicks.

The integration test covers Wine on Linux. Native Windows 10/11 display scaling, exclusive fullscreen games and protected desktops remain unverified.
