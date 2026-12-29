# Deskies · Mochi 0.8

Mochi is a pixel-art orange tabby with a little room of his own. Let him live in **Deskies Home** or invite him onto your Windows desktop to explore, chase the pointer, and climb your windows.

## Deskies Home

New profiles start in a furnished room. Drag the peach title bar to move Home. The light changes with the computer's clock.

- Choose **Let Out** to watch Mochi hop onto the sill, crouch and leap onto the desktop. The landing spot favors open floor beside Home.
- Choose **Send Home** to bring him back to the sill. You can move or minimize Home while he's out. Deskies restores it and aims for its current position.
- The travel button is available in Home, on the control panel and in Mochi's right-click menu. It reads **Jumping...** during the short hop. Care and play controls work again as soon as he lands.
- Click **Home** on the panel to bring the room forward without moving Mochi. Click **Panel** in Home to reopen the controls. The minus button or Esc in Home minimizes the room. Mochi can keep playing inside while it's minimized.

There's one Mochi and one set of care levels. Home and the desktop each keep their own bed, ball, bowl and food. The panel controls the space Mochi is in. His desktop toys disappear when he comes inside and return on his next outing. He leaves the room furniture behind when he goes out. Inside Home, try moving the bed to the other side of the sill, tossing the ball, or clicking Mochi to pet him. The laser and casual cursor chase stay inside his current play area.

## Decorating Home

![Deskies Home with a moonlit window, aquarium and the five rows of decorating options](docs/home-editor.png)

Choose **Decorate** in the title bar. The room changes as you pick swatches. Each row shows the selected design and a checkmark. While you decorate, Mochi peeks over the picker, the care panel steps aside and the simulation pauses. You can decorate even when Mochi is out on the desktop.

| Change | Choices |
| --- | --- |
| Wallpaper and matching curtains | Rose stripe, Fern garden, Starry night, Honey bloom |
| Flooring | Maple, Walnut parquet, Sea glass tile, Checkerboard |
| Furniture | Nightstand with a lamp, Bookshelf, Aquarium with swimming fish, Cat tower |
| Bed | Lavender, Strawberry, Water lily, Moon cloud |
| Rug | Off, Sunflower, Ocean braid, Peach paws |

Mix the five rows for **1,024 combinations** before moving anything. Choose one large piece of furniture and an optional rug. Slide the furniture along the back wall and the rug across the floor. Drag the bed, bowl or ball onto the floor or windowsill. They snap to the nearest open spot. Choosing a bed brings it back if it was put away. If Mochi is asleep in it, he stays asleep when you move it.

- **Undo** and **Redo** work with Ctrl+Z and Ctrl+Y. Each drag counts as one change.
- **Reset** restores the original design and positions of visible items. You can undo it. The amount of food in the bowl stays the same.
- **Save layout** or Ctrl+S saves one room per Windows user and returns to play. Look for **Layout saved!**. If writing fails, your draft stays open so you can retry. Read-only profiles can preview designs with saving disabled.
- **Cancel** or Esc discards the draft. During a drag, the first Esc cancels just that move. Minimizing keeps your draft open.

The picker and room scale together to fit the primary display. Home returns to its previous position when you finish, unless you moved the editor. The wallpaper and flooring belong to Mochi's room. Your computer's wallpaper and the toys on the desktop stay as they were.

## Let Mochi choose

Home starts with a bed, a stocked food bowl and a ball. Click **Set out all** to place any missing items in the current space. It leaves existing items where you put them and preserves partially eaten meals. You can hide the panel and keep playing your game. Little thought bubbles show what Mochi has in mind.

| When | What Mochi does |
| --- | --- |
| **Hunger reaches 60%** | He walks or jumps to his bowl and eats whatever is left. At an empty bowl he waits and asks for food. He can ask again after five minutes. |
| **Energy falls to 20%** | He yawns, heads for his bed and curls up. If the bed is put away, he naps where he's resting. Waking him early gives him 30 seconds before he tries again. |
| **Happiness falls to 40% or he goes 90 seconds without play** | He approaches a resting ball, gives it a swipe, chases it and bats it again. He takes at least a minute between games he starts himself. Time spent sleeping, paused or using a toy doesn't count towards boredom. |

