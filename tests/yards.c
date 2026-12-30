// Outdoor rooms share the indoor editor, save slots, hit tests and collision
// surfaces. Verify the transitions as well as every combination of finishes.
#include "../picker.h"
#include "../room_cards.h"
#include "family_fixture.h"

static RoomEditor editor;
static SessionRecord saved;
static uint32_t before[HOME_H][HOME_MAX_W];

static void checkOutside(void) {
  Decor *d = &home.decor;
  int width = roomWidth(&home) / 2, changed = 0;
  memcpy(scene, wallpaper, sizeof scene);
  yardMotion(d, .6f, .8f);
  memcpy(before, scene, sizeof before);
  memcpy(scene, wallpaper, sizeof scene);
  yardMotion(d, 2.71f, .8f);
  assert(paintPass == ROOM_INK && !offsetX && !offsetY);
  for (int y = 0; y < ROOM_H / 2; y++)
    for (int x = 0; x < width; x++) {
      assert(scene[y][x] >> 24 == 255);
      if (y >= HORIZON_H || !openAir[y][x])
        assert(scene[y][x] == wallpaper[y][x] &&
               before[y][x] == wallpaper[y][x]);
      else
        changed += scene[y][x] != before[y][x];
    }
  assert(changed > 8);
}
static void endsAndPaths(void) {
  // Compare frozen renders across one change of each finish, including the
  // actual automatic room card refresh when one of these fields changes.
  RoomCard card = {0};
  for (int wide = 0; wide <= 1; wide++) {
    setup(1, KIKO);
    if (wide)
      assert(resizeRoom(&home, &p, 1));
    Decor *d = &home.decor;
    for (int yard = 1; yard < YARD_COUNT; yard++)
      for (int edge = 0; edge < EDGES; edge++)
        for (int path = 0; path < PATHS; path++) {
          d->yard = yard;
          d->path = path;
          d->fence = edge;
          assert(validDecor(d));
          renderHome(&home, &p, &(HomeUI){0}, .8f);
          checkOutside();
          if (!path || !edge) {
            RoomCard last = card;
            makeCard(&card, d, &s->toys, p.species);
            assert(sameDecor(&card.look, d));
            assert(memcmp(card.image, last.image, sizeof card.image));
          }
          assert(encodeSession(&saved, &home, &p));
          Home h = {.desk.world = home.desk.world};
          Pet q = {0};
          furnishRoom(&h);
          assert(decodeSession(saved.bytes, SESSION_SIZE, &h, &q) == RECORD_OK);
          assert(sameDecor(d, &h.decor));
        }
  }
  puts("PASS 576 gardens, fences and paths at both widths, animated "
       "backgrounds, cards, saved layouts and reloads");
}
static void weather(void) {
  for (int wide = 0; wide <= 1; wide++) {
    setup(1, KIWI);
    if (wide)
      assert(resizeRoom(&home, &p, 1));
    Decor *d = &home.decor;
    for (int yard = 1; yard < YARD_COUNT; yard++)
      for (int light = 0; light < DETAIL_STYLES; light++)
        for (int sky = 0; sky < DETAIL_STYLES; sky++) {
          d->yard = yard;
          d->fence = light;
          d->path = sky;
          d->wall = (light * 5 + sky) % STYLE_COUNT;
          d->flooring = (light * 6 + sky) % STYLE_COUNT;
          d->detail[LIGHTING] = light;
          d->detail[WEATHER] = sky;
          d->detail[GARLAND] = (sky + light) % DETAIL_STYLES;
          d->detail[WALL_PRINT] = light;
          d->detail[DRAPES] = sky;
          d->detail[WINDOWSILL] = light;
          renderHome(&home, &p, &(HomeUI){0}, .8f);
          checkOutside();
          memcpy(scene, wallpaper, sizeof scene);
          paintPass = YARD_INK;
          weatherArt(sky, 1.125f);
          paintPass = ROOM_INK;
          assert((memcmp(scene, wallpaper, sizeof scene) != 0) == (sky != 0));
          // The path can run through any of the finishes, never the sky.
          for (int j = 0; j < HORIZON_H; j++) {
            if (j >= 225)
              for (int i = 0; i < SURFACE_W; i++)
                assert(!openAir[j][i]);
            if (!wide)
              for (int i = ROOM_W / 2; i < SURFACE_W; i++)
                assert(!openAir[j][i]);
          }
        }
  }
  puts("PASS all 576 garden, light and weather combinations, rain, leaves, "
       "snow, petals and fireflies clipped behind the bench and loft");
}
static void presets(void) {
  setup(1, PEBBLE);
  for (int i = 0; i < YARD_COUNT - 1; i++) {
    RoomMenu m = {0};
    assert(mapStart(&m, &home, &p, 0));
    assert(!onMap(&m, MC_OUTSIDE));
    assert(!mapApply(&m, &home, &p, MC_ADD) && m.page == MAP_ADD);
    assert(mapGroups(&m, &home) == 3 && mapEnabled(&m, &home, MC_OUTSIDE));
    assert(!mapApply(&m, &home, &p, MC_OUTSIDE) && m.theme == FIRST_YARD);
    assert(!mapApply(&m, &home, &p, MC_NEXT) && m.theme == STUDIO);
    assert(!mapApply(&m, &home, &p, MC_PREV) && m.theme == FIRST_YARD);
    assert(!mapApply(&m, &home, &p, MC_FIRST + i) &&
           m.theme == FIRST_YARD + (unsigned)i);
    assert(!mapApply(&m, &home, &p, MC_OUTSIDE) && m.theme == (unsigned)i);
    assert(!mapApply(&m, &home, &p, MC_OUTSIDE) &&
           m.theme == FIRST_YARD + (unsigned)i);
    renderRoomMenu(&home, &m, &(HomeUI){0});
    assert(textSpan(roomThemes[m.theme].name, 1, 0) <= 66);
    assert(mapApply(&m, &home, &p, MC_OK) && !m.page);
    assert(home.decor.yard == 1 + i && home.decor.count == 2);
    assert(sameDecor(&home.decor, &cards[1][m.theme].look));
    assert(!strcmp(home.rooms.slots[home.rooms.current].name,
                   roomThemes[m.theme].name));
    assert(validDecor(&home.decor));
    renderHome(&home, &p, &(HomeUI){0}, .4f);
    bounds(&s->world, &p);
  }
  assert(encodeSession(&saved, &home, &p));
  Home next = {.desk.world = home.desk.world};
  Pet pet = {0};
  furnishRoom(&next);
  assert(decodeSession(saved.bytes, SESSION_SIZE, &next, &pet) == RECORD_OK);
  for (int i = 0; i < YARD_COUNT; i++)
    assert(sameDecor(roomDecor(&next, i), roomDecor(&home, i)));
  puts("PASS all eight outdoor room presets, three pages, direct yard toggle, "
       "matching live previews and saved designs");
}
static void editing(void) {
  setup(1, ASTRA);
  assert(beginDecorating(&editor, &home));
  editor.species = ASTRA;
  editor.page = YARD_PAGE;
  editor.coat = 2;
  chooseFinish(&editor, swatchFor(WALL, 18));
  chooseFinish(&editor, swatchFor(FLOORING, 19));
  chooseFinish(&editor, detailButton(WALL_PRINT, PET_PRINT));
  nextView(&editor, -1);
  Decor *d = &editor.draft.decor, old = *d;
  renderHome(&home, &p, &(HomeUI){.editor = &editor}, .72f);
  memcpy(before, wallpaper, sizeof before);
  renderPicker(&editor);
  assert(!memcmp(before, wallpaper, sizeof before));
  for (int i = 0; i < YARD_COUNT; i++) {
    assert(textSpan(yardName[i], 1, 0) <= editButton(EC_YARD + i).w - 4);
    for (int k = 0; k < i; k++)
      assert(memcmp(yards[k], yards[i], sizeof yards[0]));
  }
  for (int i = 0; i < EDGES; i++)
    for (int k = 0; k < i; k++)
      assert(memcmp(fences[k], fences[i], sizeof fences[0]));
  for (int i = 0; i < PATHS; i++)
    for (int k = 0; k < i; k++)
      assert(memcmp(paths[k], paths[i], sizeof paths[0]));
  for (EditControl c = EC_YARD + 1; c < EC_YARD_END; c++) {
    ButtonRect b = bookButton(&editor, c);
    assert(editAt(&editor, b.x + b.w / 2, b.y + b.h / 2) == c);
    Decor prev = *d;
    chooseFinish(&editor, c);
    if (c < EC_FENCE)
      assert(d->yard == c - EC_YARD);
    else if (c < EC_PATH)
      assert(d->fence == c - EC_FENCE);
    else
      assert(d->path == c - EC_PATH);
    assert(d->wall == 18 && d->flooring == 19 && d->view == WINDOW_VIEWS - 1 &&
           d->portrait == ASTRA && d->portraitCoat == 2);
    if (!sameDecor(&prev, d)) {
      Decor chosen = *d;
      undoDecor(&editor, -1);
      assert(sameDecor(&prev, d));
      undoDecor(&editor, 1);
      assert(sameDecor(&chosen, d));
    }
  }
  assert(d->yard == ROOFTOP);
  for (int i = 1; i < YARD_COUNT; i++) {
    nextView(&editor, 1);
    assert(d->yard == i);
    nextView(&editor, -1);
    assert(d->yard == (i > 1 ? i - 1 : ROOFTOP));
    nextView(&editor, 1);
  }
  chooseFinish(&editor, EC_YARD + INSIDE);
  old.path = PATHS - 1;
  old.fence = EDGES - 1;
  assert(sameDecor(&old, d));
  renderHome(&home, &p, &(HomeUI){.editor = &editor}, .72f);
  assert(!memcmp(before, wallpaper, sizeof before));
  chooseFinish(&editor, EC_FENCE + 2);
  assert(d->yard == PASTURE && d->fence == 2);
  chooseFinish(&editor, EC_YARD + INSIDE);
  chooseFinish(&editor, EC_PATH + 1);
  assert(d->yard == PASTURE && d->path == 1);
  assert(!home.decor.yard && applyDecor(&editor, &home, &p) &&
         sameDecor(d, &home.decor));
  assert(copyRoom(&home, &p, 0, "Sunflowers") && sameDecor(d, &home.decor));
  home.decor.yard = BROOK;
  assert(goToRoom(&home, &p, 0) && home.decor.yard == PASTURE);
  assert(encodeSession(&saved, &home, &p));
  for (int room = 0; room < 2; room++)
    for (int j = 0; j < 3; j++) {
      int loc = layoutAt(room, home.rooms.current) + 28 + 9 + j;
      SessionRecord bad = saved;
      bad.bytes[loc] = (int[]){YARD_COUNT, EDGES, PATHS}[j];
      put32(bad.bytes + SESSION_CHECK, checksumBytes(bad.bytes, SESSION_CHECK));
      Home intact = home;
      Pet pet = p;
      assert(decodeSession(bad.bytes, SESSION_SIZE, &home, &p) ==
             RECORD_INVALID);
      assert(!memcmp(&home, &intact, sizeof home) &&
             !memcmp(&p, &pet, sizeof p));
      // In a legacy profile these bytes must remain zero, even for a valid
      // v11 selection.
      uint8_t legacy[36] = {0};
      put32(legacy, 160);
      legacy[9 + j] = 1;
      Decor back;
      assert(!readDecor(legacy, 10, NULL, &back));
    }
  puts("PASS yard thumbnails, controls, undo and redo, reversible indoor "
       "finishes, copies, active and inactive corruption and old reserved "
       "bytes");
}
static void visits(void) {
  int count = 0;
  for (int id = 0; id < PET_COUNT; id++)
    for (int yard = 1; yard < YARD_COUNT; yard++) {
      setup(1, (Species)id);
      if ((id + yard) % 2)
        assert(resizeRoom(&home, &p, 1));
      p.coat = (id + yard) % COAT_COUNT;
      home.decor.yard = yard;
      home.decor.path = id % PATHS;
      home.decor.fence = (id + 1) % EDGES;
      home.decor.pieces[0] = (Piece){favoriteOf(p.species), 194};
      assert(beginVisit(&home, &p, 0, 0, 0));
      int painted = 0, goal = 0;
      for (int frame = 0; visiting(&p) && frame < 2550; frame++) {
        if (advanceSpace(&home, &p, .0125f) == GOAL_VISIT)
          goal++;
        bounds(&s->world, &p);
        if (p.support == FURNITURE_ID && p.elapsed > .35f && !painted) {
          renderHome(&home, &p, &(HomeUI){0}, .72f);
          painted = 1;
        }
      }
      assert(goal == 1 && painted && !visiting(&p) && p.support == FLOOR_ID);
      control(UI_PET);
      count++;
    }
  printf("PASS %d favorite furniture interactions across all 66 pets and eight "
         "yards\n",
         count);
}
int main(void) {
  editing();
  presets();
  endsAndPaths();
  weather();
  visits();
  return 0;
}
