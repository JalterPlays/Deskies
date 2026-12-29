#pragma once
// Indoor furniture has its own short routes. Reserving the perch only for a
// visit keeps the bed, food, ball and ordinary jumps on the floor and sill.
enum {
  TOWER_TOP_Y = 184,
  TOWER_BASE_Y = 456,
  TOWER_GRIP_Y = 284,
  TANK_SEAT_Y = 364
};
#define TOWER_TIME 1.5f
#define PULL_UP_TIME .60f
#define PERCH_TIME 3.25f
#define FISH_TIME 6.4f

typedef struct {
  int x, y, dir;
} Fish;
static inline Fish swimmingFish(float time, int n) {
  float t = time * .95f + 3.141593f * n;
  return (Fish){roundf(13 * sinf(t)),
                137 + 15 * n + roundf(5 * sinf(1.8f * t + .8f * n)),
                cosf(t) < 0 ? -1 : 1};
}
static inline int playful(int kind) {
  return kind == AQUARIUM || kind == CAT_TOWER;
}
// Keyboard and menu commands rotate through matching copies. A click
// always addresses the exact piece under the pointer.
static inline int nextOfKind(const Home *h, int kind) {
  for (int i = 0; i < h->decor.count; i++) {
    int index = (h->nextPiece + i) % h->decor.count;
    if (h->decor.pieces[index].kind == kind)
      return index;
  }
  return -1;
}
static inline int invitingAt(const Home *h, int x, int y) {
  if (!h->indoors || h->trip.active)
    return -1;
  int i = pieceAt(&h->decor, x, y);
  return i >= 0 && playful(h->decor.pieces[i].kind) ? i : -1;
}
static inline float watchPosition(const Home *h, float center, float start) {
  // Sit beside the glass, facing it. Prefer the clear side of the aquarium,
  // with room for a curled tail and for toys on the windowsill.
  float best = INFINITY, seat = 0;
  for (int sign = -1; sign <= 1; sign += 2) {
    for (int gap = 93; gap <= 115; gap++) {
      float x = center + sign * gap;
      if (x < 72 || x > ROOM_W - 72)
        continue;
      float cost = fabsf(start - x) * .01f + abs(gap - 99);
      for (int k = BED; k <= BALL; k++) {
        const Item *a = &h->room.toys.items[k];
        if (a->visible && a->support == SILL_ID)
          cost += fmaxf(0, halfWidth((Layer)k) * 3 + 50 - fabsf(x - a->x)) * 5;
      }
      for (int i = 0; i < h->decor.count; i++) {
        int other = h->decor.pieces[i].x * 2;
        if (other != center)
          cost += fmaxf(0, 95 - fabsf(x - other)) * .25f;
      }
      if (cost < best) {
        best = cost;
        seat = x;
      }
    }
  }
  return seat;
}
static inline void visitStage(Pet *p, Activity action) {
  p->visit.progress = 0;
  p->visit.fromX = p->x;
  p->visit.fromY = p->y;
  p->vx = p->vy = 0;
  change(p, action);
}
static inline void planVisit(const Home *h, Pet *p) {
  Visit *v = &p->visit;
  if (v->kind == CAT_TOWER) {
    v->side = v->center >= ROOM_W / 2 ? 1 : -1;
    v->seatX = clamp(v->center + 11, 72, ROOM_W - 72);
    v->walkX = clamp(v->center - v->side * 100, 72, ROOM_W - 72);
  } else {
    v->seatX = watchPosition(h, v->center, p->x);
    v->side = v->seatX < v->center ? 1 : -1;
    v->walkX = clamp(v->seatX - v->side * 44, 72, ROOM_W - 72);
  }
}
static inline int inviteToPiece(Home *h, Pet *p, int index, int automatic) {
  Toys *t = &h->room.toys;
  if (!h->indoors || h->trip.active || p->held || t->dragging ||
      (unsigned)index >= h->decor.count)
    return 0;
  Piece target = h->decor.pieces[index];
  if (!playful(target.kind))
    return 0;
  if (visiting(p) && p->visit.index == index && p->activity != VISIT_RETURN)
    return 1;
  stopPlay(t, p);
  samplePointer(p, 0, 0, 0);
  p->love = 0;
  p->nextNap = 0;
  h->nextPiece = (index + 1) % h->decor.count;
  Visit *v = &p->visit;
  *v = (Visit){.index = index,
               .kind = target.kind,
               .center = target.x * 2,
               .automatic = automatic};
  planVisit(h, p);
  if (p->support == FLOOR_ID)
    visitStage(p, VISIT_APPROACH);
  else {
    p->support = 0;
    visitStage(p, VISIT_LAND);
  }
  return 1;
}
static inline int visitNeeded(const Toys *t, const Pet *p) {
  if (p->care.energy <= TIRED_AT || (p->nextNap && p->time >= p->nextNap))
    return 1;
  const Item *a = &t->items[BOWL];
  return p->care.hunger >= HUNGRY_AT && a->visible && a->support &&
         (t->food || p->time >= t->askAfter);
}
static inline void considerFurniture(Home *h, Pet *p) {
  Toys *t = &h->room.toys;
  if (!p->nextVisit)
    p->nextVisit = p->time + 12;
  if (!h->decor.count || h->trip.active || p->time < p->nextVisit || p->held ||
      p->paused || p->activity != ROAM || !p->support || p->love > 0 ||
      p->settle > 0 || t->focus || t->dragging || p->time < t->chooseAfter ||
      visitNeeded(t, p) || (p->pointer.recent > 0 && nearby(&h->room.world, p)))
    return;
  for (int n = 0; n < h->decor.count; n++) {
    int index = (n + h->nextPiece) % h->decor.count;
    if (playful(h->decor.pieces[index].kind)) {
      inviteToPiece(h, p, index, 1);
      return;
    }
  }
  p->nextVisit = p->time + 10;
}
static inline void arrive(Pet *p, float x, float y, uintptr_t surface,
                          Activity next) {
  p->x = x;
  p->y = y;
  p->support = surface;
  visitStage(p, next);
}
static inline int visitArc(Pet *p, float x, float y, float rise,
                           float duration) {
  const Visit *v = &p->visit;
  float u = clamp(p->elapsed / duration, 0, 1);
  p->visit.progress = u;
  JumpFrame f = arc(v->fromX, v->fromY, x, y,
                    fmaxf(126, fminf(y, v->fromY) - rise), u, 3);
  p->x = f.x;
  p->y = f.y;
  p->dir = f.dir;
  p->support = 0;
  return u >= 1;
}
static inline void watchFish(Pet *p) {
  Visit *v = &p->visit;
  // Pick the fish that will be closer at the moment the paw reaches
  // the pane. Look from its companion to that fish and back again.
  float contact = p->time - p->elapsed + 3.62f;
  int nearFish = swimmingFish(contact, 0).x * v->side > 0;
  int fish = p->elapsed >= 2.1f && p->elapsed < 4.9f ? nearFish : !nearFish;
  Fish f = swimmingFish(p->time, fish);
  v->gazeX = v->side * f.x / 13.f;
  v->gazeY = (f.y - 144.f) / 13;
  float t = clamp((p->elapsed - 3.05f) / 1.14f, 0, 1);
  v->paw = sinf(t * 3.141593f);
}
// Rebind an active visit after committing an edit. A moved perch carries
// its occupant. A pet still on the way gets a fresh approach to the piece.
static inline void followFurniture(Home *h, Pet *p, int index) {
  Visit *v = &p->visit;
  if (index < 0 || index >= h->decor.count ||
      h->decor.pieces[index].kind != v->kind) {
    endVisit(p);
    return;
  }
  v->index = index;
  h->nextPiece = (index + 1) % h->decor.count;
  if (v->center == h->decor.pieces[index].x * 2)
    return;
  v->center = h->decor.pieces[index].x * 2;
  planVisit(h, p);
  if (p->activity == TOWER_PERCH || p->activity == WATCH_FISH) {
    p->x = v->seatX;
    p->dir = p->activity == TOWER_PERCH ? -v->side : v->side;
    if (p->activity == WATCH_FISH)
      watchFish(p);
  } else if (p->activity == TOWER_SCRAMBLE || p->activity == TOWER_PULL) {
    v->fromX = v->center + 22 - v->side * 39;
    p->x = v->fromX;
    if (p->activity == TOWER_PULL) {
      float f = v->progress;
      p->x += (v->seatX - v->fromX) * f * f * (3 - 2 * f);
    }
    p->dir = v->side;
  } else if (p->activity == VISIT_RETURN)
    endVisit(p);
  else if (!p->support)
    visitStage(p, VISIT_LAND);
}
// Both the Jump command and a finished visit use the same route down.
static inline int jumpFromFurniture(Pet *p) {
  if (p->activity != TOWER_PERCH && p->activity != WATCH_FISH)
    return 0;
  p->support = 0;
  visitStage(p, VISIT_RETURN);
  return 1;
}
static inline void visitStep(Home *h, Pet *p, float dt) {
  if (p->held)
    return;
  Visit *v = &p->visit;
  Toys *t = &h->room.toys;
  if ((unsigned)v->index >= h->decor.count ||
      h->decor.pieces[v->index].kind != v->kind ||
      h->decor.pieces[v->index].x * 2 != v->center ||
      (v->automatic && (p->paused || visitNeeded(t, p)))) {
    endVisit(p);
    return;
  }
  p->elapsed += dt;
  p->time += dt;
  p->love -= dt;
  passTime(&p->care, dt, 0,
           p->activity != TOWER_PERCH && p->activity != WATCH_FISH);
  float u = p->elapsed;
  int side = v->side;
  switch (p->activity) {
  case VISIT_LAND: {
    float x = clamp(v->walkX, v->fromX - 126, v->fromX + 126);
    if (visitArc(p, x, ROOM_H, 14, .58f))
      arrive(p, x, ROOM_H, FLOOR_ID, VISIT_APPROACH);
    break;
  }
  case VISIT_APPROACH:
    followTarget(&h->room.world, p, v->walkX, 91, dt);
    if (fabsf(p->x - v->walkX) < 1.5f) {
      p->x = v->walkX;
      p->dir = side;
      p->support = 0;
      visitStage(p, v->kind == CAT_TOWER ? TOWER_SPRING : TANK_JUMP);
    }
    break;
  case TOWER_SPRING: {
    // Align Mochi's front paws, 13 sprite pixels from his centre, with
    // the tall sisal post, 11 artwork pixels right of the tower centre.
    float grip = v->center + 22 - side * 39;
    if (visitArc(p, grip, TOWER_BASE_Y, 6, .40f)) {
      p->dir = side;
      visitStage(p, TOWER_SCRAMBLE);
    }
    break;
  }
  case TOWER_SCRAMBLE: {
    float f = clamp(u / TOWER_TIME, 0, 1);
    float cycle = 6 * 3.141593f * f;
    p->x = v->fromX + side * 2 * sinf(cycle);
    p->y = TOWER_BASE_Y -
           (TOWER_BASE_Y - TOWER_GRIP_Y) * (f - .016f * sinf(2 * cycle));
    if (f >= 1)
      visitStage(p, TOWER_PULL);
    break;
  }
  case TOWER_PULL: {
    float f = clamp(u / PULL_UP_TIME, 0, 1);
    v->progress = f;
    p->x = v->fromX + (v->seatX - v->fromX) * f * f * (3 - 2 * f);
    p->y = TOWER_TOP_Y + (TOWER_GRIP_Y - TOWER_TOP_Y) * (1 - f) * (1 - f) -
           48 * f * (1 - f);
    if (f >= 1) {
      arrive(p, v->seatX, TOWER_TOP_Y, FURNITURE_ID, TOWER_PERCH);
      p->dir = -side;
      adjustCare(&p->care, .5, 3, -1);
    }
    break;
  }
  case TANK_JUMP:
    if (visitArc(p, v->seatX, TANK_SEAT_Y, 38, .61f)) {
      arrive(p, v->seatX, TANK_SEAT_Y, FURNITURE_ID, WATCH_FISH);
      p->dir = side;
      watchFish(p);
    }
    break;
  case TOWER_PERCH:
  case WATCH_FISH: {
    int tower = p->activity == TOWER_PERCH;
    if (!tower)
      watchFish(p);
    if (u >= (tower ? PERCH_TIME : FISH_TIME)) {
      if (!tower)
        adjustCare(&p->care, 0, 3, 0);
      t->quiet = 0;
      jumpFromFurniture(p);
    }
    break;
  }
  case VISIT_RETURN: {
    float x = clamp(v->walkX - side * 45, 72, ROOM_W - 72);
    if (visitArc(p, x, ROOM_H, 34, v->kind == CAT_TOWER ? .83f : .69f)) {
      p->x = x;
      p->y = ROOM_H;
      p->support = FLOOR_ID;
      p->base = h->room.world.area;
      endVisit(p);
      p->love = 1.05f;
      p->settle = 1.6f;
      p->nextVisit = p->time + 32 + rand() % 16;
      t->chooseAfter = p->time + 1;
    }
    break;
  }
  default:
    endVisit(p);
    break;
  }
}
