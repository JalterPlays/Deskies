#pragma once
// Indoor furniture has its own short routes. Reserving the perch only for a
// visit keeps the bed, food, ball and ordinary jumps on the floor and sill.
enum {
  TOWER_TOP_Y = 184,
  TOWER_BASE_Y = 456,
  TOWER_GRIP_Y = 284,
  TANK_SEAT_Y = 364,
  SOFA_SEAT_Y = 432,
  BOX_RIM_Y = 402,
  TOY_LEDGE_Y = 304,
  STRING_TOP = 212,
  STRING_LENGTH = 56,
  STRING_OFFSET = -8,
  HANGING_BALL = FURNITURE_COUNT,
  LOFT_HINT,
  FLOOR_HINT,
  LOFT_REQUEST = -2
};
#define PULL_UP_TIME .60f
#define PERCH_TIME 3.25f
#define FISH_TIME 6.4f
#define DANGLE_TIME 5.4f
#define HIDE_TIME 5.9f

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
  return kind >= AQUARIUM && kind < FURNITURE_COUNT;
}
// Rendering, pointer selection and the paw all use the same pendulum.
typedef struct {
  int x, y;
} Bob;
static inline Bob hangingBall(int center, float angle) {
  return (Bob){center + STRING_OFFSET +
                   (int)roundf(STRING_LENGTH * sinf(angle)),
               STRING_TOP + (int)roundf(STRING_LENGTH * cosf(angle))};
}
static inline float ballAngle(const Pet *p, int index, float time) {
  if (p && p->activity == BAT_DANGLE && p->visit.index == index)
    return p->visit.angle;
  return .072f * sinf(time * 2.2f);
}
static inline int atHangingBall(const Home *h, const Pet *p, int index, int x,
                                int y) {
  if ((unsigned)index >= h->decor.count ||
      h->decor.pieces[index].kind != CAT_TOWER)
    return 0;
  Bob b =
      hangingBall(2 * h->decor.pieces[index].x, ballAngle(p, index, p->time));
  return (x - b.x) * (x - b.x) + (y - b.y) * (y - b.y) <= 22 * 22;
}
static inline const char *visitHint(int target) {
  switch (target) {
  case CAT_TOWER:
    return "Tower perch";
  case AQUARIUM:
    return "Watch fish";
  case SOFA:
    return "Nap on sofa";
  case CARDBOARD:
    return "Hide in box";
  case HANGING_BALL:
    return "Bat the ball";
  case LOFT_HINT:
    return "Visit loft  U";
  case FLOOR_HINT:
    return "Jump down  U";
  default:
    return favoriteAction(target);
  }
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
static inline int atLoft(const Home *h, int x, int y) {
  if (!h->indoors || h->trip.active || !h->decor.wide)
    return 0;
  // Furniture in front of the ladder keeps its click target.
  if (x >= LOFT_LEFT - 6 && x <= LOFT_RIGHT + 6 && y >= LOFT_Y - 24 &&
      y < LOFT_Y + 20)
    return 1;
  return x >= LOFT_LEFT - 6 && x < LOFT_LEFT + 48 && y >= LOFT_Y + 20 &&
         y < LADDER_END && pieceAt(&h->decor, x, y) < 0;
}
static inline int goingToLoft(const Pet *p) {
  return (onWall(p) || p->activity == APPROACH || ledgeMove(p->activity)) &&
         p->route.window.id == LOFT_ID;
}
static inline const char *loftStatus(Species id) {
  return canClimb(id) ? "Climbing to loft"
         : canFly(id) ? "Flying to loft"
                      : "Jumping to loft";
}
static inline const char *homeHint(Species id, int target) {
  if (target == CAT_TOWER)
    return canClimb(id) ? "Climb tower"
           : canFly(id) ? "Fly to tower"
                        : "Jump to tower";
  if (target == LOFT_HINT)
    return canClimb(id) ? "Climb to loft  U"
           : canFly(id) ? "Fly to loft  U"
                        : "Jump to loft  U";
  return visitHint(target);
}
static inline void finishDescent(Home *h, Pet *p) {
  int up = p->loftTrip > 0;
  p->loftTrip = 0;
  p->destination = 0;
  if (up && h->indoors && h->decor.wide) {
    Box shelf = h->room.world.windows[1];
    Route route = canClimb(p->species) ? (Route){.window = shelf, .side = 1}
                                       : ledgeTarget(p, shelf, LOFT_LEFT + 51);
    followRoute(p, route);
  } else {
    relax(p);
    p->settle = .65f;
  }
}
// Click the shelf or press U. Climbers take the ladder. Others can
// leave right from the sill. A directed descent avoids catching the lip.
static inline int useLoft(Home *h, Pet *p) {
  Toys *t = &h->room.toys;
  if (!h->indoors || !h->decor.wide || h->trip.active || p->held ||
      t->dragging || p->loftTrip || goingToLoft(p))
    return 0;
  int down = p->support == LOFT_ID;
  stopPlay(t, p);
  samplePointer(p, 0, 0, 0);
  p->love = p->hello = 0;
  p->loftTrip = down ? -1 : 1;
  if (p->support == FLOOR_ID || (!down && p->support && !canClimb(p->species)))
    finishDescent(h, p);
  else {
    leap(&h->room.world, p, down ? -62 : 0, down ? 136 : 75);
    p->destination = FLOOR_ID;
  }
  return 1;
}
static inline float watchPosition(const Home *h, float center, float start) {
  // Sit beside the glass, facing it. Prefer the clear side of the aquarium,
  // with room for a curled tail and for toys on the windowsill.
  float best = INFINITY, seat = 0;
  for (int sign = -1; sign <= 1; sign += 2) {
    for (int gap = 93; gap <= 115; gap++) {
      float x = center + sign * gap;
      if (x < 72 || x > roomWidth(h) - 72)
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
  p->visit.lift = liftScale(&p->care);
  p->visit.fromX = p->x;
  p->visit.fromY = p->y;
  p->vx = p->vy = 0;
  change(p, action);
}
static inline void planVisit(const Home *h, Pet *p) {
  Visit *v = &p->visit;
  if (v->dangle) {
    // Sit on the side facing into the room, with a free paw by the ball.
    v->side = v->center >= roomWidth(h) / 2 ? 1 : -1;
    v->seatX = v->center + STRING_OFFSET - v->side * 48;
    v->walkX = clamp(v->seatX - v->side * 54, 72, roomWidth(h) - 72);
  } else if (v->kind >= SOFA) {
    v->side = v->center >= roomWidth(h) / 2 ? 1 : -1;
    int offset = besidePiece(v->kind);
    v->seatX = clamp(v->center - offset * v->side, 72, roomWidth(h) - 72);
    v->walkX = clamp(v->seatX - v->side * 96, 72, roomWidth(h) - 72);
  } else if (v->kind == CAT_TOWER) {
    v->side = v->center >= roomWidth(h) / 2 ? 1 : -1;
    v->seatX = clamp(v->center + 11, 72, roomWidth(h) - 72);
    v->walkX = clamp(v->center - v->side * 100, 72, roomWidth(h) - 72);
  } else {
    v->seatX = watchPosition(h, v->center, p->x);
    v->side = v->seatX < v->center ? 1 : -1;
    v->walkX = clamp(v->seatX - v->side * 44, 72, roomWidth(h) - 72);
  }
}
// Reserve a piece for the entire approach and return. Furniture visits
// do not require the loan slot used for the physical bed, ball and bowl.
static inline int guestUsing(const Home *h, int index) {
  if (h->indoors && !h->trip.active && h->rooms.guests && h->family.placed)
    for (int i = 0; i < PET_COUNT; i++) {
      const Pet *q = &h->family.members[i];
      if (guestVisible(h, i) && visiting(q) && q->visit.index == index)
        return i;
    }
  return -1;
}
static inline int startVisit(Home *h, Pet *p, int index, int automatic,
                             int dangle, int guest) {
  Toys *t = &h->room.toys;
  if (!h->indoors || h->trip.active || p->held || t->dragging ||
      (unsigned)index >= h->decor.count)
    return 0;
  Piece target = h->decor.pieces[index];
  if (!playful(target.kind) || (dangle && target.kind != CAT_TOWER))
    return 0;
  if (visiting(p) && p->visit.index == index && p->visit.dangle == dangle &&
      p->activity != VISIT_RETURN) {
    if (p->activity == BOX_HIDE)
      change(p, BOX_POP);
    else if (p->activity == SOFA_NAP)
      wakeOnSofa(p);
    return 1;
  }
  if (!guest) {
    int occupant = guestUsing(h, index);
    if (occupant >= 0) {
      if (automatic)
        return 0;
      endVisit(&h->family.members[occupant]);
    }
    stopPlay(t, p);
  } else {
    Toys unused = {0};
    stopPlay(&unused, p);
  }
  samplePointer(p, 0, 0, 0);
  p->love = 0;
  p->nextNap = 0;
  if (!guest)
    h->nextPiece = (index + 1) % h->decor.count;
  Visit *v = &p->visit;
  *v = (Visit){.index = index,
               .kind = target.kind,
               .center = target.x * 2,
               .automatic = automatic,
               .dangle = dangle};
  if (target.kind == CAT_TOWER)
    h->nextDangle[index] = !dangle;
  if (napSpot(target.kind))
    p->napFor = 15;
  planVisit(h, p);
  if (p->support == FLOOR_ID)
    visitStage(p, VISIT_APPROACH);
  else {
    p->support = 0;
    visitStage(p, VISIT_LAND);
  }
  return 1;
}
static inline int beginVisit(Home *h, Pet *p, int index, int automatic,
                             int dangle) {
  return startVisit(h, p, index, automatic, dangle, 0);
}
static inline int inviteToPiece(Home *h, Pet *p, int index, int automatic) {
  return beginVisit(h, p, index, automatic, 0);
}
// The regular need scheduler decides when to nap. At that instant a nearer
// sofa can take the place of a bed, or give him a spot if the bed is put away.
static inline void considerSofa(Home *h, Pet *p) {
  Toys *t = &h->room.toys;
  // Reaching the bed also starts NAP at elapsed zero. That is the end
  // of a route, not a new decision to make.
  if (t->inBed)
    return;
  int seekingBed = t->focus == BED && t->independent && !t->age;
  if (!seekingBed && !(p->activity == NAP && !p->elapsed && !t->focus))
    return;
  if (p->paused || p->held || t->dragging)
    return;
  const Item *bed = &t->items[BED];
  float distance = seekingBed ? hypotf(p->x - bed->x, p->y - bed->y) : INFINITY;
  int chosen = -1;
  for (int i = 0; i < h->decor.count; i++) {
    Piece a = h->decor.pieces[i];
    if (!napSpot(a.kind) || guestUsing(h, i) >= 0)
      continue;
    float d = hypotf(p->x - 2 * a.x, p->y - SOFA_SEAT_Y);
    if (a.kind == favoriteOf(p->species))
      d *= .72f;
    if (d < distance) {
      chosen = i;
      distance = d;
    }
  }
  if (chosen >= 0) {
    float length = seekingBed ? t->napLength : p->napFor;
    if (inviteToPiece(h, p, chosen, 1))
      p->napFor = length;
  }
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
  if (!p->nextVisit) {
    p->nextVisit = p->time + 12;
    // First pick goes to this animal's favorite. Then take turns as usual.
    int favorite = firstOfKind(&h->decor, favoriteOf(p->species));
    if (favorite >= 0)
      h->nextPiece = favorite;
  }
  if (!h->decor.count || h->trip.active || p->time < p->nextVisit || p->held ||
      p->paused || p->activity != ROAM || !p->support || p->love > 0 ||
      p->settle > 0 || t->focus || t->dragging || p->time < t->chooseAfter ||
      t->round.total || visitNeeded(t, p) ||
      (p->pointer.recent > 0 && nearby(&h->room.world, p)))
    return;
  for (int n = 0; n < h->decor.count; n++) {
    int index = (n + h->nextPiece) % h->decor.count;
    int kind = h->decor.pieces[index].kind;
    // Leave the sofa for nap time. Alternate play and climbing on the tower.
    if (playful(kind) && !napSpot(kind) && guestUsing(h, index) < 0) {
      beginVisit(h, p, index, 1, kind == CAT_TOWER && h->nextDangle[index]);
      return;
    }
  }
  p->nextVisit = p->time + 10;
}
// Stagger first visits by species. Try a favorite, then rotate through
// free pieces. Leave lead actions, the shared bowl and greetings alone.
static inline void considerGuestVisit(Home *h, const Pet *lead, Pet *q) {
  const Toys *t = &h->room.toys;
  int nap = q->activity == NAP && !q->elapsed;
  if (!q->nextVisit)
    q->nextVisit = q->time + 9 + (q->species * 7) % 17;
  if (!h->decor.count || h->trip.active || t->round.total || t->dragging ||
      q->held || q->paused || q->hello > 0 || q->trickQueued ||
      h->family.meeting == (int)q->species + 1 ||
      (!nap && (q->activity != ROAM || !q->support || q->time < q->nextVisit ||
                q->pointer.recent > 0 || q->settle > 0 || q->love > 0 ||
                visitNeeded(t, q))))
    return;
  int start = q->visit.kind ? (q->visit.index + 1) % h->decor.count
                            : firstOfKind(&h->decor, favoriteOf(q->species));
  if (start < 0)
    start = q->species % h->decor.count;
  for (int i = 0; i < h->decor.count; i++) {
    int index = (i + start) % h->decor.count;
    int kind = h->decor.pieces[index].kind;
    if (!playful(kind) || !!napSpot(kind) != nap ||
        (visiting(lead) && lead->visit.index == index) ||
        guestUsing(h, index) >= 0)
      continue;
    float length = q->napFor;
    if (startVisit(h, q, index, 1, kind == CAT_TOWER && h->nextDangle[index],
                   1)) {
      if (nap)
        q->napFor = length;
      return;
    }
  }
  q->nextVisit = q->time + 6 + (q->species % 5);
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
  if (canFly(p->species)) {
    float smooth = softCurve(u);
    float lift = fminf(ROOM_H * .12f, fminf(y, v->fromY) - 126);
    p->x = v->fromX + (x - v->fromX) * smooth;
    p->y = v->fromY + (y - v->fromY) * smooth - wingRise(p, u, lift * v->lift);
    p->dir = x < v->fromX ? -1 : 1;
    p->support = 0;
    return u >= 1;
  }
  JumpFrame f = arc(v->fromX, v->fromY, x, y,
                    fmaxf(126, fminf(y, v->fromY) - rise * v->lift), u, 3);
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
static inline float easeVisit(float t) {
  float u = clamp(t, 0, 1);
  return u * u * (3 - 2 * u);
}
// The next tap meets the bob at the bottom of the arc. Each impact adds
// momentum. After the third swipe the pendulum is free to settle.
static inline void batDangle(Pet *p) {
  Visit *v = &p->visit;
  const float halfPeriod = 1.06f, first = .78f;
  float t = p->elapsed - first;
  v->paw = 0;
  for (int i = 0; i < 3; i++) {
    float d = t - i * halfPeriod;
    v->paw = fmaxf(v->paw, easeVisit(1 - fabsf(d) / (d < 0 ? .24f : .32f)));
  }
  v->taps = (int)clamp(floorf(t / halfPeriod) + 1, 0, 3);
  float since = t - (v->taps - 1) * halfPeriod;
  if (!v->taps)
    v->angle =
        (1 - easeVisit(p->elapsed / first)) * .072f * sinf(p->time * 2.2f);
  else {
    float impulse = .65f + .12f * (v->taps - 1);
    float decay = v->taps == 3 ? 1.35f : .72f;
    v->angle = v->side * impulse * expf(-decay * since) *
               sinf(3.141593f * since / halfPeriod);
  }
  v->gazeX = sinf(v->angle) * v->side;
}
// Sink behind the rim, show only ears, peek, disappear, then peek again.
static inline float boxDepth(float t) {
  return easeVisit(t / .47f) - .20f * easeVisit((t - 1.03f) / .22f) -
         .45f * easeVisit((t - 1.56f) / .34f) +
         .65f * easeVisit((t - 3.01f) / .32f) -
         .80f * easeVisit((t - 4.08f) / .48f);
}
// Rides and riders use the very same offset in the 1x room art. Board
// and dismount at rest, with an ease in and out at both ends. The pet's
// personal jump height still determines its approach and ball-pit jumps.
static inline int rideRise(int k, float u) {
  float ramp = sinf(3.14159265f * clamp(u / 4.8f, 0, 1));
  float turn = u * 5.23598775f;
  switch (k) {
  case FLYING_SAUCER:
    return roundf(ramp * ramp * (27 + 5 * sinf(turn)));
  case BALLOONS:
    return roundf(ramp * ramp * (38 + 3 * sinf(turn)));
  case ROCKING_PONY:
    return roundf(ramp * (3 - 3 * cosf(turn * 2)));
  case SPEEDSTER:
  case TOY_TRAIN:
    return roundf(ramp * (1 - cosf(turn * 3)));
  default:
    return 0;
  }
}
// Keep the contact point, animation and scenery on one clock. All arcs
// start and settle on the surface. The swing is a short pendulum.
static inline void favoritePlay(const Home *h, Pet *p) {
  Visit *v = &p->visit;
  float u = p->elapsed;
  if (v->kind == ICE_RINK) {
    float phase = u * 3.141593f * 1.25f;
    float x = v->seatX + v->side * 23 * sinf(phase);
    p->x = clamp(x, 72, roomWidth(h) - 72);
    p->dir = cosf(phase) < 0 ? -v->side : v->side;
  } else if (v->kind == SCRATCHER) {
    v->paw = .5f + .5f * sinf(u * 14);
    v->gazeX = .5f;
    p->y = 448 - roundf(3 * v->paw);
  } else if (v->kind == VINE_SWING) {
    float phi = u * 3.926991f;
    v->angle = .166f * sinf(phi) * sinf(fminf(u, 4.8f) * .654498f);
    p->x =
        clamp(v->seatX + roundf(230 * sinf(v->angle)), 72, roomWidth(h) - 72);
    p->y = playHeight(v->kind) - roundf(230 * (1 - cosf(v->angle)));
    v->gazeX = cosf(phi) * v->side;
  } else if (bounceSpot(v->kind)) {
    float phase = fmodf(u, 1.2f) / 1.2f;
    v->progress = clamp((phase - .09f) / .82f, 0, 1);
    float hop = 4 * v->progress * (1 - v->progress);
    float height = v->kind == TRAMPOLINE   ? 195
                   : v->kind == STONE_ARCH ? 68
                   : v->kind == RAINBOW    ? 118
                                           : 139;
    p->y = playHeight(v->kind) - roundf(height * hop * v->lift);
    v->paw = phase < .18f ? sinf(phase * 17.4533f) : 0;
  } else if (splashSpot(v->kind)) {
    v->paw = .5f - .5f * cosf(u * 7.853982f);
    int soak = v->kind == HOT_SPRING;
    p->y = playHeight(v->kind) - roundf((soak ? 3 : 9) * v->paw);
    p->x = clamp(v->seatX + roundf((soak ? 2 : 9) * sinf(u * 3.926991f)), 72,
                 roomWidth(h) - 72);
  } else if (v->kind == PIANO || v->kind == MUSIC_BOX) {
    float beat = fabsf(sinf(u * 6.544985f));
    v->paw = .5f + .5f * sinf(u * 13.08997f);
    p->y = playHeight(v->kind) - roundf(beat * (v->kind == MUSIC_BOX ? 21 : 5));
    v->gazeX = cosf(u * 6.544985f);
  } else if (v->kind == EASEL || v->kind == BUBBLE_TANK ||
             v->kind == TELESCOPE) {
    v->gazeX = cosf(u * 3.926991f);
    v->gazeY = sinf(u * 3.926991f);
    v->paw = .5f - .5f * cosf(u * 7.853982f);
  } else if (v->kind >= STAR_ARCADE) {
    int k = v->kind;
    float turn = u * 5.23598775f;
    v->angle = sinf(turn);
    v->paw = .5f - .5f * cosf(2 * turn);
    v->gazeX = cosf(turn * .5f);
    v->gazeY = sinf(turn * .5f);
    v->progress = clamp(u / 4.8f, 0, 1);
    p->y = playHeight(k) - 2 * rideRise(k, u);
    if (k == JUKEBOX || k == DISCO_PAD) {
      p->y -= roundf((k == DISCO_PAD ? 24 : 16) * v->paw * v->lift);
      p->x = clamp(v->seatX + roundf((k == DISCO_PAD ? 14 : 5) * v->angle), 72,
                   roomWidth(h) - 72);
    } else if (k == KOI_BRIDGE) {
      p->dir = v->gazeX < 0 ? -1 : 1;
      p->x = clamp(v->seatX + roundf(13 * v->gazeY), 72, roomWidth(h) - 72);
    } else if (k == STAR_ARCADE || k == DRUM_KIT || k == FOSSIL_DIG)
      p->y -= roundf(4 * v->paw);
  }
}
// Rebind an active visit after committing an edit. A moved perch carries
// its occupant. A pet still on the way gets a fresh approach to the piece.
static inline void followFurniture(Home *h, Pet *p, int index, int guest) {
  Visit *v = &p->visit;
  if (index < 0 || index >= h->decor.count ||
      h->decor.pieces[index].kind != v->kind) {
    endVisit(p);
    return;
  }
  v->index = index;
  if (!guest)
    h->nextPiece = (index + 1) % h->decor.count;
  if (v->center == h->decor.pieces[index].x * 2)
    return;
  v->center = h->decor.pieces[index].x * 2;
  planVisit(h, p);
  if (p->support == FURNITURE_ID) {
    p->x = v->seatX;
    p->dir = p->activity == TOWER_PERCH ? -v->side : v->side;
    if (p->activity == WATCH_FISH)
      watchFish(p);
    if (p->activity == BAT_DANGLE)
      batDangle(p);
    if (p->activity == FAVORITE_PLAY)
      favoritePlay(h, p);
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
  if (p->support != FURNITURE_ID || !visiting(p))
    return 0;
  if (p->activity == BOX_HIDE) {
    change(p, BOX_POP);
    return 1;
  }
  if (p->activity == SOFA_NAP) {
    wakeOnSofa(p);
    return 1;
  }
  p->support = 0;
  visitStage(p, VISIT_RETURN);
  return 1;
}
static inline void visitStep(Home *h, Pet *p, float dt, int guest) {
  if (p->held)
    return;
  Visit *v = &p->visit;
  Toys *t = &h->room.toys;
  if ((unsigned)v->index >= h->decor.count ||
      h->decor.pieces[v->index].kind != v->kind ||
      h->decor.pieces[v->index].x * 2 != v->center ||
      (v->automatic &&
       (p->paused || (!napSpot(v->kind) && visitNeeded(t, p))))) {
    endVisit(p);
    return;
  }
  int climbing = p->activity == TOWER_SCRAMBLE || p->activity == TOWER_PULL;
  p->elapsed += climbing ? dt * paceScale(&p->care) : dt;
  p->time += dt;
  p->love -= dt;
  passTime(&p->care, dt, sleeping(p),
           p->support != FURNITURE_ID || p->activity == BAT_DANGLE ||
               p->activity == FAVORITE_PLAY);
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
      visitStage(p, v->kind == AQUARIUM                  ? TANK_JUMP
                    : v->kind == CAT_TOWER && !v->dangle ? TOWER_SPRING
                                                         : FURNITURE_JUMP);
    }
    break;
  case FURNITURE_JUMP: {
    Activity landing = v->dangle           ? BAT_DANGLE
                       : napSpot(v->kind)  ? SOFA_NAP
                       : hideSpot(v->kind) ? BOX_HIDE
                                           : FAVORITE_PLAY;
    float y = v->dangle             ? TOY_LEDGE_Y
              : landing == SOFA_NAP ? SOFA_SEAT_Y
              : landing == BOX_HIDE ? BOX_RIM_Y
                                    : playHeight(v->kind);
    if (visitArc(p, v->seatX, y, v->dangle ? 31 : 56,
                 v->dangle ? .68f : .56f)) {
      arrive(p, v->seatX, y, FURNITURE_ID, landing);
      p->dir = side;
      if (landing == BAT_DANGLE)
        batDangle(p);
      else if (landing == FAVORITE_PLAY)
        favoritePlay(h, p);
    }
    break;
  }
  case FAVORITE_PLAY:
    favoritePlay(h, p);
    if (u >= 4.8f) {
      int snack = v->kind == GROVE || v->kind == PICNIC ||
                  v->kind == APPLE_TREE || v->kind == POPCORN_CART;
      // Left alone, a pet only takes enough food to fill up.
      if (snack)
        eatFood(&p->care, v->automatic ? fmin(5, p->care.hunger) : 5);
      exert(&p->care, snack ? 0 : .5, v->kind == favoriteOf(p->species) ? 7 : 4,
            snack ? 0 : 1);
      if (!guest)
        t->quiet = 0;
      jumpFromFurniture(p);
    }
    break;
  case SOFA_NAP:
    if (u >= p->napFor)
      wakeOnSofa(p);
    break;
  case SOFA_WAKE:
    if (u >= 1.86f)
      jumpFromFurniture(p);
    break;
  case BOX_HIDE:
    v->depth = boxDepth(u);
    if (u >= HIDE_TIME) {
      adjustCare(&p->care, 0, v->kind == favoriteOf(p->species) ? 6 : 3, 0);
      if (!guest)
        t->quiet = 0;
      change(p, BOX_POP);
    }
    break;
  case BOX_POP:
    v->depth = fmaxf(0, v->depth - 3.2f * dt);
    if (u >= .46f)
      jumpFromFurniture(p);
    break;
  case BAT_DANGLE:
    batDangle(p);
    if (u >= DANGLE_TIME) {
      exert(&p->care, .5, 5, 2);
      if (!guest)
        t->quiet = 0;
      jumpFromFurniture(p);
    }
    break;
  case TOWER_SPRING: {
    if (!canClimb(p->species)) {
      float duration = canFly(p->species) ? 1.38f : .87f;
      if (visitArc(p, v->seatX, TOWER_TOP_Y, arcClearance(p->species),
                   duration / paceScale(&p->care))) {
        arrive(p, v->seatX, TOWER_TOP_Y, FURNITURE_ID, TOWER_PERCH);
        p->dir = -side;
        exert(&p->care, .5, 3, 1);
      }
      break;
    }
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
    ClimbGait gait = climbGaits[p->species];
    float cycle = 6.2831853f * gait.towerCycles * f;
    float angle = 6.2831853f * gait.towerCycles * gait.strokes;
    p->x = v->fromX + side * 2 * sinf(cycle);
    p->y = TOWER_BASE_Y - (TOWER_BASE_Y - TOWER_GRIP_Y) *
                              (f - gait.pulse * sinf(f * angle) / angle);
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
      exert(&p->care, .5, 3, 1);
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
      if (!guest)
        t->quiet = 0;
      jumpFromFurniture(p);
    }
    break;
  }
  case VISIT_RETURN: {
    float x = clamp(v->walkX - side * 45, 72, roomWidth(h) - 72);
    if (visitArc(p, x, ROOM_H, 34, v->kind == CAT_TOWER ? .83f : .69f)) {
      p->x = x;
      p->y = ROOM_H;
      p->support = FLOOR_ID;
      p->base = h->room.world.area;
      endVisit(p);
      p->love = 1.05f;
      p->settle = 1.6f;
      p->nextVisit = p->time + 32 + rand() % 16;
      if (!guest)
        t->chooseAfter = p->time + 1;
    }
    break;
  }
  default:
    endVisit(p);
    break;
  }
}
