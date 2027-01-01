# Deskies

<img src="docs/icon.png" width="96" height="96" align="right" alt="Mochi holding a pink heart">

Raise a pixel-art pet on your Windows desktop. Choose from **66 Deskies**, build a Home with up to **16 rooms and yards**, and let your pets out to explore real window ledges. Free Play opens the full collection. Progression starts with one pet and a wallet you fill by playing together.

[**Download Deskies for Windows x64**](https://github.com/JalterPlays/Deskies/releases/latest/download/Deskies.exe) · [Release notes and checksum](https://github.com/JalterPlays/Deskies/releases/latest) · [Build history](https://github.com/JalterPlays/Deskies/actions/workflows/release.yml)

![Yuzu and Chai play catch, Mochi and Biscuit give chase, and friends dance and curl up for a nap](docs/together.gif)

[Meet all 66 pets](docs/field-guide.md) · [See all 66 pet kits](docs/pet-kits.md) · [Compare 198 coats](docs/coats-198.png) · [See the menu](docs/deskies-menu.png) · [Build a Home](docs/home-guide.md) · [Browse the 66 pet rooms](docs/pet-rooms.png)

## Toys, beds and chases

Each Deskie brings three items to Home and the desktop. **Toss** a fetch disc for Biscuit, guide a silk moth for Mochi to **Chase** or send Chai to **Bed** in a spa tub. The items change when you switch pets. Your placements stay put. [See all the kits](docs/pet-kits.png) or [look up an animal](docs/pet-kits.md).

[![Mochi, Peter, Chai, Ember, Pickles, Clover, Biscuit and Yuzu with their toys, beds and chase targets](docs/pet-kits-sample.png)](docs/pet-kits.png)

## Play together

Open **Together** on the care panel or right-click the active pet and choose **Play together**. Pick two portraits, then invite the pets if needed. Both can be guests while your main Deskie keeps playing. In Home, turn on **Rooms → Guests** or accept **Show guests**. On the desktop, the pair needs to be on the same monitor.

| Activity | What the two Deskies do |
| --- | --- |
| **Chase** | Take turns running and tagging each other. The slower friend sets the pace. |
| **Catch** | Bat a striped ball back and forth. Your own toy stays where you left it. |
| **Dance** | Trade steps and finish in sync. |
| **Cuddle** | Lean in to nuzzle and share hearts. |
| **Nap** | Curl up beside each other and recover energy. |

**Automatic play** starts on. Pets look for a partner when they’re free. Tired pets can rest together. Meals, room changes and player actions take priority. Turn off automatic play to choose games yourself, or use **Stop** to end a selected activity. Pair play can lift happiness and costs energy during active games. It does not award coins or replace your own [friendship activities](#friendship).

**Meet Peter**, a Cavalier King Charles Spaniel, in **Pets → River**. Type `Peter` or `CKCS` to find him. He starts in Ruby. Choose Blenheim or Tri-color in **Settings → Customize**. Peter is ready in Free Play and costs 25 coins at level 3 in Progression. Press **Bow** to see his royal bow, play Tug of war at Bond 12 or visit the kennel in **Peter’s Parlor**.

![Peter demonstrating his royal bow in Ruby, Blenheim and Tri-color](docs/peter.gif)

**Meet Yuzu** on the River page. Search for `capybara` to find both Yuzu and Chai. Yuzu costs 25 coins at level 3 in Progression and is ready immediately in Free Play. Try the Duck taxi trick or build **Yuzu’s Brook** under **Rooms → + Add → Pet rooms**.

### Play alongside a game

- **Settings → Deskies out** counts the pet you control. The default is **10**. Adjust by one or five, choose **Default 10** or **All 66**, then **Apply**. **Cancel** or Esc leaves the group alone. The setting applies to both modes. It changes how many can be out, without inviting or adopting more pets.
- When you lower the cap, extra guests wait with their invitations saved. Raise it again to bring them back. The Home room limit still applies. **Feed all** counts the pets out when you press it. A previously saved larger meal can rotate guests through the available places. Choosing one place ends the guest portions.
- **Settings → Performance** sets the drawing target. **Gaming** defaults to 30 FPS and gives other programs priority. **Low power** targets 15 FPS. **Smooth** targets 60 FPS. Actual frame rate depends on your PC. All three use the same care and movement timing.
- Minimize unused windows, put pets **Behind** a borderless game or choose a second screen in **Settings → Screens**. When **Behind** is selected, Deskies can skip drawing covered pets on one screen while pets keep moving on a second screen. It changes only its own process priority and leaves the game’s settings alone.

[See the three controls](docs/play-guide.png) · [Watch the play demo](docs/together.gif) · [Meet the pets](docs/field-guide.md) · [Set up guests at Home](docs/home-guide.md)

## Try the collection

- Open **Pets** and type `lemur`, `otter`, `unicorn` or `cats`. Right-click any result to see the pet’s **Guide**. Preview its trick, three coats, favorite snack, special game and preferred furniture.
- Try **Home → Rooms → + Add → Pet rooms**. Kiko’s Canopy comes with a swing, trampoline and a portrait of Kiko. Every Deskie has a design. You can also start with one of [24 indoor and outdoor themes](docs/room-themes.png).
- **Expand** a room for a loft. Turn on **Guests** to welcome invited friends. Open **Decorate** and click the little book to search furniture by name, pet or activity.
- Updating from 0.12.8 keeps both modes and all your rooms. Updating from 0.12.6 makes your original Home the first room in each mode. The new pets are immediately available in **Free Play**. Your **Progression** adoptions stay with you.

## Install and update

Save the standalone `Deskies.exe` in a folder you can write to. The build is unsigned. Windows may show an unknown-publisher warning. If you have Deskies 0.11 or earlier, use **Save & quit** and replace your old copy once. Your existing pets, toys and Home use the same save folder.

**Seeing repeated Later or Back buttons?** In versions 0.12.2 through 0.12.4, controls from other pages can cover Updates. Press **Esc**, choose **Save & quit**, then replace the old `Deskies.exe` with the [latest Windows build](https://github.com/JalterPlays/Deskies/releases/latest/download/Deskies.exe) and open it. Your save lives in a separate folder.

Deskies checks GitHub for the latest stable release in the background each time it starts. A second launch brings back your running session. If you’re renaming a room or decorating, it reopens Home with your draft intact. If you’re offline or already current, play continues without an alert.

1. A newer version turns **Updates** gold and sends a quiet Windows notification. If notifications are disabled, the button still shows **Update!**. Click it or the notification to see the new version. You can also check manually from **Updates** or by right-clicking a pet and choosing **Check for updates**.
2. Compare **Installed** and **Latest**. **Release notes** opens the GitHub release in your browser. Choose **Download update** to fetch the Windows build and verify its SHA-256 checksum. **Later** or Esc takes you back to play.
3. Choose **Save & restart** when you’re ready. Deskies saves your session, checks the file’s product name and version, keeps a backup beside the old executable and starts the new copy. If saving fails, the update stops. If Windows blocks replacement, the release page offers a manual download. You can remove the `.bak` file beside the executable after confirming the new version works.

An uninstalled download stays in memory until you quit. Only **Save & restart** installs it. **Save & quit** closes Deskies normally.

![The Deskies panel showing an available update and a verified download in a simulated upgrade](docs/updates.png)

## Choose how to play

- **Free Play** is available on the starter screen and under **Settings → Play mode**. All 66 pets and their friendship activities are ready to use. Each pet starts as an Adult. Open **Customize** to cycle through life stages and body shapes. The selected stage stays fixed. Feeding and play can still change a pet’s weight.
- **Progression** lets you raise a starter, earn coins and unlock new animals. You can return to it at any time, even if you switched modes before adopting your starter.
- Each mode keeps its own pets, names, care, invitations, toys and set of rooms. Free Play leaves your coins and bond progress in Progression untouched. Desktop settings apply to both modes.

Use **Pets** to choose a companion, then **Settings → Customize** to pick one of three coats. Coats are free in both modes. The tier groups related pets on the roster. For example, both Biscuit the corgi and Sunny the golden retriever are Tier 2 dogs. Unlocks in Progression use the level and price shown on each pet’s card. The five Tier 1 cats include a Siamese, a Persian and a Scottish Fold. The eight Tier 2 dogs include a husky, a poodle and a dachshund.

### Rename a Deskie

All 66 Deskies start with their original names. Click the name beside the portrait on the care panel, press **F2** there or open **Settings → Customize → Rename**. To name another pet without switching companions, right-click its entry in **Pets** and click its name in the **Guide**. In Progression you can rename a pet after adopting it.

Type up to 12 characters using letters A–Z, numbers, spaces, apostrophes, hyphens and periods. Include at least one letter or number. Choose **Save name** or press **Enter**. **Cancel** or **Esc** discards the draft. To go back, choose **Use default** and save.

Each mode remembers its own names. Search for either the current name or the original in **Pets** and **Decorate**. Two pets can share a name and still keep separate care, friendship, coats and room pins.

![Peter becomes Teddy on the care panel and in Pets, then returns to Peter with Use default](docs/rename.gif)

### Find a pet

| While browsing | Action |
| --- | --- |
| **Pets** | Browse Classic, Farm, Wild, Legends, Pals, Safari, Grove, Beyond and River. Scroll, use the side arrows or press Page Up / Page Down to change collections. Keys **1–8** select a row in the visible collection. |
| **Find** or **Ctrl+F** | Show all 66 portraits. Start typing directly from Pets for the same search. You can search a name, breed, animal or group and filter by All, Owned, Ready or Invited. Try `monkeys`, `snakes` or `mythical creatures`. |
| The portrait grid | Arrow keys move between matching pets. Enter chooses the highlighted pet. **1–9** opens a collection on an empty grid. Press **Ctrl+F** to start a name with a digit. Esc clears a search or goes back. |
| **Guide**, right-click or **F1** | See the pet in motion and find a room containing its favorite piece. Use the wheel or arrow buttons to browse matches. Click a coat or press **1–3** to preview it. **Settings → Customize** applies a coat. |
| **Kit** or **K** in Guide | See the toy and how it moves, the pet’s bed and an animated chase target. Browse with the arrows, even before adoption. Press **K** again to return. |

[All pets, adoption prices, favorite pieces and games](docs/field-guide.md) · [The three coats for every Deskie](docs/coats-198.png)

## Choose a starter in Progression

On your first launch, meet **Mochi** the tabby, **Biscuit** the corgi or **Clover** the bunny. Select a card to see the trick, then choose that pet for free. **Back** returns to the other two. Closing before you choose leaves all three available next time.

Existing saves keep your pets, invitations, rooms, toys, care, growth and friendship. A pet with 12 bond already has all four interactions. Pets from saves that predate growth start at Baby.

![Starter cards, a pet preview, the care panel and the activity list](docs/progression.png)

### Earn coins and adopt more pets

Click the **Goals** bar under your pet’s portrait. Complete **any three different activities** for a level. Each earns 5 coins and a star. The third adds a 5-coin bonus and starts a fresh card. One full card earns 20 coins, enough to bring home another starter. Stars and coins are shared across pets. They never expire.

- Pet your Deskie, finish a trick, serve a meal or send your pet to bed.
- Get your pet to bat a toy, catch the moving lure, travel between Home and the desktop or interact with furniture at Home.
- You earn the star when the interaction succeeds. Repeating an activity on the same card or leaving a pet to play on its own earns no extra coins.

Open **Pets** to preview any locked friend. The card shows the level and price. Confirm **Adopt** to spend the coins, or choose **Back** to keep them. You can save up for any available pet. The level stops at 99 and the wallet holds 9,999 coins. Here are a few milestones. See the [field guide](docs/field-guide.md) for every adoption.

| Pet | Required level | Coins |
| --- | ---: | ---: |
| Any starter you didn’t pick | 2 | 20 |
| Sunny | 2 | 20 |
| Maple | 4 | 50 |
| Bamboo | 6 | 80 |
| Pickles | 8 | 120 |
| Ember | 12 | 180 |
| Sol the phoenix | 14 | 200 |
| Nova the unicorn | 16 | 230 |
| Gale the griffin | 18 | 250 |
| Yuki the kitsune | 20 | 275 |
| Astra the pegasus | 22 | 300 |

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

Every Deskie has a [snack and a three-tap game](docs/field-guide.md). Here’s what to try with the Classic collection.

| Pet | Favorite snack | Best friends game |
| --- | --- | --- |
| Mochi | Tuna roll | Toss a ball of yarn for Mochi to bat. |
| Biscuit | Dog biscuit | Throw a flying disc for Biscuit to catch. |
| Sunny | Chicken | Play a round of stick toss. |
| Clover | Carrot | Make a butterfly flutter above Clover. |
| Maple | Berry | Scatter leaves to make a crown. |
| Bamboo | Bamboo | Help Bamboo play a drum solo. |
| Pickles | Fish | Build a snow pal one piece at a time. |
| Ember | Pepper | Light three stars with puffs of fire. |

![The Classic Deskies show their high fives, cuddles, favorite snacks and games in separate sessions](docs/friendship.gif)

### Growing up

Each Deskie grows independently. Look below your pet's name for its current stage or open **Goals** for progress toward the next stage. Each real hour adds one growth hour, even while Deskies is closed. The selected pet and invited friends present in the room or on the desktop earn three extra hours per active hour. Each bond point adds **15 minutes** of growth, including those from first plays.

| Stage | Growth since adoption | Adult size | What you'll see |
| --- | --- | --- | --- |
| Baby | Adoption | 40% | A tiny sprout |
| Teen | 1 day | 60% | A flower |
| Young Adult | 3 days | 85% | Two clips |
| Adult | 7 days | 100% | The original coat and markings |
| Old | 30 days | 100% | A softer coat, silver brows and the first grey hairs or pale markings |
| Elder | 60 days | 100% | A much more silver coat, a white tuft and round glasses when awake |

Open **Settings → Customize** to see a height chart and your pet's size. In **Free Play**, tap **Stage** to cycle through all six ages. In **Progression**, new stages appear as soon as your pet reaches them. Elders stay with you permanently and keep all their tricks and interactions.

The same growth applies to all 66 pets and all three coats, including friends at Home and on the desktop. Each pet keeps its own build. Toys and furniture stay the same size. Even the smallest Baby can still travel between stacked screens.

![Mochi, Peter, Clover and Ember from Baby to Elder at 40%, 60%, 85% and full size](docs/growth.png)

### Feeding and weight

Click the shape beside **Fullness** to open **Weight**. The marker shows where your Deskie is between sizes. You can feed them or toss a toy right from that page. Each pet keeps its own shape at Home, on the desktop and after a restart. [Watch Mochi eat two extra bowls](docs/weight-panel.gif).

![The Classic adults at the same scale, from Skinny through Slim, Regular and Chubby to Round](docs/weight.png)

- **[Every Deskie has a favorite](docs/deskies-menu.png).** Select a pet to see its food on **Feed** and in a stocked bowl. Mochi eats tuna rolls, Clover gets carrots and Peter gets liver bites. Each bite takes one piece from the bowl. Switching pets keeps the remaining portions. Regular meals are available from the start. The separate snack activity unlocks at Bond 6.
- **Feed the group.** With friends on the desktop or guests in the current room, the button shows the number of diners, for example **Feed all 3**. Each gets one portion at the shared bowl, even if they have to jump back from another screen. The bowl and Feed button switch to each diner’s food in turn. Already-full pets get a portion too, so watch their weight.
- **One turn each.** The pets present when you click are the ones who eat. Another click during the meal won’t double the portions. Inviting a friend later adds them to the next round. Dismissing a friend skips their remaining bites. Putting everything away, traveling or moving to another room ends the round. Saving and reopening resumes unfinished portions. One round can complete the meal goal once.
- **Solo meals.** When only one pet is present, **Feed** serves the selected pet. A bowl gives three bites of 15 fullness points. **Extra bowl** means the serving would take that pet past 100%. Fullness stops at 100% and any surplus adds weight. Starting at Regular with a full tummy, one extra bowl usually makes your pet Chubby and a second makes them Round.
- **Missed meals.** Starting at the middle of Regular, about 10 minutes at 20% fullness or less makes a pet Slim and 20 minutes makes them Skinny. Time only counts while your Deskie is at Home or out on the desktop. Quitting Deskies freezes their weight. Leaving food out with **Stock bowl** lets hungry pets eat on their own.
- **Recovery.** Normal meals help a thin pet fill out. With enough food, weight drifts back toward Regular. Moving, batting toys, fetching and catching the lure help work off extra weight. Play alone cannot make a pet skinny. Both ends of the scale are reversible and pets never die.

Favorite snacks and bamboo you offer can also add weight. Only food your pet actually eats counts. Filling the bowl for later or stopping before the first bite leaves weight unchanged. A pet visiting the bamboo grove on its own stops at full. Weight and age are independent, so a Baby can be Round and an Elder can be Slim.

#### Movement and energy

The **Weight** page shows how each shape affects your pet. Speed, jump height and active energy use are relative to that pet at Regular weight.

| Shape | Speed | Free jump height | Active energy use | Maximum energy |
| --- | --- | --- | --- | --- |
| Skinny | 20% slower | 30% lower | 35% more | 70% |
| Slim | 10% slower | 15% lower | 15% more | 85% |
| Regular | Usual | Usual | Usual | 100% |
| Chubby | 15% slower | 20% lower | 25% more | 100% |
| Round | 30% slower | 40% lower | 50% more | 100% |

[Compare Mochi’s jumps side by side](docs/jump-comparison.gif). The markers show the highest point of each jump.

Every body shape can still reach food and beds, use furniture and return Home. Pets can move closer before jumping or take a lower arc. A thin Deskie’s energy bar shows the current limit. Meals can raise that limit, then a nap replenishes the extra energy.

### Switch and invite

Choose **Switch** on an adopted pet to make it your lead. Fullness, happiness, energy and weight follow the selected pet.

- Click **+** to invite a pet you own. The default desktop group is **10 total**, including your lead. Open **Settings → Deskies out** to choose any maximum from one to 66. At the limit, **Max** opens the same setting. With **Rooms → Guests** on, up to two invited friends can visit a cozy room or four can visit a wide room. The rest wait for a free place or the next outing.
- Click a friend in the room or on the desktop to take control of that pet. The previous pet keeps its place in the group. The star on the Pets page marks the pet you control.
- Use **−** to dismiss one friend, **Solo** to dismiss everyone or **Done** to return to the controls. On the Pets page, keys **1–8** select the corresponding row and Esc goes back.
- Friends explore on their own, greet each other with hearts, and take turns with idle toys. A hungry friend takes one portion from a stocked bowl. A tired one can borrow the bed. A bored one can play with the loose toy. Your selected pet gets first use of the toys.
- **Send Home** clears the desktop and brings the lead to its pinned room, or to the current room if there’s no pin. The invitation list is remembered. Each visitor keeps separate stats. Pets who are away keep their care levels until they return.

### Tricks and favorites

Click the button between **Home** and **Let Out** for a trick. Its name changes with the pet. You can also right-click a pet to find the same command. If the pet is falling, the trick waits until it lands. The [full field guide](docs/field-guide.md) lists all 66 tricks. The table below covers the Classic page.

| Deskie | Trick and play | Favorite furniture |
| --- | --- | --- |
| **Mochi** · Tabby | Crouches for a pounce, then springs forward. | Scratching post |
| **Biscuit** · Corgi | Wags and digs. After the first bat, carries the disc back toward your cursor or the starting spot. | Kennel |
| **Sunny** · Golden Retriever | Bounds forward with a tail wag and brings the tennis ball back. | Kennel |
| **Clover** · Bunny | Twitches her nose and kicks out in a double hop called a binky. | Bunny tunnel |
| **Maple** · Fox | Dives after toys and carries the pine cone to the far end of the floor. | Hollow log |
| **Bamboo** · Panda | Rolls into a ball, then sits up to chew bamboo. | Bamboo grove |
| **Pickles** · Penguin | Waddles on foot and slides belly-first on the floor or a window ledge. | Ice rink |
| **Ember** · Dragon | Flies to a clear window top or across open space and sneezes a spark on landing. | Ember nest |

![The Classic collection in eight separate views, each pet using its favorite](docs/favorites.gif)

Choose **Decorate** and click the book, then **Add favorite**. Save and click the new piece in Home, or press **V** while Home has focus. Any pet can use any interactive piece. Try the crane for a plush toy, the train for a ride or the waterfall for a splash.

## Deskies Home

New profiles start with a furnished room. Drag the peach title bar to move Home. The light changes with the computer’s clock.

- **Let Out** makes your Deskie hop onto the sill, crouch and jump out. The landing spot favors open floor beside Home.
- **Send Home** brings the pet back to the sill. You can move or minimize the room during an outing. Deskies restores it and aims for its current position.
- Travel is available in Home, on the panel and in the right-click menu. **Jumping...** temporarily locks the care buttons and pet selection until landing.
- **Home** on the panel brings the room forward. **Panel** in Home reopens the controls. Minus or Esc minimizes the room. A pet can keep playing inside while it’s minimized.

The desktop and every room keep separate beds, toys, bowls and food supplies. The panel controls the current space. Desktop toys disappear when you go inside and return on the next outing. Large furniture stays in its room. Both the guided lure and casual cursor chase work within the current play area.

### Dock the control panel

Click **Dock** beside **Panel** in Home’s title bar to attach the controls on the right. **Shift-click Dock** to start on the left. Drag the paw on Home to move both windows together.

![Ziggy in a snowy room with the care panel docked on the right](docs/docking.png)

- **Switch sides** with Shift-click on **Undock**. The windows trade places in the same space.
- **Separate them** with **Undock**, or pull the panel away by its title bar. To snap it back, line up either side of Home until the mint edge appears, then release. Hold Ctrl while dropping to keep it separate.
- **Minimize Home** to put both docked windows on the taskbar. Restore either one or reopen Deskies to bring both back on the same side. To keep Home open, minimize just the panel with its own minus button. A floating panel stays independent.

Deskies remembers the side across restarts and both play modes. A wide room scales down when necessary to fit the selected display. If the display is too small even at minimum size, docking pauses until there’s room again.

### Add rooms, yards and a loft

Each play mode has **16 room slots**. All spaces and decorations are free. Press **R** in Home to open Rooms. Select a thumbnail and **Visit** it, or use the title arrows or Page Up / Page Down to travel directly between rooms. Each room saves its own lighting, view, layout and toys.

| In Rooms | What it does |
| --- | --- |
| **+ Add** | Choose a blank canvas, 15 furnished indoor themes or eight yards. **Pet rooms** opens a second collection of 66 editable designs. Browse with the wheel or page arrows, then choose **Create room**. |
| **Expand** | Adds 50% more floor space, two furniture slots and a loft. Click the ladder or press **U** to go up or come down. The bed, bowl and toy can all fit upstairs together. Clear the extension and keep four pieces or fewer before shrinking. |
| **Rename**, **Move** and **Copy** | Name a room, reorder it or start an independent copy with an empty bowl. **Remove** asks for confirmation. The last room stays. |
| **Pin** and **Guests** | Pin the selected room to your current pet. An invited friend pinned here has priority for an indoor place. Friends pinned elsewhere wait for their own room. Indoor visits start off. |
| **Explore** | Lets an idle pet move on to the next room after about two minutes. Meals, rest and your commands take priority. |

[See all 90 designs and every furniture interaction](docs/home-guide.md)

## Nap, hide and play at home

Every Deskie can do the activities below. Mochi demonstrates them in the walkthroughs.

![Mochi curls up on the sofa, peeks out of a cardboard box and bats the hanging ball three times](docs/home-comfort.gif)

Open **Decorate** and add a **Sofa**, **Cardboard box** and **Cat tower**. Choose **Save layout**, then click a piece in Home. Each activity is also in Mochi’s right-click menu when the matching piece is in the room.

| Click in Home | Shortcut | What to watch for |
| --- | --- | --- |
| Sofa | **S** | Mochi hops onto the cushions for a 15-second nap. His energy rises by three points per second. Click the sofa again or choose **Wake up** to see him stretch and hop down. |
| Cardboard box | **H** | He ducks out of sight and peeks over the rim twice. Click the box again to call him out early. A full game earns three happiness points. |
| Red ball on the tower | **B** | He jumps to the lower platform, tracks the ball and swats it three times. A full game earns five happiness points and costs two energy points, plus the energy used to move. |
| Tower frame | **T** | He climbs to the top perch. |
| Aquarium | **F** | He settles beside the tank and follows the fish. |

The shortcuts work while Home has focus and the editor is closed. With several copies, repeat a shortcut to visit the next one or click the one you want. The hanging ball comes with the tower. **Toss** controls the separate loose toy.

Mochi can discover the box on his own. On each tower he alternates between climbing and batting the ball. He saves the sofa for nap time. You can still use **Let Out** mid-activity. He leaves the furniture indoors and takes his care levels with him.

## Climb the tower and watch the fish

![Mochi scrambles up the cat tower, rests on the top perch, then hops across to watch two fish and raises a paw to the glass](docs/home-play.gif)

Add a **Cat tower** and an **Aquarium** in **Decorate** and choose **Save layout**. Mochi visits them on his own when he's home and has time to play. Meals, naps and your commands take priority. **Stay here** pauses spontaneous visits.

To invite him over, click the tower or aquarium in the room. He'll climb the post, settle on the top perch and jump back down, or hop onto the aquarium shelf and follow the fish with his eyes and a paw. Each activity can earn him three happiness points.

Right-click Mochi and choose **Jump down** to end a visit early. If you move a piece while he’s perched, napping, hiding or playing and save the layout, he moves with it. Removing that piece lets him land safely.

## Decorating Home

![The room picker, furniture catalog, yards and finishing details](docs/home-tools.png)

Choose **Decorate** in the title bar. Checkmarks show the current finishes. While you decorate, your Deskie peeks over the picker, the care panel steps aside and the simulation pauses. You can decorate even when your pet is on the desktop.

| Page | Choices |
| --- | --- |
| **Classic, Nature, Studio, Arcade, Haven** | Mix 20 wallpapers, 20 floors, 20 beds and 20 rug options including no rug. Each page has 13 furniture choices. **F** finds the current pet’s favorite palette when the search box is closed. |
| **Items** | Open the book, press **/** or use **Ctrl+F**. Search all 65 pieces by name, pet or activity. Try `piano`, `Kiko`, `nap` or `hide`. Enter adds the top match. **Esc** clears a search. |
| **Yards** or **O** | Turn the room into a farm, brook, beach, alpine clearing, cherry grove, glowing forest, floating island or rooftop. Pick from six fences and six paths. Choose **Indoors** to bring back the indoor design. |
| **Details** or **D** | Choose from six options each for light, weather, string lights, curtains, wall art and shelf decorations. A framed pet portrait remembers the pet and coat it shows. |
| **View** | **V** and **Shift+V** switch scenes in either direction. There are 16 animated indoor views and eight outdoor landscapes. |

Use the arrows, mouse wheel or Page Up / Page Down to browse pages. A cozy room fits **four pieces**, an expanded room **six**, including duplicates. The rug, bed, bowl and toy have their own space. [Browse the catalog](docs/home-guide.md#furniture-and-activities).

- **Add** a piece by clicking its furniture swatch. Click again to add another copy. A small number shows how many you have of each kind.
- **Move** a piece by dragging it along the back wall. Neighbours slide aside to make room. Drag past another piece to swap sides.
- **Remove** a piece by selecting it and clicking **Remove** or pressing Delete. You can also right-click it while decorating. Other copies stay in place.
- Slide the rug across the floor. Drag the bed, bowl or toy onto the floor, windowsill, outdoor bench or loft. They snap to open spots. On the loft, nearby items slide apart to make room. Undo puts all of them back in one step. Choosing a bed brings it back if it was put away. If Mochi is asleep in it, he stays asleep when you move it.
- **Undo** and **Redo** work with Ctrl+Z and Ctrl+Y. Each drag counts as one change.
- **Reset** restores the original design and positions of visible items. You can undo it. The amount of food in the bowl stays the same.
- **Save layout** or Ctrl+S saves the current room in your active play mode and returns to play. Look for **Layout saved!**. If writing fails, your draft stays open so you can retry. Read-only profiles can preview designs with saving disabled.
- **Cancel** or Esc discards the draft. During a drag, the first Esc cancels just that move. Minimizing keeps your draft open.

The picker and room scale together to fit the display used for Home. Home returns to its previous position when you finish, unless you moved the editor. The wallpaper and flooring belong to the selected room. Your computer's wallpaper and the toys on the desktop stay as they were.

## Independent care

New rooms have a bed, a stocked food bowl and a toy. **Set out all** adds missing items in the current space and leaves existing items and partial meals alone. When all three items are out and the bowl is empty, choose **Stock bowl** to leave food for later. **Feed** calls the selected pet to eat immediately.

You can hide the panel and keep playing your game. Thought bubbles show what your Deskie is looking for.

| When | What the selected pet does |
| --- | --- |
| **Fullness falls to 40%** | Walks or jumps to the bowl and eats what’s left. At an empty bowl, waits and asks for food. A reminder can appear after five minutes. |
| **Energy falls to 20%** | Looks for the nearest available bed, sofa, kennel or nest at Home, or a bed on the desktop. Without a resting spot, naps in place. Waking the pet early gives it 30 seconds before it tries again. |
| **Happiness falls to 40% or 90 seconds pass without play** | Chases and bats a resting toy. At least a minute passes between games the pet starts. Sleeping, pausing and playing with toys stop the boredom clock. |

A stocked bowl usually comes first. At 8% energy or less, sleep comes first. Rest takes priority over an empty bowl and play. Your commands, dragging and **Stay here** take priority over new decisions. Pets leave put-away toys alone and wait for you to start a chase with the lure.

## Control panel

Drag the peach title bar to move the panel. To keep it beside Home, [dock the panel](#dock-the-control-panel) and drag Home’s paw instead. Hold Ctrl as you drop the panel to keep it separate.

The portrait and the line under the name follow what the selected pet is doing. Click the portrait to give your Deskie a heart.

| Meter | How to read it |
| --- | --- |
| **Fullness** | 100% is full and 0% is empty. Each bite adds 15 points, up to 45 for a full meal. |
| **Happiness** | Petting, eating, playing, doing tricks and greeting friends raise spirits. Mood drifts down slowly while awake, a little faster when very hungry. |
| **Energy** | 0% is exhausted. A nap restores three points per second up to the current limit. Slim pets can reach 85% and Skinny pets 70%. All other pets can reach 100%. |

Choose **Feed**, **Feed all**, **Extra bowl**, **Toss**, **Bed** or **Chase**. **Bed** becomes **Wake up** during a nap, even on furniture. Move the pointer into the room or onto the desktop where the pet is playing to guide the animal’s animated lure. **Stop** switches it off. **Put away** clears the bed, bowl, toy and lure in the current space. The room design stays in place.

Tab and Shift+Tab cycle through the controls. Arrow keys move through them in order. Enter or Space activates a focused control. The window title includes the current pet, percentages, weight and activity for assistive tools.

**Save & quit** in the title bar or **Quit Deskies** in the right-click menu saves and exits. **Esc** or **×** on the main panel saves and hides it. Your pets keep playing. Right-click the selected Deskie and choose **Open control panel**, use **Panel** in Home or launch Deskies again to bring it back.

## Picking up where you left off

Each new pet starts at Regular weight with 37% fullness, 58% happiness and 76% energy. Weight and all three levels, including fractional points, stay frozen while Deskies is closed. The next session restores who you adopted, who you selected and who you invited. Pets start fresh activities in the last space you chose. Quitting mid-jump saves the destination.

The desktop and every room keep the positions of their beds, bowls and toys and any remaining food. Positions scale with the usable desktop. If a ledge is gone, gravity takes over. The toy starts at rest with the chase switched off. Home reopens at its default window position with your saved room order, pins, designs, views and placements.

Deskies saves when you adopt, switch, rename a pet, earn a star, finish a friendship activity, grow into a new stage, change docking, window settings or invitations, edit the room list, choose **Save layout**, finish a trip, hide the panel, quit or end your Windows session. It also saves about once a minute during play. Each Windows user has their own `%LOCALAPPDATA%\Deskies\Mochi.sav`. That original filename now covers every pet. The file stays on the computer running Deskies. There is no account or online sync.

The **version 15** save remembers whether the panel floats or joins the left or right side of Home. Earlier saves start with separate windows and keep any custom names from version 14. Saves from 0.12.8 through 0.12.11 keep both modes, each pet’s care, growth, friendship and coat, both floor plans, unfinished meal portions and desktop preferences. Existing pets retain their original names until you choose a new one. A 0.12.6 save (format 10) keeps its two separate modes. Your original room becomes the first room in each existing mode. Free Play gains the full roster. Older formats 1–9 import into Progression. Profiles without weight or Home data start with Regular weight or a furnished room. Keep a copy of your old save if you plan to go back to an older app.

Deskies writes and flushes a temporary file before replacing the main save and refreshing `Mochi.bak`. If the main file is missing or damaged, Deskies tries the backup and shows **Save recovered** on success. If both copies are missing or damaged, it starts with defaults. An inaccessible or newer file opens read-only. **Save unavailable** warns if saving fails. When quitting, you can cancel and keep playing or exit without saving.

## Toys and furniture

Right-click the selected pet to bring out a toy, bed or bowl. Use **Decorate** in Home to add or remove the larger furniture.

| Menu command | How to use it |
| --- | --- |
| **Toss** | Click the toy for another toss, or drag and flick it. The faster the release, the farther it goes. Hold it still before letting go for a straight drop. Most pets bat it twice. Biscuit brings it back and Maple runs off with it. |
| **Fill food bowl** or **Give an extra bowl** | Your Deskie approaches the mint bowl, takes three bites and gives you a heart. Click the bowl to serve another helping. |
| **Send to bed** | Click the bed to call your Deskie for a nap. Click the sleeping pet to wake it. |
| **Chase** | Move the cursor to guide a lure such as a fluttering moth or a swimming koi. Try a low sweep for a paw swipe or a higher one for a jump. Aim just above a clear window top to lead your Deskie there. Toggle the command again to stop, or leave the pointer still for ten seconds. |

Drag the bowl or bed above a wide, clear window edge and release. It lands on the sill, rides along when the window moves, and falls if the ledge goes away. The toy can bounce off window tops, the bowl and the bed. The bed and bowl stay put until you drag them or their support changes.

Right-click the toy, bed or bowl and choose **Put this away** to remove it. Right-click the selected pet and choose **Put everything away** to clear the bed, bowl and toy and end the chase. The lure lets clicks through. It works independently of **Chase cursor**, which controls casual pursuit.

## Playing on the desktop

Use the **sliders** at the top left of the care panel or right-click a pet and choose **Desktop settings**. **In front** keeps pets and toys above ordinary windows. **Behind** lets the active window cover the pets and toys wherever they overlap. Switch apps and the group follows the new foreground window without taking focus. The setting survives restarts. Home and the panel stay ordinary windows.

![Settings pages showing sample displays and app names, mode selection, Sunny’s coat choices and the pet list](docs/settings.png)

### Screens and ignored apps

- **Screens → Follow main screen** keeps everyone on the primary display. Choose a numbered screen to keep the pets, Home, panel and toys there while a game occupies another display. Disconnect it and Deskies uses the main screen until it returns.
- **All screens** lets pets hop between displays on their own. Right-click a pet and choose **Jump to next screen** for an immediate trip. The panel, Home and shared toys use the primary screen. Pets come back to use them.
- **Ignored apps** lists visible apps, including overlays with no title. Select your crosshair app to ignore its windows. Use **Add .exe** if it is missing. Selecting a file only saves its name. Deskies never runs it. Select a checked entry again to remove it, even after the app has closed.
- Save up to 16 executable names. The exclusion applies to all windows of the same executable. Pets and toys pass over ignored ledges. Cursor chasing pauses when an ignored app is active or the pointer is over its overlay. A full-screen transparent overlay can cover the whole display.

![A separate Notes window covers sleeping Mochi and the toys in Behind mode. In front keeps them visible over the same window.](docs/layering.gif)

![Ember flies to a moving window while friends roam](docs/friends.gif)

### Climbing, jumping and flying

Open **Pets** and search for **climbers**, **jumpers** or **flyers**. Right-click a portrait to see that Deskie’s movement and trick in the guide. Then right-click the pet on the desktop to choose a route.

- **19 climbers** can grip a window, Home, the panel and the sides of a monitor. Mochi scrambles, Bamboo hugs the frame and Noodle coils upward. Climbers can also jump between ledges.
- **39 jumpers** have different takeoffs and arcs. Peter bounds, Nelly crouches into a bounce and Nugget flutters. Search for **leapers** to find the 15 with extra spring, including Clover, Roo and Sprout.
- **8 flyers** use their wings to glide to a landing. Fig swoops and Hoot glides gently. Puddle can fly to a window and still splash on command.

Every Deskie can reach high windows, the loft and the top of the tower. With **Settings → Screens → All screens**, every Deskie can cross the full height of a display, including when one monitor sits above another. Weight affects timing and the extra height above a landing. It never cuts off a route.

![Mochi climbs, Peter bounds and Ember flies. A second group moves between windows, then three pets cross stacked monitors.](docs/window-routes.gif)

This preview uses the game’s movement and sprite code with simulated windows.

| Gesture or right-click command | What happens |
| --- | --- |
| Click | Pet the selected Deskie for a heart or wake it up for a stretch. Click a friend to select them. |
| Drag and release | Pick up the selected pet, then let gravity choose his next landing. |
| Move a visible cursor nearby | The closest interested pet follows along the floor or ledge, brakes and reaches out. |
| Chase cursor | Toggle automatic pursuit for this session. A hidden pointer never starts a chase. |
| Take a nap / Wake up | Take a 15-second nap or wake up early. Automatic naps last 8–17 seconds. |
| Stretch | Yawn, extend the front paws and lift the tail. |
| Climb window | From the floor, walk to a clear side, spring to the frame, climb and pull up over the rim. |
| Crawl around Home / Crawl around panel | Follow the exposed edges, cross the top when there is room and hang underneath if the lower edge is clear. |
| Climb screen edge | Climb the nearest side of the current screen and spring back in. |
| Jump to window / Fly to window | Pick an open spot, wind up or spread wings, then land on the moving ledge. Home and the panel have their own entries. |
| Jump across screen / Fly across screen | Cross to the opposite side of this screen. |
| Jump to next screen / Fly to next screen | Visit the next connected display in All screens mode. |
| Stay here / Resume roaming | Pause or resume independent movement. Explicit play commands, gravity and moving surfaces still work. |
| Jump / Quit Deskies | Jump from a surface or exit the app. |

**Climb window** needs an exposed ledge on a restored window. At the normal 3× scale, leave at least 132 px above the window, 117 px to one side and 135 px of visible height. **Home** and the **panel** also support shorter routes when the top is blocked. Moving a window too quickly, covering the route or minimizing the window makes the pet let go safely.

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
| `make smoke-settings` | Exercises mode changes, custom coats, group meals and exclusions with two click-through overlay windows in a separate process |
| `make smoke-displays` | Tests side-by-side and stacked displays in Wine. Disconnect and reconnect one screen, hide a game of tag behind another window, then use the right-click menu to send all 66 pets down and back up the stack. |
| `make test` | Runs all 66 pets through naming, movement, care, toys, group meals, climbing, display changes, play modes, friendship, furniture, rooms, yards, lofts, save migration, damaged saves and preview replays |
| `make kits` | Render the illustrated chart and sample in `build/pet-kits*.png` and the 36-second tour in `build/Pet-kits.mp4`. Run `build/kitbook --table` for the Markdown tables. |
| `make test-appearances` | Reloads each of the 5,940 Free Play looks in both room widths, plays all 64 furniture activities and uses the bed, food bowl and toy on a full loft. Allow several minutes. |
| `make soak` | Simulates two 24-hour runs. One covers desktop travel, window changes, goals and friends. The other fills both homes, switches modes, edits occupied rooms and checks saved data across hundreds of restarts. |
| `make sanitize` | AddressSanitizer and UndefinedBehaviorSanitizer for the portable simulation, save format, tests and animation renderers |
| `make lineup` | `build/Lineup.mp4`, `build/Lineup.gif`, `build/Favorites.gif`, `build/Home-tour.mp4` and `build/Desktop-tour.mp4` |
| `make climbing` | Renders all 19 climbers in three six-second groups to `build/Climbing.gif` |
| `make playdate` | Renders Home, desktop and Settings in `build/Playdate.mp4` and a short loop in `build/Playdate.gif` |
| `make build/load.exe` | Builds an optional Windows benchmark. With `Deskies.exe` beside it on an isolated Windows display, `load.exe --verify` checks priority, drawing behind a game and guest window cleanup after switching between 66 pets and one. `load.exe 25` measures CPU time and working set for 25 seconds per scene. Use `load.exe 25 game low` for the default ten pets in front of a blank borderless window in Low power. |
| `make growth` | Compare all six stages in `build/Growing-Up.png` and `build/Growing-Up.mp4`. |
| `make friendship` | Compares each pet’s four unlocks in `build/Friendship.mp4` and `build/Friendship.gif` |
| `make preview` | Everything from `make lineup`, `make playdate` and `make friendship` plus `build/Mochi.gif`, `build/Mochi.mp4`, the close-up `build/Home.gif` and `build/home-editor.png` |
| `make smoke-collection` | A longer playthrough at normal speed. Check all 66 sets of Toss, Bed and Chase controls, create and remove all 90 designs, play with each pet’s favorite in its own room, visit all 66 lofts and ride both sides of a moving window with every pet. Allow about half an hour. |
| `make smoke` | Drives the Windows application on disposable 1280×800 Xvfb displays. Checks all nine roster pages and guide cards, a 65-guest desktop, Home, room management, catalog controls, travel and restarts. Requires Wine 10 with wine64, xvfb-run and xauth. |

Set `ZIG` to the Zig binary if it is outside PATH. Run the commands from the repository root. Use a disposable cloud environment for the integration tests. Each test creates an isolated profile for its child process.

The lineup uses the app’s sprite renderer. The Home tour follows eight sessions at a time through favorite furniture, the tower, hanging ball, aquarium, sofa and box. The desktop tour uses scripted cursor and window positions to check climbing, moving ledges, landings, chases, meals, naps and greetings. The comparison layouts and scenery belong to the previews. In the app, invited friends share the same desktop.

The four cast previews accept `--page 1` through `--page 9` before their other arguments. For a single 1280×800 still from Wild, build `make build/lineup` and run the following command in the cloud checkout.

```bash
build/lineup --page 3 96 | ffmpeg -f rawvideo -pix_fmt bgra -s 1280x800 -i - -frames:v 1 build/wild.png
```

The **35-second Mochi walkthrough** uses the app’s editor, artwork, simulation and save format. Its 875 frames show a scripted pointer adding three pieces to the nightstand, saving, napping and waking, two peeks from the box and three swipes at the hanging ball. The Windows tests separately launch fresh processes and read back real files.

### Publishing a Windows update

Every push to `main` starts [Release Deskies](https://github.com/JalterPlays/Deskies/actions/workflows/release.yml). Use a feature branch for unfinished work. A push with several commits builds one release at the last commit. Tags and pull requests do not publish builds.

1. The runner adds the workflow run number to the base patch in `version.h`. Run 1 on base 0.12.0 produces `v0.12.1`. The panel, Windows file properties and release tag get the same version. Only the build checkout changes. There is no version commit to push back to `main`.
2. Linux runs the release tests, simulation and both day-long replays, builds with Zig 0.13.0 and creates the checksum. A Windows runner checks the pet limit, shared games, drawing under fullscreen and transparent windows, version and icons, then exercises a simulated update, including rollback and a real restart of this build. It also records Deskies CPU time and memory with ten pets in front of and behind a blank borderless window. Those measurements describe the runner, and do not predict the frame rate of a game. It then tests starter choice, adoption, saving and both display modes across two active windows. It also checks friendship unlocks, a stage change, desktop play, weight changes in both directions and an upgrade from an earlier save format. The Windows tests check every pet’s right-click menu with all 65 furniture choices, open all 66 guide cards, adopt and play with every pet, invite 65 companions to the desktop, share an indoor meal and run through all eight editor pages. They check all 66 pets and three toys together against a borderless window as it switches to always-on-top. They also exercise 16 rooms, a loft, a failed save and a relaunch during a room edit.
3. Only the publishing job has write access. It includes the push’s last commit title and links to the play instructions and both guides at that exact version in the release notes, uploads `Deskies.exe` and `Deskies.exe.sha256` to a draft, checks GitHub’s size and SHA-256 for both, then publishes. Older runs finishing late cannot replace a newer version as latest. Existing installations check at launch or from **Updates**.

For a failed build, open its run in Actions and choose **Re-run all jobs**. A retry keeps the same version, can resume an interrupted draft and leaves a published release untouched. Failed pushes can leave gaps in patch numbers. Keep the workflow filename stable so its counter continues. To reproduce a release version in a fresh checkout, run `python3 scripts/release.py stamp NUMBER` once using its Actions run number before `make release`.

The original `v0.12.0` carries the files under `dist/` on its tag. Leave that folder off `main` so the updater selects the standard release attachments for newer builds.

The app reads the GitHub `releases/latest` redirect and accepts only numeric Deskies tags. It fetches both files from the same version and source over HTTPS, with a 16 MiB executable limit. It never downloads executable code from a moving branch. GitHub hosts both files. The checksum detects a wrong or damaged download. It does not authenticate the publisher independently of GitHub. The public release must be accessible without credentials.

## Project layout

- `assets/Deskies.ico` contains 11 sizes from 16 to 256 pixels. `deskies.rc` embeds it in the executable for Explorer, both taskbar windows and the update notification.
- `species.h` keeps stable pet IDs, default names, tiers and coats. `pet_names.h` validates and looks up saved names. `coats.h`, `poses.h`, `wild_face.h`, `wild_body.h`, `silhouettes.h`, `features.h` and `markings.h` draw the pets. `stride.h`, `wild_motion.h` and `play_pose.h` handle movement. `tricks.h`, `wild_tricks.h` and `extra_tricks.h` animate tricks. `climbing.h`, `wild_climb.h` and `edges.h` cover climbing and hanging. `perches.h` handles takeoffs and moving ledges. `screens.h` handles monitor crossings.
- `progress.h` defines adoption costs, stars, the shared wallet and each pet’s growth clock. `progress_page.h` draws the starter, adoption, and Goals pages. `settings_page.h` and `win_settings.h` handle the settings pages.
- `friendship.h` defines the unlocks, favorite snacks, games and tap timing. `bond_art.h` draws the interactions and `bond_panel.h` renders the Bond page and play controls.
- `together.h` and `pair_moves.h` coordinate both participants. `pair_art.h` draws contact poses and props. `pair_controls.h` and `pair_panel.h` handle player choice, invitations and automatic play.
- `performance.h` and `win_performance.h` separate draw schedules from fixed motion ticks. `tests/performance.c` checks elapsed time and sprite mapping. `tests/windows_load.c` uses a separate process and a blank borderless foreground window.
- `pet_kit.h` pairs each animal with its three items. `toy_shapes.h`, `lure_shapes.h`, `kit_art.h` and `kit_beds.h` draw the kits. `tests/kits.c` covers the art, throws, catches, sleeping positions, guests and saved layouts.
- `family.h` handles adoption, rewards, control changes, desktop friends, indoor guests, greetings, toy sharing and spacing. `roster.h`, `pet_index.h`, `index_art.h`, `portraits.h`, `guide.h` and `search.h` implement selection, search and previews. `meals.h` tracks servings at the shared bowl.
- `screens.h` handles crossings. `roaming.h`, `win_desktop.h` and `preferences.h` manage display selection, desktop surfaces and app exclusions. `profile_format.h` defines the two save slots.
- `motion.h` handles the activity state, steering, collisions and window tracking independently of the artwork.
- `care.h` tracks the three levels and each pet’s weight. `weight_panel.h` draws the Weight page. `controls.h` connects panel actions, activity labels and meter animation to the pet.
- `home.h` maps between room and desktop coordinates, chooses a clear landing spot and animates travel in either direction. `room_art.h` draws the room, furniture, controls and jump poses. `win_home.h` hosts the interactive Home window. `docking.h` calculates the shared layout and snap targets. `win_dock.h` handles native window moves, attachment, and paired minimize and restore.
- `home_rooms.h`, `pet_rooms.h`, `room_cards.h` and `room_menu.h` handle room creation, navigation, pins, guests, layout recipes, thumbnails and transitions.
- `decor.h` defines the furniture and position limits. `placement.h` adds, moves and removes individual pieces. `room_editor.h` manages the draft, snapping and history. `picker.h`, `item_picker.h`, `detail_picker.h` and `yard_picker.h` draw the editor pages.
- `views.h`, `extra_scenery.h`, `horizons.h`, `yards.h` and `ambience.h` draw views, outdoor settings, sky, weather and lighting. `finishes.h`, `furnishings.h`, `favorites.h`, `retreats.h`, `studio_art.h`, `arcade.h` and `haven.h` cover finishes and furniture.
- `home_play.h` chooses furniture visits, plans approaches, handles sofa naps and box hiding, animates climbing, and shares ball and fish coordinates with the artwork and input code.
- `save.h` validates care and toy layouts. `home_save.h` and `room_save.h` read versions 1–15 and store both game modes, pet names, rooms, pins and settings. `win_save.h` manages local files and recovery.
- `panel.h`, `letters.h` and `icons.h` draw the panel. `win_panel.h` hosts it in a separate Win32 window with named buttons and keyboard support.
- `toys.h` handles decisions, object physics, pointer play, eating, bed use and interruptions. `props.h` draws the objects and thought bubbles.
- `pixel.h` draws the 48×48 poses, expressions and effects. The desktop displays them at 3× scale.
- `desktop.c` connects the simulation to the transparent Windows overlay, menu and input.
- `updates.h` parses stable tags and checksums. `update_page.h` draws the Updates page. `win_update.h`, `win_release.h` and `win_install.h` handle the background job, notification, HTTPS requests and installation.
- `tests/updates.c` checks parsing and verifies that the version numbers, status and button labels remain visible after the Updates page is drawn. `tests/windows_updates.c` drives an older test build from `tests/windows_update_app.c` with simulated release responses and a test notification host. The successful upgrade runs the actual packaged Windows binary.
- `lineup.c`, `gallery.c`, `playground.c` and `friendship.c` render the cast, Home, desktop and friendship tours. They share the scenery and layout in `preview_cast.h` and `preview_cards.h`.
- `preview.c` runs the animated walkthrough. `preview_desktop.h` draws the fictional desktop. `test.c`, `tests/objects.c` and `tests/panel.c` exercise the portable code.
- `tests/appearances.c` tries every coat, stage and body shape together. Each visit must show the right pose, earn exactly one goal and return to the floor. It checks the loft after a save and reload.
- `tests/family.c` checks independent stats, interrupted tricks, sprites, fetch, toy theft, moving windows, cross-species furniture visits, group interactions and switching pets.
- `tests/needs.c` checks priorities, interruptions, partial meals, boredom, naps, 1,500 layouts and two simulated hours of independent play.
- `tests/save.c` checks the save format, damaged records, food, different desktop sizes and changing window ledges.
- `tests/home.c` checks 2,500 round trips, 8,000 docking layouts, room interactions, scales, lighting, migration, interrupted trips and corrupted saves.
- `tests/decor.c` checks all single-piece designs, 4,000 placements, moving a sleeping Mochi, undo and redo, older saves and invalid choices.
- `tests/furniture.c` checks the furniture combinations, crowded layouts, duplicate selection, precise landings, fish tracking, sofa choice, box concealment, paw contact with the swinging ball, edits during visits, care priorities and travel.
- `tests/catalog.c` checks lookup, guide cards, portraits and every adoption. `tests/anatomy.c` checks silhouettes and distinct appearances. `tests/modes.c` covers Free Play, the older two-mode save, growth settings and coats.
- `tests/rooms.c`, `tests/loft.c`, `tests/guests.c` and `tests/yards.c` exercise the 90 starting designs, every ordered pair of furniture pieces, visitor capacity, moves, loft trips, lighting, landscapes and migration. `tests/windows_rooms.c` drives the native controls, including docking, restoring both windows from either taskbar button, minimizing the panel on its own, write failures and retries.
- `tests/together.c` exercises every pair and activity in both places. `tests/playmates.c`, `tests/limits.c`, `tests/windows_together.c` and `tests/windows_limits.c` check player selection, invitations, settings, real guest windows, shared toys and meals. `tests/migration.c` imports a synthetic 0.12.8 save with a full Home and a meal in each mode.
- `tests/day.c` checks a simulated day with all 66 pets. `tests/household.c` exercises another day with both modes, guests, 16 rooms in each mode, all furniture and repeated save and restore cycles.
- `tests/mobility.c` measures motion and energy use across all 66 pets, five weights and four scales. It checks that thin and heavy pets still reach food, beds and ledges.
- `tests/weight.c` covers food, low fullness, play, recovery, animated poses and migration. `tests/windows_weight.c` checks the controls against the packaged app.
- `tests/friendship.c` covers unlocks, timing, interrupted play, saved rewards and 76,800 frames. `tests/windows_friendship.c` checks the controls, rewards and migration against the Windows app.
- `growth_art.h` keeps feet, grips and furniture contact points aligned as each Deskie grows. `tests/growth.c` checks all 5,940 appearances, mixed-age catches, both directions, jumps, cushion fronts and pointer hits against the rendered sprites.
- `tests/progress.c` covers growth, purchases and migration. `tests/windows_progress.c` drives the picker, failed writes, shared goals, two regular windows and the live layer preference. Windows CI also runs `progress.exe --overlap` with a test window covering both pets and all three toys, in front and behind. `family.exe --borderless` repeats the layer checks on a full-screen borderless test window with all 66 pets and three toys. Each of six transitions must hold for 25 samples without taking focus. Run these two checks on an isolated Windows desktop. Wine’s X11 driver can reorder overlapping windows during redraws, and its Wayland driver can disconnect when rearranging the full group.
- `tests/windows_menus.c` checks all 4,420 native pet menus for missing actions, duplicate labels and commands from other rooms. `tests/windows_collection.c` plays through each design, each favorite and both window climbs with the packaged application on an isolated display.
- `tests/windows_family.c` drives adoption, keyboard selection, tricks, favorites, 65 guest windows, handoff, fetch, theft, Solo and saved invitations. `tests/window_fixture.h` contains shared window helpers.
- `tests/windows_home.c` follows the actual overlay in both directions, moves and minimizes Home, changes the decor, checks Cancel, tests a failed save and retry, and verifies saved layouts and all five furniture activities across restarts.
- `tests/windows_smoke.c` checks the compiled app on a virtual display. It exercises a movable Win32 ledge, a nap and jump on the ledge, popup commands, transparent layers, panel controls, keyboard navigation and reopening a running session.
- `tests/windows_restart.c` starts fresh processes to verify saving, restoring, removing toys, recovering from errors and acting independently after launch. `tests/save_fixture.h` isolates the Windows tests in temporary profile folders.

## Scope

Deskies uses the work area of each selected monitor. An app exclusion stores the executable name locally. The app reads process names when listing windows or matching exclusions. Cursor location, window geometry and window handles stay in memory and are excluded from saves. Deskies does not move the pointer, read window contents, inject into games or register for startup. The desktop overlays let clicks through empty space. The visible pets, ball, bowl and bed accept clicks.

The launch check runs when Deskies starts. It runs independently of FiveM. GitHub receives a normal HTTPS request, including your IP address and a Deskies user agent. No Deskies account, token, save data, cursor positions, window titles or pet information are sent. Checking needs GitHub access. Playing and saving work offline.

GitHub Actions checks the Windows build on Windows Server. The wider desktop suite uses Wine on Linux. Windows 10/11, FiveM, exclusive fullscreen games and protected desktops remain unverified.
