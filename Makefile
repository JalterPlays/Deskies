SHELL := /bin/bash
.SHELLFLAGS := -e -o pipefail -c
.DELETE_ON_ERROR:
ZIG ?= zig
WINCC = $(ZIG) cc -target x86_64-windows-gnu
WARN = -Wall -Wextra -Werror -Wno-unused-parameter
HEADERS = pet_kit.h kit_art.h kit_beds.h toy_shapes.h lure_shapes.h growth_art.h pet_names.h performance.h pair_art.h pairing.h search.h attraction_pose.h toychest.h pantry.h extra_tricks.h stride.h silhouettes.h features.h play_pose.h wild_games.h treats.h wild_tricks.h wild_climb.h wild_motion.h wild_face.h wild_body.h markings.h climbing.h screens.h edges.h perches.h preferences.h profile_format.h decor.h motion.h pixel.h toys.h props.h care.h species.h progress.h friendship.h bond_art.h tricks.h coats.h poses.h
HOME_HEADERS = docking.h together.h pair_moves.h pet_rooms.h item_picker.h yards.h horizons.h yard_picker.h extra_scenery.h arcade.h haven.h loom.h ambience.h detail_picker.h room_cards.h room_menu.h studio_art.h retreats.h views.h room_save.h home_rooms.h meals.h favorites.h family.h home.h home_play.h placement.h home_save.h room_art.h save.h decor.h room_editor.h finishes.h furnishings.h picker.h
UPDATE_HEADERS = updates.h version.h
PANEL_HEADERS = river_card.h pair_panel.h pair_controls.h guide.h decor_names.h portraits.h pet_index.h index_art.h settings_page.h roster.h progress_page.h bond_panel.h weight_panel.h decor.h controls.h letters.h icons.h panel.h update_page.h $(UPDATE_HEADERS)
WIN_HEADERS = win_dock.h win_performance.h roaming.h win_desktop.h win_settings.h resources.h win_panel.h win_home.h win_save.h win_release.h win_install.h win_update.h
WIN_LIBS = -luser32 -lgdi32 -lcomdlg32 -ldwmapi -lwinhttp -lbcrypt -lversion -lshell32
SANITIZE = -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer

.PHONY: kits growth playdate test-appearances smoke-collection climbing smoke-displays smoke-settings all test sanitize preview windows smoke lineup soak release smoke-updates smoke-progress smoke-friendship smoke-weight friendship
all: test windows preview

build:
	mkdir -p build

windows: build/Deskies.exe
build/deskies.res: deskies.rc resources.h assets/Deskies.ico version.h | build
	$(ZIG) rc /fo $@ $<

build/Deskies.exe: desktop.c build/deskies.res $(WIN_HEADERS) $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS) | build
	$(WINCC) $(WARN) -O2 -s -Wl,--subsystem,windows $< build/deskies.res $(WIN_LIBS) -o $@

release: build/Deskies.exe.sha256
	cd build && sha256sum --check Deskies.exe.sha256

build/Deskies.exe.sha256: build/Deskies.exe
	cd build && sha256sum Deskies.exe > Deskies.exe.sha256

test: build/kitbook build/kitshow build/test-kits build/test-growth build/test-names build/test-migration build/test-together build/test-playmates build/test-performance build/test-limits build/test-yards build/test-loft build/test-anatomy build/test-guests build/test-catalog build/climb build/test-modes build/test-roaming build/test-meals build/test build/test-progress build/test-friendship build/test-weight build/test-mobility build/objects build/test-updates build/test-panel build/test-save build/test-needs build/test-home build/test-decor build/test-furniture build/test-rooms build/test-family build/preview build/gallery build/lineup build/growing build/playground build/friendship build/playdate
	build/test-kits
	build/kitbook >/dev/null
	build/kitshow --trace
	build/test-growth
	build/test-names
	build/test-migration
	build/test-together
	build/test-playmates
	build/test-performance
	build/test-limits
	build/test-catalog
	build/test-modes
	build/test-anatomy
	build/test-roaming
	build/test-meals
	build/test
	build/test-progress
	build/test-friendship
	build/test-weight
	build/test-mobility
	build/objects
	build/test-panel
	build/test-updates
	build/test-save
	build/test-needs
	build/test-home
	build/test-decor
	build/test-furniture
	build/test-rooms
	build/test-guests
	build/test-loft
	build/test-yards
	build/test-family
	build/gallery --trace
	build/playground --trace
	build/friendship --trace
	build/playdate --trace
	build/lineup 96 >/dev/null
	build/growing --still >/dev/null
	build/climb >/dev/null
	build/preview --trace 2> build/trajectory.txt

