# Deskies · Mochi 0.5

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

Use **Save & quit** in the title bar or right-click Mochi and choose **Quit Deskies** to save and exit. **Esc** or **×** saves and hides the panel while Mochi stays on the desktop. Right-click Mochi and choose **Open control panel**, or launch Deskies again to bring it back. Minimizing keeps the panel on the taskbar.

## Picking up where you left off

Mochi starts at 63% hunger, 58% happiness and 76% energy on the first launch. After that, he remembers all three levels, including fractional points. They stay frozen while Deskies is closed. If he's already tired when you return, he'll look for a nap soon.

The bed, bowl and ball return to their saved positions with any leftover food in the bowl. Items you put away stay put away. Positions scale with the usable desktop. If a window has an exposed edge in the same place, the item can ride it again. If the ledge is gone, gravity takes over. A moving ball starts at rest. The laser starts off and play doesn't resume until you interact with Mochi or he starts exploring.

Deskies saves about once a minute during play, when you hide the panel, when you quit and when Windows ends your session. Each Windows user has their own `%LOCALAPPDATA%\Deskies\Mochi.sav`. The file stays on the computer running Deskies. There is no account or online sync.

Each save is a versioned 64-byte record with a checksum. Deskies writes and flushes a temporary file before replacing the main save. It then refreshes `Mochi.bak`. If the main file is missing or damaged, Deskies tries the backup and shows **Save recovered** on success. If both copies are missing or damaged, it starts with the defaults. If a file it needs is inaccessible or from a newer version, the session opens read-only. If saving fails, **Save unavailable** appears in the panel. When quitting, you can cancel and keep playing or exit without saving.

## Toys and furniture

Right-click Mochi to bring out a toy or a piece of furniture.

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
| `make test` | Motion, interaction, sprite, meter, button layout, save and preview checks, plus a trajectory log |
| `make sanitize` | AddressSanitizer and UndefinedBehaviorSanitizer for the portable simulation, save format and preview |
| `make preview` | `build/Mochi.gif` and `build/Mochi.mp4` |
| `make smoke` | Wine 10 / Xvfb integration and restart tests on a disposable 1280×800 display. Requires wine64, xvfb-run and xauth. |

The 21-second preview renders 525 frames at 25 fps. Scripted pointer movements and clicks drive the same panel, simulation, meters and sprites as the app. The preview writes a temporary save, clears the simulation, reloads the file through the shared decoder, and checks all three meters and three item positions. The bedroom, sunrise, shortcut and activity bar are preview scenery. The Windows app places the movable panel, Mochi and his objects directly over your desktop.

## Project layout

- `motion.h` handles the activity state, steering, collisions and window tracking independently of the artwork.
- `care.h` tracks the three levels. `controls.h` connects panel actions, activity labels and meter animation to the pet.
- `save.h` encodes and validates care levels and object placement. `win_save.h` manages the files and recovery copy.
- `panel.h`, `letters.h` and `icons.h` draw the panel. `win_panel.h` hosts it in a separate Win32 window with named buttons and keyboard support.
- `toys.h` handles object physics, pointer play, eating, bed use and interruptions. `props.h` draws the object layers.
- `pixel.h` draws the 48×48 poses, expressions and effects. The desktop displays them at 3× scale.
- `desktop.c` connects the simulation to the transparent Windows overlay, menu and input.
- `preview.c` draws the demonstration scene. `test.c`, `tests/objects.c` and `tests/panel.c` exercise the portable code.
- `tests/save.c` checks the save format, damaged records, food, different desktop sizes and changing window ledges.
- `tests/windows_smoke.c` checks the compiled app on a virtual display. It exercises a movable Win32 ledge, popup commands, transparent layers, panel controls, keyboard navigation and reopening a running session.
- `tests/windows_restart.c` starts fresh processes to verify saving, restoring, removing toys and recovering from errors. `tests/save_fixture.h` isolates the Windows tests in temporary profile folders.

## Scope

This prototype uses the primary monitor's work area. Cursor location, window geometry and window handles stay in memory and are excluded from saves. Deskies does not move the pointer, read window contents, inject into games, use the network or register for startup. Pixel transparency allows clicks through empty space. The visible pet, ball, bowl and bed accept clicks.

The integration test covers Wine on Linux. Native Windows 10/11 display scaling, exclusive fullscreen games and protected desktops remain unverified.
