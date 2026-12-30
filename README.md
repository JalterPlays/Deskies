# Deskies

<img src="docs/icon.png" width="96" height="96" align="right" alt="Mochi holding a pink heart">

Seven pixel-art companions for quiet moments on a Windows desktop. Keep a pet in **Deskies Home** or choose **Let Out** to let it run across the desktop, climb other windows and meet its friends. Earn stars together to unlock high fives, cuddles, favorite snacks and a different game with each pet.

[**Download Deskies for Windows x64**](https://github.com/JalterPlays/Deskies/releases/latest/download/Deskies.exe) · [Release notes and checksum](https://github.com/JalterPlays/Deskies/releases/latest) · [Build history](https://github.com/JalterPlays/Deskies/actions/workflows/release.yml)

![Mochi, Biscuit, Clover, Maple, Bamboo, Pickles and Ember show their tricks, run, nap and stretch](docs/lineup.gif)

[View the original character concepts](docs/lineup.png). The app draws the animated pets in code, with a shared 48×48 pixel grid and individual markings, accessories and movements.

## Install and update

Save the standalone `Deskies.exe` in a folder you can write to. The build is unsigned. Windows may show an unknown-publisher warning. If you have Deskies 0.11 or earlier, use **Save & quit** and replace your old copy once. Your existing pets, toys and Home use the same save folder.

**Seeing repeated Later or Back buttons?** In versions 0.12.2 through 0.12.4, controls from other pages can cover Updates. Press **Esc**, choose **Save & quit**, then replace the old `Deskies.exe` with the [latest Windows build](https://github.com/JalterPlays/Deskies/releases/latest/download/Deskies.exe) and open it. Your save lives in a separate folder.

Deskies checks GitHub for the latest stable release in the background each time it starts. A second launch brings back your running session. If you’re offline or already current, play continues without an alert.

1. A newer version turns **Updates** gold and sends a quiet Windows notification. If notifications are disabled, the button still shows **Update!**. Click it or the notification to see the new version. You can also check manually from **Updates** or by right-clicking a pet and choosing **Check for updates**.
2. Compare **Installed** and **Latest**. **Release notes** opens the GitHub release in your browser. Choose **Download update** to fetch the Windows build and verify its SHA-256 checksum. **Later** or Esc takes you back to play.
3. Choose **Save & restart** when you’re ready. Deskies saves your session, checks the file’s product name and version, keeps a backup beside the old executable and starts the new copy. If saving fails, the update stops. If Windows blocks replacement, the release page offers a manual download. You can remove the `.bak` file beside the executable after confirming the new version works.

An uninstalled download stays in memory until you quit. Only **Save & restart** installs it. **Save & quit** closes Deskies normally.

![The Deskies panel showing an available update and a verified download in a simulated upgrade](docs/updates.png)

## Choose a starter

On your first launch, meet **Mochi** the tabby, **Biscuit** the corgi or **Clover** the bunny. Select a card to see the trick, then choose that pet for free. **Back** returns to the other two. Closing before you choose leaves all three available next time.

Already have a save? You keep every pet you adopted, your invitations, room, toys and care levels. Existing growth and bond points carry over, so a pet with 12 bond already has all four interactions. Pets from saves that predate growth start at Baby.

![Starter cards, a pet preview, the care panel and the activity list](docs/progression.png)

### Earn coins and adopt more pets

Click the **Goals** bar under your pet’s portrait. Complete **any three different activities** for a level. Each earns 5 coins and a star. The third adds a 5-coin bonus and starts a fresh card. One full card earns 20 coins, enough to bring home another starter. Stars and coins are shared across pets. They never expire.

- Pet your Deskie, finish a trick, serve a meal or send your pet to bed.
- Get your pet to bat the ball, catch the laser dot, travel between Home and the desktop or interact with furniture at Home.
- You earn the star when the interaction succeeds. Repeating an activity on the same card or leaving a pet to play on its own earns no extra coins.

Open **Pets** to preview any locked friend. The card shows the level and price. Confirm **Adopt** to spend the coins, or choose **Back** to keep them. You can save up for any available pet. The level stops at 99 and the wallet holds 9,999 coins.

| Pet | Required level | Coins |
| --- | ---: | ---: |
| Any starter you didn’t pick | 2 | 20 |
| Maple | 4 | 50 |
| Bamboo | 6 | 80 |
| Pickles | 8 | 120 |
| Ember | 12 | 180 |

### Friendship

Choose **Bond** next to your pet's portrait, **Friendship** in **Goals**, or **Friendship** on the selected pet's right-click menu. Each goal star adds **1 bond** for the pet that earned it. The pink heart button turns gold when you unlock something new. The Bond page shows the next activity and how many points you need.

![Mochi's first unlock and high five, Biscuit's snack and Ember lighting a third star](docs/bond.png)

| Bond | Friendship | What you can do | Care benefit |
| ---: | --- | --- | --- |
| 1 | Friendly | Return a **high five** when your pet raises a paw. | +5 happiness |
| 3 | Buddies | Give a **cuddle** and watch your pet squeeze a heart. | +5 happiness and +6 energy |
| 6 | Close pals | Share your pet's **favorite snack**. It uses no food from the bowl. | +3 happiness and +12 fullness |
| 12 | Best friends | Play your pet's **special game** in three rounds. | +8 happiness |

For a high five or game, click the large picture, the prompt or your pet in Home or on the desktop. **Space** and **Enter** work from the play screen too. You can tap three times quickly or wait for each round. Your pet goes back to exploring after 12 seconds of waiting for input. Cuddles and snacks finish on their own.

The first time you finish each activity with a pet, you earn a **gold heart and 1 extra bond** with that pet. Bond stops at 9,999 points. Gold hearts remain available at the cap. Replays still help with care. Friendship activities cost no coins and give no goal stars. **Cancel** or **Esc** ends the current interaction without using up the first-play reward. Use **Pets** to switch companions and see their own progress.

| Pet | Favorite snack | Best friends game |
| --- | --- | --- |
| Mochi | Tuna roll | Toss a ball of yarn for Mochi to bat. |
| Biscuit | Dog biscuit | Throw a flying disc for Biscuit to catch. |
| Clover | Carrot | Make a butterfly flutter above Clover. |
| Maple | Berry | Scatter leaves to make a crown. |
| Bamboo | Bamboo | Help Bamboo play a drum solo. |
| Pickles | Fish | Build a snow pal one piece at a time. |
| Ember | Pepper | Light three stars with puffs of fire. |

![All seven Deskies show their high fives, cuddles, favorite snacks and games in separate sessions](docs/friendship.gif)

### Growing up

Each Deskie grows independently. Look below your pet's name for its current stage or open **Goals** for progress toward the next stage. Each real hour adds one growth hour, even while Deskies is closed. The selected pet and invited pets playing on the desktop earn three extra hours per active hour. Each bond point adds **15 minutes** of growth, including those from first plays.

| Baby | Teen | Young Adult | Adult | Old | Elder |
| --- | --- | --- | --- | --- | --- |
| Adoption | 1 day | 3 days | 7 days | 30 days | 60 days |

The table shows total growth since adoption. A Baby's sprout gives way to a flower at Teen and two clips at Young Adult. Adults show their usual markings. Old pets gain silver fur and Elders wear glasses. A new stage shows up immediately, including when you earn the last few minutes through friendship. Elders stay with you permanently and keep all their tricks and interactions.

![All seven pets at each life stage, from the Baby sprout to Elder spectacles](docs/growth.png)

### Feeding and weight

Click the shape beside **Fullness** to open **Weight**. The marker shows where your Deskie is between sizes. You can feed them or toss the ball right from that page. Each pet keeps its own shape at Home, on the desktop and after a restart. [Watch Mochi eat two extra bowls](docs/weight-panel.gif).

![All seven adult Deskies at the same scale, from Skinny through Slim, Regular and Chubby to Round](docs/weight.png)

- **Extra helpings.** A bowl gives three bites of 15 fullness points. **Feed** changes to **Extra bowl** if a whole serving would put your pet past 100%. Fullness stops at 100% and the surplus adds weight. Starting at Regular with a full tummy, one extra bowl usually makes your pet Chubby and a second makes them Round.
- **Missed meals.** Starting at the middle of Regular, about 10 minutes at 20% fullness or less makes a pet Slim and 20 minutes makes them Skinny. Time only counts while your Deskie is at Home or out on the desktop. Quitting Deskies freezes their weight. Leaving food out with **Stock bowl** lets hungry pets eat on their own.
- **Recovery.** Normal meals help a thin pet fill out. With enough food, weight drifts back toward Regular. Moving, batting the ball, fetching and catching the laser help work off extra weight. Play alone cannot make a pet skinny. Both ends of the scale are reversible and pets never die.

Favorite snacks and bamboo you offer can also add weight. Only food your pet actually eats counts. Filling the bowl for later or stopping before the first bite leaves weight unchanged. A pet visiting the bamboo grove on its own stops at full. Weight and age are independent, so a Baby can be Round and an Elder can be Slim.

#### Movement and energy

Each Deskie has its own pace. The **Weight** page shows how much a heavier pet slows down, how high it can jump and how much energy it uses while moving or playing.

| Shape | Speed | Free jump height | Active energy use |
| --- | --- | --- | --- |
| Skinny, Slim or Regular | Usual | Usual | Usual |
| Chubby | 15% slower | 20% lower | 25% more |
| Round | 30% slower | 40% lower | 50% more |

[Compare Mochi’s jumps side by side](docs/jump-comparison.gif). The markers show the highest point of each jump.

Heavier pets can still climb tall windows, reach food and beds, use furniture and get back Home. They can walk closer before jumping and take a lower arc when possible. Rest and nap recovery stay the same. The effects ease as your pet returns to Regular.

### Switch and invite

Choose **Switch** on an adopted pet to make it your lead. Fullness, happiness, energy and weight follow the selected pet.

- Click **+** to invite a pet you own. Friends appear outside immediately or join you on the next **Let Out**. You can invite all six.
- Click a friend on the desktop to take control of that pet. The previous pet keeps its place in the group. The star on the Pets page marks the pet you control.
- Use **−** to dismiss one friend, **Solo** to dismiss everyone or **Done** to return to the controls. On the Pets page, keys **1–7** select the corresponding row and Esc goes back.
- Friends explore on their own, greet each other with hearts, and take turns with idle toys. A hungry friend takes one portion from a stocked bowl. A tired one can borrow the bed. A bored one can play with the loose ball. Your selected pet gets first use of the toys.
- The pets share one decorated Home. **Send Home** brings the selected pet inside and clears the companions from the desktop. The invitation list is remembered. Pets who are away keep their stats until they come back.

### Tricks and favorites

Click the button between **Home** and **Let Out** for a trick. Its name changes with the pet. You can also right-click a pet to find the same command. If the pet is falling, the trick waits until it lands.

| Deskie | Trick and play | Favorite furniture |
| --- | --- | --- |
| **Mochi** · Tabby | Crouches for a pounce, then springs forward. | Scratching post |
| **Biscuit** · Corgi | Wags and digs. After the first bat, carries the ball back toward your cursor or the starting spot. | Kennel |
| **Clover** · Bunny | Twitches her nose and kicks out in a double hop called a binky. | Bunny tunnel |
| **Maple** · Fox | Dives after toys and carries the ball to the far end of the floor. | Hollow log |
| **Bamboo** · Panda | Rolls into a ball, then sits up to chew bamboo. | Bamboo grove |
| **Pickles** · Penguin | Waddles on foot and slides belly-first on the floor or a window ledge. | Ice rink |
| **Ember** · Dragon | Flies to a clear window top or across open space and sneezes a spark on landing. | Ember nest |

![Seven separate Home views showing each animal using its favorite](docs/favorites.gif)

Choose **Decorate**, add a piece from **Favorites** and save. Click that piece in the room or press **V** while Home has focus to visit the selected pet’s favorite. Any pet can try every piece, including another pet’s favorite. Try the tunnel and log for hide-and-seek, the kennel and nest for sleep, or the post, grove and rink for scratching, snacking and sliding.

## Deskies Home

New profiles start with a furnished room. Drag the peach title bar to move Home. The light changes with the computer’s clock.

- **Let Out** makes your Deskie hop onto the sill, crouch and jump out. The landing spot favors open floor beside Home.
- **Send Home** brings the pet back to the sill. You can move or minimize the room during an outing. Deskies restores it and aims for its current position.
- Travel is available in Home, on the panel and in the right-click menu. **Jumping...** temporarily locks the care buttons and pet selection until landing.
- **Home** on the panel brings the room forward. **Panel** in Home reopens the controls. Minus or Esc minimizes the room. A pet can keep playing inside while it’s minimized.

Home and the desktop have separate beds, balls, bowls and food supplies. The panel controls the current space. Desktop toys disappear when you go inside and return on the next outing. Large furniture stays indoors. The laser and cursor chase work within the current play area.

## Nap, hide and play at home

All seven Deskies can do the original activities below. Mochi demonstrates them in the walkthroughs.

![Mochi curls up on the sofa, peeks out of a cardboard box and bats the hanging ball three times](docs/home-comfort.gif)

Open **Decorate** and add a **Sofa**, **Cardboard box** and **Cat tower**. Choose **Save layout**, then click a piece in Home. Each activity is also in Mochi’s right-click menu when the matching piece is in the room.

| Click in Home | Shortcut | What to watch for |
| --- | --- | --- |
| Sofa | **S** | Mochi hops onto the cushions for a 15-second nap. His energy rises by three points per second. Click the sofa again or choose **Wake up** to see him stretch and hop down. |
| Cardboard box | **H** | He ducks out of sight and peeks over the rim twice. Click the box again to call him out early. A full game earns three happiness points. |
| Red ball on the tower | **B** | He jumps to the lower platform, tracks the ball and swats it three times. A full game earns five happiness points and costs two energy points, plus the energy used to move. |
| Tower frame | **T** | He climbs to the top perch. |
| Aquarium | **F** | He settles beside the tank and follows the fish. |

The shortcuts work while Home has focus and the editor is closed. With several copies, repeat a shortcut to visit the next one or click the one you want. The hanging ball comes with the tower. **Toss ball** controls the separate loose ball.

Mochi can discover the box on his own. On each tower he alternates between climbing and batting the ball. He saves the sofa for nap time. You can still use **Let Out** mid-activity. He leaves the furniture indoors and takes his care levels with him.

## Climb the tower and watch the fish

![Mochi scrambles up the cat tower, rests on the top perch, then hops across to watch two fish and raises a paw to the glass](docs/home-play.gif)

Add a **Cat tower** and an **Aquarium** in **Decorate** and choose **Save layout**. Mochi visits them on his own when he's home and has time to play. Meals, naps and your commands take priority. **Stay here** pauses spontaneous visits.

To invite him over, click the tower or aquarium in the room. He'll climb the post, settle on the top perch and jump back down, or hop onto the aquarium shelf and follow the fish with his eyes and a paw. Each activity can earn him three happiness points.

Right-click Mochi and choose **Jump down** to end a visit early. If you move a piece while he’s perched, napping, hiding or playing and save the layout, he moves with it. Removing that piece lets him land safely.

## Decorating Home

![A moonlit room with a sofa, cardboard box, cat tower and nightstand next to the furniture and Favorites swatches](docs/home-editor.png)

Choose **Decorate** in the title bar. The room changes as you pick swatches. Checkmarks show the current finishes. The furniture row shows how many pieces are in the room. While you decorate, your Deskie peeks over the picker, the care panel steps aside and the simulation pauses. You can decorate even when your pet is out on the desktop.

| Change | Choices |
| --- | --- |
| Wallpaper and matching curtains | Rose stripe, Fern garden, Starry night, Honey bloom |
| Flooring | Maple, Walnut parquet, Sea glass tile, Checkerboard |
| Furniture | Nightstand with a lamp, Bookshelf, Aquarium with swimming fish, Cat tower with hanging ball, Sofa, Cardboard box |
| Favorites | Scratching post, Kennel, Bunny tunnel, Hollow log, Bamboo grove, Ice rink, Ember nest |
| Bed | Lavender, Strawberry, Water lily, Moon cloud |
| Rug | Off, Sunflower, Ocean braid, Peach paws |

The back wall fits **up to four pieces** in any combination, including duplicates. You can also leave it empty. The rug, bed, bowl and ball have their own space.

- **Add** a piece by clicking its furniture swatch. Click again to add another copy. A small number shows how many you have of each kind.
- **Move** a piece by dragging it along the back wall. Neighbours slide aside to make room. Drag past another piece to swap sides.
- **Remove** a piece by selecting it and clicking **Remove** or pressing Delete. You can also right-click it while decorating. Other copies stay in place.
- Slide the rug across the floor. Drag the bed, bowl or ball onto the floor or windowsill. They snap to the nearest open spot. Choosing a bed brings it back if it was put away. If Mochi is asleep in it, he stays asleep when you move it.
- **Undo** and **Redo** work with Ctrl+Z and Ctrl+Y. Each drag counts as one change.
- **Reset** restores the original design and positions of visible items. You can undo it. The amount of food in the bowl stays the same.
- **Save layout** or Ctrl+S saves one room per Windows user and returns to play. Look for **Layout saved!**. If writing fails, your draft stays open so you can retry. Read-only profiles can preview designs with saving disabled.
- **Cancel** or Esc discards the draft. During a drag, the first Esc cancels just that move. Minimizing keeps your draft open.

The picker and room scale together to fit the primary display. Home returns to its previous position when you finish, unless you moved the editor. The wallpaper and flooring belong to the shared room. Your computer's wallpaper and the toys on the desktop stay as they were.

## Independent care

New rooms have a bed, a stocked food bowl and a ball. **Set out all** adds missing items in the current space and leaves existing items and partial meals alone. When all three items are out and the bowl is empty, choose **Stock bowl** to leave food for later. **Feed** calls the selected pet to eat immediately.

You can hide the panel and keep playing your game. Thought bubbles show what your Deskie is looking for.

| When | What the selected pet does |
| --- | --- |
| **Fullness falls to 40%** | Walks or jumps to the bowl and eats what’s left. At an empty bowl, waits and asks for food. A reminder can appear after five minutes. |
| **Energy falls to 20%** | Looks for the nearest available bed, sofa, kennel or nest at Home, or a bed on the desktop. Without a resting spot, naps in place. Waking the pet early gives it 30 seconds before it tries again. |
| **Happiness falls to 40% or 90 seconds pass without play** | Chases and bats a resting ball. At least a minute passes between games the pet starts. Sleeping, pausing and playing with toys stop the boredom clock. |

A stocked bowl usually comes first. At 8% energy or less, sleep comes first. Rest takes priority over an empty bowl and play. Your commands, dragging and **Stay here** take priority over new decisions. Pets leave put-away toys alone and wait for you to start the laser.

## Control panel

Drag the peach title bar to move the panel. The portrait and the line under the name follow what the selected pet is doing. Click the portrait to give your Deskie a heart.

| Meter | How to read it |
| --- | --- |
| **Fullness** | 100% is full and 0% is empty. Each bite adds 15 points, up to 45 for a full meal. |
| **Happiness** | Petting, eating, playing, doing tricks and greeting friends raise spirits. Mood drifts down slowly while awake, a little faster when very hungry. |
| **Energy** | 100% is fully rested and 0% is exhausted. Heavier pets use more energy when moving and playing. A nap restores three points per second. |

Choose **Feed** (or **Extra bowl**), **Toss ball**, **Bed** or **Laser**. **Bed** becomes **Wake up** during a nap, even on furniture. Move the pointer into the room or onto the desktop where the pet is playing to see the laser dot. **Stop** switches it off. **Put away** clears the bed, bowl, ball and laser in the current space. The room design stays in place.

Tab and Shift+Tab cycle through the controls. Arrow keys move through them in order. Enter or Space activates a focused control. The window title includes the current pet, percentages, weight and activity for assistive tools.

**Save & quit** in the title bar or **Quit Deskies** in the right-click menu saves and exits. **Esc** or **×** on the main panel saves and hides it. Your pets keep playing. Right-click the selected Deskie and choose **Open control panel**, use **Panel** in Home or launch Deskies again to bring it back.

## Picking up where you left off

Each new pet starts at Regular weight with 37% fullness, 58% happiness and 76% energy. Weight and all three levels, including fractional points, stay frozen while Deskies is closed. The next session restores who you adopted, who you selected and who you invited. Pets start fresh activities in the last space you chose. Quitting mid-jump saves the destination.

Both spaces keep the positions of their beds, bowls and balls and any remaining food. Positions scale with the usable desktop. If a ledge is gone, gravity takes over. The ball starts at rest and the laser starts off. Home reopens at its default window position with your saved wallpaper, flooring, rug, bed style and furniture layout.

Deskies saves when you adopt, switch, earn a star, finish a friendship activity, grow into a new stage, change the window setting or invitations, choose **Save layout**, finish a trip, hide the panel, quit or end your Windows session. It also saves about once a minute during play. Each Windows user has their own `%LOCALAPPDATA%\Deskies\Mochi.sav`. That original filename now covers every pet. The file stays on the computer running Deskies. There is no account or online sync.

The current save is a 492-byte version 9 record with a checksum. It keeps your shared level, coins, activity card and window setting alongside each pet’s weight, growth, bond and four gold hearts. Version 8 saves keep all previous progress and each pet starts at Regular. Version 7 saves keep their points and start with all first-play rewards available. Unfinished activities reset on launch. Profiles from 0.5 through 0.10 open with Mochi selected, preserving the stats, spaces and furniture supported by the original version. Older profiles without Home get a furnished room. The 0.10 app opens a newer save read-only and leaves it untouched.

Deskies writes and flushes a temporary file before replacing the main save and refreshing `Mochi.bak`. If the main file is missing or damaged, Deskies tries the backup and shows **Save recovered** on success. If both copies are missing or damaged, it starts with defaults. An inaccessible or newer file opens read-only. **Save unavailable** warns if saving fails. When quitting, you can cancel and keep playing or exit without saving.

## Toys and furniture

Right-click the selected pet to bring out a toy, bed or bowl. Use **Decorate** in Home to add or remove the larger furniture.

| Menu command | How to use it |
| --- | --- |
| **Throw ball** | Click the ball for another toss, or drag and flick it. The faster the release, the farther it goes. Hold it still before letting go for a straight drop. Most pets bat it twice. Biscuit brings it back and Maple runs off with it. |
| **Fill food bowl** or **Give an extra bowl** | Your Deskie approaches the mint bowl, takes three bites and gives you a heart. Click the bowl to serve another helping. |
| **Send to bed** | Click the cushion to call your Deskie for a nap. Click the sleeping pet to wake it. |
| **Laser pointer** | Move the cursor to guide a glowing dot. Try a low sweep for a paw swipe or a higher one for a jump. Aim just above a clear window top to lead your Deskie there. Toggle the command again to stop, or leave the pointer still for ten seconds. |

Drag the bowl or bed above a wide, clear window edge and release. It lands on the sill, rides along when the window moves, and falls if the ledge goes away. The ball can bounce off window tops, the bowl and the bed. The bed and bowl stay put until you drag them or their support changes.

Right-click the ball, bed or bowl and choose **Put this away** to remove it. Right-click the selected pet and choose **Put everything away** to clear the bed, bowl and ball and switch off the laser. The laser lets clicks through. It works independently of **Chase cursor**, which controls casual pursuit.

## Playing on the desktop

Use the **sliders** at the top left of the care panel or right-click a pet and choose **Desktop settings**. **In front** keeps pets and toys above ordinary windows. **Behind** lets the active window cover the pets and toys wherever they overlap. Switch apps and the group follows the new foreground window without taking focus. The setting survives restarts. Home and the panel stay ordinary windows.

![A separate Notes window covers sleeping Mochi and the toys in Behind mode. In front keeps them visible over the same window.](docs/layering.gif)

![Ember flies to a moving window while the other six Deskies roam](docs/friends.gif)

![Mochi climbs the right edge of a separate window, perches, moves with it and lands after it is hidden](docs/desktop-climb.gif)

These clips show the Windows app on a disposable cloud desktop under Wine. Notes and the checklists are separate test windows. Climbing, perching and landing respond to the actual position and visibility of each window.

| Gesture or right-click command | What happens |
| --- | --- |
| Click | Pet the selected Deskie for a heart or wake it up for a stretch. Click a friend to select them. |
| Drag and release | Pick up the selected pet, then let gravity choose his next landing. |
| Move a visible cursor nearby | The closest interested pet follows along the floor or ledge, brakes and reaches out. |
| Chase cursor | Toggle automatic pursuit for this session. A hidden pointer never starts a chase. |
| Take a nap / Wake up | Take a 15-second nap or wake up early. Automatic naps last 8–17 seconds. |
| Stretch | Yawn, extend the front paws and lift the tail. |
| Climb window | From the floor, walk to a clear side, spring to the frame, climb and pull up over the rim. |
| Stay here / Resume roaming | Pause or resume independent movement. Explicit play commands, gravity and moving surfaces still work. |
| Jump / Quit Deskies | Jump from a surface or exit the app. |

For climbing, use a restored window with at least 132 px of space above it, 117 px to one side, and at least 135 px of visible height. Another window covering the route can prevent a climb. The command is unavailable when the selected pet is off the floor or has no reachable side.

## Cloud build and verification

The source is C. The Windows x64 application uses Win32 and DWM. The cloud build uses GNU Make, a C compiler, Zig 0.13.0 for Windows cross-compilation, and FFmpeg with libx264.

| Target | Output or checks |
| --- | --- |
| `make windows` | Unsigned, standalone `build/Deskies.exe` |
| `make release` | Builds the Windows executable, writes `build/Deskies.exe.sha256` and checks the result with GNU sha256sum |
| `make smoke-weight` | Checks an older save, overfeeding, weight loss, the weight controls and independent weights across a restart |
| `make smoke-friendship` | Checks an older profile, unlocks, keyboard input, a birthday, the desktop game and separate rewards after a restart |
| `make smoke-progress` | Tests starter choice, progression, saved purchases, failed writes and foreground window changes on a disposable desktop |
| `make smoke-updates` | Tests the embedded icons, launch checks, notifications, retries, failed verification, saving, rollback and a real restart in an isolated test folder under Wine |
| `make test` | Weight changes, speed, jump height, energy use, 210 body and age combinations, friendship rewards and animations, growth, starter and adoption rules, version parsing, checksum files, update controls, all seven pets, motion, care, toys, sharing, portraits, travel, 3,328 single-piece designs, 30,941 furniture lists, 252 visits across the seven pets, save migration, all 3,936 single-bit changes to a current save, plus the preview replays |
| `make soak` | Simulates a day with seven pets, moving windows, shared toys, repeated switches, travel, saves and reloads. Checks each pet’s progress after every save. |
| `make sanitize` | AddressSanitizer and UndefinedBehaviorSanitizer for the portable simulation, save format, tests and animation renderers |
| `make lineup` | `build/Lineup.mp4`, `build/Lineup.gif`, `build/Favorites.gif`, `build/Home-tour.mp4` and `build/Desktop-tour.mp4` |
| `make friendship` | A 19-second comparison of all four unlocks on seven pets in `build/Friendship.mp4` and `build/Friendship.gif` |
| `make preview` | Everything from `make lineup` and `make friendship` plus `build/Mochi.gif`, `build/Mochi.mp4`, the close-up `build/Home.gif` and `build/home-editor.png` |
| `make smoke` | Drives the Windows application on disposable 1280×800 Xvfb displays. Requires Wine 10 with wine64, xvfb-run and xauth. |

Set `ZIG` to the Zig binary if it is outside PATH. Run the commands from the repository root. Use a disposable cloud environment for the integration tests. Each test creates an isolated profile for its child process.

The **17-second lineup** showcases the actual sprite renderer. The **56-second Home tour** follows seven separate sessions through favorite furniture, the tower, hanging ball, aquarium, sofa and box. The **40-second desktop tour** feeds scripted cursor and window positions to seven game sessions. It checks each climb, moving ledge, landing, chase, meal, nap and greeting as the frames render. The multi-view layouts, wallpaper and checklist windows in these demonstrations belong to the previews. In the app, friends share the same desktop.

The **35-second Mochi walkthrough** uses the app’s editor, artwork, simulation and save format. Its 875 frames show a scripted pointer adding three pieces to the nightstand, saving, napping and waking, two peeks from the box and three swipes at the hanging ball. The Windows tests separately launch fresh processes and read back real files.

### Publishing a Windows update

Every push to `main` starts [Release Deskies](https://github.com/JalterPlays/Deskies/actions/workflows/release.yml). Use a feature branch for unfinished work. A push with several commits builds one release at the last commit. Tags and pull requests do not publish builds.

1. The runner adds the workflow run number to the base patch in `version.h`. Run 1 on base 0.12.0 produces `v0.12.1`. The panel, Windows file properties and release tag get the same version. Only the build checkout changes. There is no version commit to push back to `main`.
2. Linux runs the release tests, simulation and day-long replay, builds with Zig 0.13.0 and creates the checksum. A Windows runner checks the version and icons, then exercises a simulated update, including rollback and a real restart of this build. It then tests starter choice, adoption, saving and both display modes across two active windows. It also checks friendship unlocks, a stage change, desktop play, weight changes in both directions and an upgrade of the previous save format.
3. Only the publishing job has write access. It includes the push’s last commit title in the release notes, uploads `Deskies.exe` and `Deskies.exe.sha256` to a draft, checks GitHub’s size and SHA-256 for both, then publishes. Older runs finishing late cannot replace a newer version as latest. Existing installations check at launch or from **Updates**.

For a failed build, open its run in Actions and choose **Re-run all jobs**. A retry keeps the same version, can resume an interrupted draft and leaves a published release untouched. Failed pushes can leave gaps in patch numbers. Keep the workflow filename stable so its counter continues. To reproduce a release version in a fresh checkout, run `python3 scripts/release.py stamp NUMBER` once using its Actions run number before `make release`.

The original `v0.12.0` carries the files under `dist/` on its tag. Leave that folder off `main` so the updater selects the standard release attachments for newer builds.

The app reads the GitHub `releases/latest` redirect and accepts only numeric Deskies tags. It fetches both files from the same version and source over HTTPS, with a 16 MiB executable limit. It never downloads executable code from a moving branch. GitHub hosts both files. The checksum detects a wrong or damaged download. It does not authenticate the publisher independently of GitHub. The public release must be accessible without credentials.

## Project layout

- `assets/Deskies.ico` contains 11 sizes from 16 to 256 pixels. `deskies.rc` embeds it in the executable for Explorer, both taskbar windows and the update notification.
- `species.h` describes each pet. `coats.h` and `poses.h` draw the individual features and actions. `tricks.h` animates tricks and tracks their landing surfaces.
- `progress.h` defines adoption costs, stars, the shared wallet and each pet’s growth clock. `progress_page.h` draws the starter, adoption, Goals and Settings pages.
- `friendship.h` defines the unlocks, favorite snacks, games and tap timing. `bond_art.h` draws the interactions and `bond_panel.h` renders the Bond page and play controls.
- `family.h` handles friendship rewards, adoption, control changes, desktop friends, greetings, toy sharing and spacing. `roster.h` draws the pet picker.
- `motion.h` handles the activity state, steering, collisions and window tracking independently of the artwork.
- `care.h` tracks the three levels and each pet’s weight. `weight_panel.h` draws the Weight page. `controls.h` connects panel actions, activity labels and meter animation to the pet.
- `home.h` maps between room and desktop coordinates, chooses a clear landing spot and animates travel in either direction. `room_art.h` draws the room, furniture, controls and jump poses. `win_home.h` hosts the interactive Home window.
- `decor.h` defines the five categories, the furniture list and position limits. `placement.h` adds, moves and removes individual pieces. `room_editor.h` manages the draft, snapping and history. `finishes.h`, `furnishings.h`, `favorites.h` and `picker.h` draw the options, room details and swatches.
- `home_play.h` chooses furniture visits, plans approaches, handles sofa naps and box hiding, animates climbing, and shares ball and fish coordinates with the artwork and input code.
- `save.h` encodes and validates care and toy layouts. `home_save.h` reads all nine save versions and stores the adopted pets, levels, invitations, selected pet, both layouts, selected space and decorations. `win_save.h` manages files and the recovery copy.
- `panel.h`, `letters.h` and `icons.h` draw the panel. `win_panel.h` hosts it in a separate Win32 window with named buttons and keyboard support.
- `toys.h` handles decisions, object physics, pointer play, eating, bed use and interruptions. `props.h` draws the objects and thought bubbles.
- `pixel.h` draws the 48×48 poses, expressions and effects. The desktop displays them at 3× scale.
- `desktop.c` connects the simulation to the transparent Windows overlay, menu and input.
- `updates.h` parses stable tags and checksums. `update_page.h` draws the Updates page. `win_update.h`, `win_release.h` and `win_install.h` handle the background job, notification, HTTPS requests and installation.
- `tests/updates.c` checks parsing and verifies that the version numbers, status and button labels remain visible after the Updates page is drawn. `tests/windows_updates.c` drives an older test build from `tests/windows_update_app.c` with simulated release responses and a test notification host. The successful upgrade runs the actual packaged Windows binary.
- `lineup.c`, `gallery.c`, `playground.c` and `friendship.c` render the cast, Home, desktop and friendship tours. They share the scenery and layout in `preview_cast.h` and `preview_cards.h`.
- `preview.c` runs the animated walkthrough. `preview_desktop.h` draws the fictional desktop. `test.c`, `tests/objects.c` and `tests/panel.c` exercise the portable code.
- `tests/family.c` checks independent stats, interrupted tricks, sprites, fetch, ball theft, moving windows, cross-species furniture visits, group interactions and switching pets.
- `tests/needs.c` checks priorities, interruptions, partial meals, boredom, naps, 1,500 layouts and two simulated hours of independent play.
- `tests/save.c` checks the save format, damaged records, food, different desktop sizes and changing window ledges.
- `tests/home.c` checks 2,500 round trips, room interactions, scales, lighting, migration, interrupted trips and corrupted saves.
- `tests/decor.c` checks all single-piece designs, 4,000 placements, moving a sleeping Mochi, undo and redo, older saves and invalid choices.
- `tests/furniture.c` checks the furniture combinations, crowded layouts, duplicate selection, precise landings, fish tracking, sofa choice, box concealment, paw contact with the swinging ball, edits during visits, care priorities and travel.
- `tests/day.c` checks 24 simulated hours of play and compares all 21 meters, seven weights, stages, bond points and gold hearts through repeated save cycles. It shares the helpers in `tests/family_fixture.h` with the family tests.
- `tests/mobility.c` measures motion and energy use across all seven pets, five weights and four scales. It checks that heavier pets still reach food, beds and ledges.
- `tests/weight.c` covers food, low fullness, play, recovery, animated poses and migration. `tests/windows_weight.c` checks the controls against the packaged app.
- `tests/friendship.c` covers unlocks, timing, interrupted play, saved rewards and 8,400 frames. `tests/windows_friendship.c` checks the controls, rewards and migration against the Windows app.
- `tests/progress.c` covers growth, purchases and migration. `tests/windows_progress.c` drives the picker, failed writes, shared goals, two regular windows and the live layer preference.
- `tests/windows_family.c` drives adoption, keyboard selection, tricks, favorites, six guest windows, handoff, fetch, theft, Solo and saved invitations. `tests/window_fixture.h` contains shared window helpers.
- `tests/windows_home.c` follows the actual overlay in both directions, moves and minimizes Home, changes the decor, checks Cancel, tests a failed save and retry, and verifies saved layouts and all five furniture activities across restarts.
- `tests/windows_smoke.c` checks the compiled app on a virtual display. It exercises a movable Win32 ledge, a nap and jump on the ledge, popup commands, transparent layers, panel controls, keyboard navigation and reopening a running session.
- `tests/windows_restart.c` starts fresh processes to verify saving, restoring, removing toys, recovering from errors and acting independently after launch. `tests/save_fixture.h` isolates the Windows tests in temporary profile folders.

## Scope

This prototype uses the primary monitor's work area. Cursor location, window geometry and window handles stay in memory and are excluded from saves. Deskies does not move the pointer, read window contents, inject into games or register for startup. The desktop overlays let clicks through empty space. The visible pets, ball, bowl and bed accept clicks.

The launch check runs when Deskies starts. It does not monitor FiveM or other game processes. GitHub receives a normal HTTPS request, including your IP address and a Deskies user agent. No Deskies account, token, save data, cursor positions, window titles or pet information are sent. Checking needs GitHub access. Playing and saving work offline.

GitHub Actions checks the Windows build on Windows Server. The wider desktop suite uses Wine on Linux. Windows 10/11, FiveM, exclusive fullscreen games and protected desktops remain unverified.