build/test: test.c $(HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/objects: tests/objects.c $(HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-catalog: tests/catalog.c $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-anatomy: tests/anatomy.c $(HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-names: tests/names.c roaming.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-migration: tests/migration.c tests/fixtures/deskies-v11.bin tests/fixtures/deskies-v12.bin tests/fixtures/deskies-v13.bin tests/fixtures/deskies-v14.bin $(HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-modes: tests/modes.c tests/v10_fixture.h roaming.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-roaming: tests/roaming.c roaming.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-meals: tests/meals.c roaming.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-progress: tests/progress.c $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-friendship: tests/friendship.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-weight: tests/weight.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-mobility: tests/mobility.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-updates: tests/updates.c $(HEADERS) $(PANEL_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-panel: tests/panel.c $(HEADERS) $(PANEL_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-save: tests/save.c save.h $(HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-needs: tests/needs.c $(UPDATE_HEADERS) controls.h pet_index.h decor.h save.h $(HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-home: tests/home.c $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-decor: tests/decor.c $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-furniture: tests/furniture.c $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-yards: tests/yards.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-loft: tests/loft.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-limits: tests/limits.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-performance: tests/performance.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-playmates: tests/playmates.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-together: tests/together.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-kits: tests/kits.c tests/family_fixture.h roaming.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-growth: tests/growth.c $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-guests: tests/guests.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-rooms: tests/rooms.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

# Full Free Play cross-product. Run explicitly so routine builds stay fast.
test-appearances: build/test-appearances
	build/test-appearances

build/test-appearances: tests/appearances.c tests/family_fixture.h roaming.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-family: tests/family.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

soak: build/test-day build/test-household
	build/test-day
	build/test-household

build/test-household: tests/household.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/test-day: tests/day.c tests/family_fixture.h $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

sanitize: | build
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/kits.c -lm -o build/sanitize-kits
	build/sanitize-kits
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/growth.c -lm -o build/sanitize-growth
	build/sanitize-growth
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/names.c -lm -o build/sanitize-names
	build/sanitize-names
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/migration.c -lm -o build/sanitize-migration
	build/sanitize-migration
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/together.c -lm -o build/sanitize-together
	build/sanitize-together
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/playmates.c -lm -o build/sanitize-playmates
	build/sanitize-playmates
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/performance.c -lm -o build/sanitize-performance
	build/sanitize-performance
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/limits.c -lm -o build/sanitize-limits
	build/sanitize-limits
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/catalog.c -lm -o build/sanitize-catalog
	build/sanitize-catalog
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/modes.c -lm -o build/sanitize-modes
	build/sanitize-modes
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/anatomy.c -lm -o build/sanitize-anatomy
	build/sanitize-anatomy
	$(CC) $(WARN) -O1 -g $(SANITIZE) climb.c -lm -o build/sanitize-climb
	build/sanitize-climb > /dev/null
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/roaming.c -lm -o build/sanitize-roaming
	build/sanitize-roaming
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/meals.c -lm -o build/sanitize-meals
	build/sanitize-meals
	$(CC) $(WARN) -O1 -g $(SANITIZE) test.c -lm -o build/sanitize
	build/sanitize
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/objects.c -lm -o build/sanitize-objects
	build/sanitize-objects
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/panel.c -lm -o build/sanitize-panel
	build/sanitize-panel
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/updates.c -lm -o build/sanitize-updates
	build/sanitize-updates
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/progress.c -lm -o build/sanitize-progress
	build/sanitize-progress
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/friendship.c -lm -o build/sanitize-friendship
	build/sanitize-friendship
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/weight.c -lm -o build/sanitize-weight
	build/sanitize-weight
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/mobility.c -lm -o build/sanitize-mobility
	build/sanitize-mobility
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/save.c -lm -o build/sanitize-save
	build/sanitize-save
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/needs.c -lm -o build/sanitize-needs
	build/sanitize-needs
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/home.c -lm -o build/sanitize-home
	build/sanitize-home
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/decor.c -lm -o build/sanitize-decor
	build/sanitize-decor
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/furniture.c -lm -o build/sanitize-furniture
	build/sanitize-furniture
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/family.c -lm -o build/sanitize-family
	build/sanitize-family
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/rooms.c -lm -o build/sanitize-rooms
	build/sanitize-rooms
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/guests.c -lm -o build/sanitize-guests
	build/sanitize-guests
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/loft.c -lm -o build/sanitize-loft
	build/sanitize-loft
	$(CC) $(WARN) -O1 -g $(SANITIZE) tests/yards.c -lm -o build/sanitize-yards
	build/sanitize-yards
	$(CC) $(WARN) -O1 -g $(SANITIZE) preview.c -lm -o build/sanitize-preview
	build/sanitize-preview > /dev/null
	$(CC) $(WARN) -O1 -g $(SANITIZE) lineup.c -lm -o build/sanitize-lineup
	build/sanitize-lineup > /dev/null
	$(CC) $(WARN) -O1 -g $(SANITIZE) gallery.c -lm -o build/sanitize-gallery
	build/sanitize-gallery --tour > /dev/null
	$(CC) $(WARN) -O1 -g $(SANITIZE) playground.c -lm -o build/sanitize-playground
	build/sanitize-playground > /dev/null
	$(CC) $(WARN) -O1 -g $(SANITIZE) friendship.c -lm -o build/sanitize-tour
	build/sanitize-tour > /dev/null
	$(CC) $(WARN) -O1 -g $(SANITIZE) playdate.c -lm -o build/sanitize-playdate
	build/sanitize-playdate --short > /dev/null

build/preview: preview.c preview_desktop.h $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

CAST_DEPS = preview_cast.h preview_desktop.h $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS)
build/kitbook: kitbook.c $(CAST_DEPS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/kitshow: kitshow.c $(CAST_DEPS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/growing: growing.c $(CAST_DEPS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/lineup: lineup.c $(CAST_DEPS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/playground: playground.c preview_cards.h $(CAST_DEPS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/playdate: playdate.c $(CAST_DEPS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/friendship: friendship.c preview_cards.h $(CAST_DEPS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/gallery: gallery.c preview_cards.h $(CAST_DEPS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

READ_FRAMES = ffmpeg -nostdin -loglevel error -f rawvideo -pixel_format bgra -video_size 1280x800 -framerate 25 -i -
WRITE_VIDEO = -an -c:v libx264 -crf 12 -preset fast -pix_fmt yuv420p -movflags +faststart
SMALL = fps=15,scale=640:400:flags=area

kits: build/pet-kits.png build/pet-kits-sample.png build/Pet-kits.mp4

build/pet-kits.png: build/kitbook
	$< | ffmpeg -nostdin -loglevel error -i - -y $@

build/pet-kits-sample.png: build/kitbook
	$< --sample | ffmpeg -nostdin -loglevel error -i - -y $@

build/Pet-kits.mp4: build/kitshow
	$< --trace
	$< | $(READ_FRAMES) $(WRITE_VIDEO) -threads 2 -y $@

climbing: build/Climbing.gif

build/climb: climb.c $(HEADERS) $(PANEL_HEADERS) $(HOME_HEADERS) | build
	$(CC) $(WARN) -O2 $< -lm -o $@

build/Climbing.gif: build/climb
	$< | ffmpeg -nostdin -loglevel error -f rawvideo -pixel_format bgra -video_size 304x176 -framerate 25 -i - \
		-filter_complex '[0:v]split[a][b];[a]palettegen[p];[b]scale=912:528:flags=neighbor[c];[c][p]paletteuse=dither=none' -loop 0 -y $@

playdate: build/Playdate.mp4 build/Playdate.gif

build/Playdate.mp4: build/playdate
	$< | $(READ_FRAMES) $(WRITE_VIDEO) -y $@

build/Playdate.gif: build/playdate
	$< --short | $(READ_FRAMES) -vf '$(SMALL),palettegen' -frames:v 1 -y build/playdate-colors.png
	$< --short | $(READ_FRAMES) -i build/playdate-colors.png -filter_complex '[0:v]$(SMALL)[v];[v][1:v]paletteuse=dither=none' -loop 0 -y $@

friendship: build/Friendship.mp4 build/Friendship.gif

build/Friendship.mp4: build/friendship
	$< | $(READ_FRAMES) $(WRITE_VIDEO) -y $@

build/Friendship.gif: build/friendship
	$< | $(READ_FRAMES) -vf '$(SMALL),palettegen' -frames:v 1 -y build/friendship-colors.png
	$< | $(READ_FRAMES) -i build/friendship-colors.png -filter_complex '[0:v]$(SMALL)[v];[v][1:v]paletteuse=dither=none' -loop 0 -y $@

lineup: build/Lineup.mp4 build/Lineup.gif build/Home-tour.mp4 build/Favorites.gif build/Desktop-tour.mp4

growth: build/Growing-Up.mp4 build/Growing-Up.png

build/Growing-Up.mp4: build/growing
	$< | $(READ_FRAMES) $(WRITE_VIDEO) -y $@

build/Growing-Up.png: build/growing
	$< --still | $(READ_FRAMES) -frames:v 1 -y $@

build/Lineup.mp4: build/lineup
	$< | $(READ_FRAMES) $(WRITE_VIDEO) -y $@

build/Desktop-tour.mp4: build/playground
	$< | $(READ_FRAMES) $(WRITE_VIDEO) -y $@

build/Home-tour.mp4: build/gallery
	$< --tour | $(READ_FRAMES) $(WRITE_VIDEO) -y $@

# Keep the small loops at half resolution for the README.
build/Lineup.gif: build/lineup
	$< | $(READ_FRAMES) -vf '$(SMALL),palettegen' -frames:v 1 -y build/lineup-colors.png
	$< | $(READ_FRAMES) -i build/lineup-colors.png -filter_complex '[0:v]$(SMALL)[v];[v][1:v]paletteuse=dither=none' -loop 0 -y $@

build/Favorites.gif: build/gallery
	$< | $(READ_FRAMES) -vf '$(SMALL),palettegen' -frames:v 1 -y build/favorite-colors.png
	$< | $(READ_FRAMES) -i build/favorite-colors.png -filter_complex '[0:v]$(SMALL)[v];[v][1:v]paletteuse=dither=none' -loop 0 -y $@

preview: lineup friendship playdate build/Mochi.gif build/Mochi.mp4 build/Home.gif build/home-editor.png
build/scene.mkv: build/preview
	$< | ffmpeg -loglevel error -f rawvideo -pixel_format bgra -video_size 1280x800 -framerate 25 -i - -c:v ffv1 -y $@

# Generate a palette separately so FFmpeg needn't queue every full frame.
build/palette.png: build/scene.mkv
	ffmpeg -loglevel error -i $< -vf palettegen -frames:v 1 -y $@

build/Mochi.gif: build/scene.mkv build/palette.png
	ffmpeg -loglevel error -i $< -i build/palette.png -lavfi 'paletteuse=dither=none' -loop 0 -y $@

build/Mochi.mp4: build/scene.mkv
	ffmpeg -loglevel error -i $< -an -c:v libx264 -crf 13 -preset fast -pix_fmt yuv420p -movflags +faststart -y $@

# Recreate the README close-up from the first invitation through the last landing.
ROOM_CLIP = -ss 6 -t 28 -i build/scene.mkv
ROOM_CROP = crop=652:620:96:60
build/home-palette.png: build/scene.mkv
	ffmpeg -loglevel error $(ROOM_CLIP) -vf '$(ROOM_CROP),palettegen' -frames:v 1 -y $@

build/Home.gif: build/scene.mkv build/home-palette.png
	ffmpeg -loglevel error $(ROOM_CLIP) -i build/home-palette.png -filter_complex '[0:v]$(ROOM_CROP)[room];[room][1:v]paletteuse=dither=none' -loop 0 -y $@

build/home-editor.png: build/scene.mkv
	ffmpeg -loglevel error -ss 4.24 -i $< -vf 'crop=1072:620:96:60,format=rgb24' -frames:v 1 -y $@

build/test-icon.res: deskies.rc resources.h assets/Deskies.ico | build
	$(ZIG) rc /d DESKIES_ICON_ONLY /fo $@ $<

build/update-fixture.exe: tests/windows_update_app.c desktop.c build/test-icon.res $(WIN_HEADERS) $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS) | build
	$(WINCC) $(WARN) -O2 -s -Wl,--subsystem,windows $< build/test-icon.res $(WIN_LIBS) -o $@

build/updates.exe: tests/windows_updates.c resources.h tests/window_fixture.h tests/save_fixture.h $(UPDATE_HEADERS) win_install.h win_release.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -lbcrypt -lversion -lshell32 -o $@

smoke-updates: release build/updates.exe build/update-fixture.exe
	cd build && timeout 90 xvfb-run -a -s '-screen 0 1280x800x24' wine64 updates.exe

build/friendship.exe: tests/windows_friendship.c tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

smoke-friendship: windows build/friendship.exe
	cd build && timeout 100 xvfb-run -a -s '-screen 0 1280x800x24' wine64 friendship.exe

build/weight.exe: tests/windows_weight.c tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

smoke-weight: windows build/weight.exe
	cd build && timeout 100 xvfb-run -a -s '-screen 0 1280x800x24' wine64 weight.exe

build/display-fixture.exe: tests/windows_display_app.c desktop.c build/deskies.res $(WIN_HEADERS) $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS) | build
	$(WINCC) $(WARN) -O2 -s -Wl,--subsystem,windows $< build/deskies.res $(WIN_LIBS) -o $@

build/displays.exe: tests/windows_displays.c tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

smoke-displays: build/display-fixture.exe build/displays.exe
	cd build && timeout 120 xvfb-run -a -s '-screen 0 2560x800x24' wine64 displays.exe
	cd build && timeout 600 xvfb-run -a -s '-screen 0 1280x1600x24' wine64 displays.exe

build/settings.exe: tests/windows_settings.c tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

smoke-settings: windows build/settings.exe
	cd build && timeout 120 xvfb-run -a -s '-screen 0 1280x800x24' wine64 settings.exe

build/progress.exe: tests/windows_progress.c tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

smoke-progress: windows build/progress.exe
	cd build && timeout 100 xvfb-run -a -s '-screen 0 1280x800x24' wine64 progress.exe

build/smoke.exe: tests/windows_smoke.c tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

build/restart.exe: tests/windows_restart.c tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

build/home.exe: tests/windows_home.c tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

build/rooms.exe: tests/windows_rooms.c tests/room_fixture.h tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

build/limits.exe: tests/windows_limits.c tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

build/together.exe: tests/windows_together.c tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

build/family.exe: tests/windows_family.c tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS) | build
	$(WINCC) $(WARN) -O2 -s $< -luser32 -o $@

build/collection.exe: tests/windows_collection.c tests/room_fixture.h tests/window_fixture.h tests/save_fixture.h $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS) | build
	$(WINCC) $(WARN) -O1 -s $< -luser32 -o $@

build/load.exe: tests/windows_load.c tests/window_fixture.h tests/save_fixture.h $(HEADERS) $(HOME_HEADERS) | build
	$(WINCC) $(WARN) -O1 -s $< -luser32 -lgdi32 -lpsapi -o $@

build/menus.exe: tests/windows_menus.c desktop.c $(WIN_HEADERS) $(HOME_HEADERS) $(HEADERS) $(PANEL_HEADERS) | build
	$(WINCC) $(WARN) -O1 -s $< $(WIN_LIBS) -o $@

# Run only on disposable virtual displays. The full collection tour runs in
# real time, so keep it separate from the faster release checks.
smoke-collection: windows build/collection.exe
	cd build && timeout 180 xvfb-run -a -s '-screen 0 1280x800x24' wine64 collection.exe kits
	cd build && timeout 600 xvfb-run -a -s '-screen 0 1280x800x24' wine64 collection.exe designs
	cd build && timeout 2400 xvfb-run -a -s '-screen 0 1280x800x24' wine64 collection.exe favorites
	cd build && timeout 2400 xvfb-run -a -s '-screen 0 1280x800x24' wine64 collection.exe climbs

smoke: windows build/load.exe build/limits.exe build/together.exe build/smoke.exe build/restart.exe build/home.exe build/family.exe build/rooms.exe build/menus.exe
	cd build && timeout 90 xvfb-run -a -s '-screen 0 1280x800x24' wine64 menus.exe
	cd build && timeout 165 xvfb-run -a -s '-screen 0 1280x800x24' bash -ec 'wine64 smoke.exe && wine64 restart.exe && wine64 home.exe'
	cd build && timeout 100 xvfb-run -a -s '-screen 0 1280x800x24' wine64 family.exe
	cd build && timeout 100 xvfb-run -a -s '-screen 0 1280x800x24' wine64 together.exe
	cd build && timeout 100 xvfb-run -a -s '-screen 0 1280x800x24' wine64 limits.exe
	cd build && timeout 100 xvfb-run -a -s '-screen 0 1280x800x24' wine64 load.exe --verify
	cd build && timeout 180 xvfb-run -a -s '-screen 0 1280x800x24' wine64 rooms.exe