When needs coincide, a stocked bowl comes first unless energy is at 8% or lower. Rest takes priority over an empty bowl and play. Your commands, dragging and **Stay here** take priority over new decisions. He never brings back items you put away or starts the laser on his own.

When everything is out and the bowl is empty, **Set out all** becomes **Stock bowl**. Stocking leaves food for later without interrupting a nap or game. Use **Feed** to call him over for a meal right away.

## Control panel

The panel opens alongside Mochi. Drag the peach title bar to move it. His portrait and the line under his name follow what he's doing. Click his portrait to pet him.

| Meter | How to read it |
| --- | --- |
| **Hunger** | 0% means full. Appetite grows slowly during a session. Each bite removes 15 points, so a full meal takes off 45. If he leaves the bowl, only completed bites count. |
| **Happiness** | Petting him, eating and catching toys raise his spirits. His mood drifts down slowly while he's awake, a little faster when he's very hungry. |
| **Energy** | Running, batting the ball and pouncing use energy. A nap restores three points per second. |

Choose **Feed**, **Toss ball**, **Bed** or **Laser**. While he's sleeping, **Bed** becomes **Wake up**. Move the pointer into the room or onto the desktop where Mochi is playing to show the laser dot and use **Stop** to switch it off. **Put away** clears the bed, bowl, ball and laser in the current space. The room design stays in place. The right-click commands below also update the meters.

Tab and Shift+Tab cycle through the controls. Arrow keys move through them in order. Enter or Space activates a focused control. The three percentages also appear in the window title for assistive tools.

Use **Save & quit** in the title bar or right-click Mochi and choose **Quit Deskies** to save and exit. **Esc** or **×** saves and hides the panel while Mochi stays where he is. Right-click Mochi and choose **Open control panel**, or launch Deskies again to bring it back. Minimizing keeps the panel on the taskbar.

## Picking up where you left off

Mochi starts at 63% hunger, 58% happiness and 76% energy on the first launch. After that, he remembers all three levels, including fractional points. They stay frozen while Deskies is closed. If he's already tired when you return, he'll look for a nap soon.

On launch, Mochi starts in the space you last chose. The room opens in its default window position. Quitting during a jump saves the intended destination. Profiles from 0.5 and 0.6 reopen on the desktop with the original stats and layout. Their first save adds a furnished Home automatically. Profiles from 0.7 keep their existing room and desktop arrangements and start with the original finishes.

The bed, bowl and ball return to their saved positions with any leftover food in the bowl. Positions scale with the usable desktop. If a window has an exposed edge in the same place, the item can ride it again. If the ledge is gone, gravity takes over. A moving ball starts at rest and the laser starts off. Mochi reassesses his needs when you reopen Deskies.

Deskies saves when you choose **Save layout**, after each trip, about once a minute during play, when you hide the panel, when you quit and when Windows ends your session. Each Windows user has their own `%LOCALAPPDATA%\Deskies\Mochi.sav`. The file stays on the computer running Deskies. There is no account or online sync.

Each save is a versioned 112-byte record with a checksum. Deskies also reads the older 64-byte and 96-byte formats. Deskies writes and flushes a temporary file before replacing the main save. It then refreshes `Mochi.bak`. If the main file is missing or damaged, Deskies tries the backup and shows **Save recovered** on success. If both copies are missing or damaged, it starts with the defaults. If a file it needs is inaccessible or from a newer version, the session opens read-only. If saving fails, **Save unavailable** appears in the panel. When quitting, you can cancel and keep playing or exit without saving.

## Toys and furniture

Right-click Mochi to bring out a toy or a piece of furniture.

| Menu command | How to use it |
| --- | --- |
| **Throw ball** | Click the ball for another toss, or drag and flick it. The faster the release, the farther it goes. Hold it still before letting go for a straight drop. Mochi chases it and bats it twice. |
| **Fill food bowl** | Mochi approaches the mint bowl, takes three bites and gives you a heart. Click the bowl to serve another helping. |
| **Send to bed** | Click the cushion to call Mochi for a nap. He also looks for it when he gets sleepy on his own. Click him to wake him. |
| **Laser pointer** | Move the cursor to guide a glowing dot. Try a low sweep for a paw swipe or a higher one for a jump. Aim just above a clear window top to lead Mochi there. Toggle the command again to stop, or leave the pointer still for ten seconds. |

Drag the bowl or bed above a wide, clear window edge and release. It lands on the sill, rides along when the window moves, and falls if the ledge goes away. The ball can bounce off window tops, the bowl and the bed. Furniture only moves when you drag it or its support changes.

Right-click any physical object and choose **Put this away** to remove it. Right-click Mochi and choose **Put everything away** to clear his bed, bowl and ball and switch off the laser. The laser lets clicks through. It works independently of **Chase cursor**, which controls casual pursuit.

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
| `make test` | Motion, Home, all 1,024 designs, item placement, sprites, meters, save data, independent behavior and a preview replay |
| `make sanitize` | AddressSanitizer and UndefinedBehaviorSanitizer for the portable simulation, save format and preview |
| `make preview` | `build/Mochi.gif` and `build/Mochi.mp4` |
| `make smoke` | Wine 10 / Xvfb desktop, Home and restart tests on a disposable 1280×800 display. Requires wine64, xvfb-run and xauth. |

The 24-second preview renders 600 frames at 25 fps. It uses the app's editor, artwork, simulation and save format. A scripted pointer chooses starry wallpaper, walnut flooring, an aquarium, a cloud bed and a paw-print rug. It moves three items and saves. The preview clears its in-memory session, reloads the saved bytes and calls Mochi to his new bed. The landscape background, taskbar and pointer are demonstration artwork. The Windows tests separately launch fresh processes and read back real files.

## Project layout

- `motion.h` handles the activity state, steering, collisions and window tracking independently of the artwork.
- `care.h` tracks the three levels. `controls.h` connects panel actions, activity labels and meter animation to the pet.
- `home.h` maps between room and desktop coordinates, chooses a clear landing spot and animates travel in either direction. `room_art.h` draws the room, furniture, controls and jump poses. `win_home.h` hosts the interactive Home window.
- `decor.h` defines the five choices and placement limits. `room_editor.h` manages the draft, snapping and history. `finishes.h`, `furnishings.h` and `picker.h` draw the options, room details and swatches.
- `save.h` encodes and validates care and toy layouts. `home_save.h` reads all three save formats and stores both layouts, the selected space and decorations. `win_save.h` manages files and the recovery copy.
- `panel.h`, `letters.h` and `icons.h` draw the panel. `win_panel.h` hosts it in a separate Win32 window with named buttons and keyboard support.
- `toys.h` handles decisions, object physics, pointer play, eating, bed use and interruptions. `props.h` draws the objects and thought bubbles.
- `pixel.h` draws the 48×48 poses, expressions and effects. The desktop displays them at 3× scale.
- `desktop.c` connects the simulation to the transparent Windows overlay, menu and input.
- `preview.c` runs the animated walkthrough. `preview_desktop.h` draws the fictional desktop. `test.c`, `tests/objects.c` and `tests/panel.c` exercise the portable code.
- `tests/needs.c` checks priorities, interruptions, partial meals, boredom, naps, 1,500 layouts and two simulated hours of independent play.
- `tests/save.c` checks the save format, damaged records, food, different desktop sizes and changing window ledges.
- `tests/home.c` checks 2,500 round trips, room interactions, scales, lighting, migration, interrupted trips and corrupted saves.
- `tests/decor.c` checks every combination, 4,000 placements, moving a sleeping Mochi, undo and redo, older saves and invalid choices.
- `tests/windows_home.c` follows the actual overlay in both directions, moves and minimizes Home, changes the decor, checks Cancel, tests a failed save and retry, and verifies the layout after a restart.
- `tests/windows_smoke.c` checks the compiled app on a virtual display. It exercises a movable Win32 ledge, popup commands, transparent layers, panel controls, keyboard navigation and reopening a running session.
- `tests/windows_restart.c` starts fresh processes to verify saving, restoring, removing toys, recovering from errors and acting independently after launch. `tests/save_fixture.h` isolates the Windows tests in temporary profile folders.

## Scope

This prototype uses the primary monitor's work area. Cursor location, window geometry and window handles stay in memory and are excluded from saves. Deskies does not move the pointer, read window contents, inject into games, use the network or register for startup. The desktop overlays let clicks through empty space. The visible pet, ball, bowl and bed accept clicks.

The integration test covers Wine on Linux. Native Windows 10/11 display scaling, exclusive fullscreen games and protected desktops remain unverified.
