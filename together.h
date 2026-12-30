#pragma once
#include "pair_moves.h"

// Only the active space owns a party. Refer to pets by stable IDs so that
// copies made by the room editor and saves never contain dangling pointers.
static inline Pet *partyPet(Home *h, Pet *lead, Species id) {
  return lead->species == id ? lead : &h->family.members[id];
}
static inline int hereTogether(const Home *h, const Pet *lead, Species id) {
  return isPet(id) && (id == lead->species || guestVisible(h, id));
}
static inline void releasePartner(Pet *p, Species other, int completed,
                                  int napTime) {
  if (!p->pair.pose || p->pair.partner != other)
    return;
  p->socialAfter = p->time + (completed ? 12 : 4);
  p->pointer.recent = 0;
  if (p->activity == NAP && napTime && p->support)
    stretch(p);
  else
    relax(p);
  if (!p->support) {
    p->vx = 0;
    p->vy = fmaxf(0, p->vy);
  }
  p->wait = .85f;
  p->settle = completed ? 1.2f : .35f;
  p->nextClimb = fmax(p->nextClimb, p->time + 2);
  p->nextVisit = fmax(p->nextVisit, p->time + 2);
}
static inline void endPair(Home *h, Pet *lead, PairRound *r, int completed) {
  if (!r->kind)
    return;
  Pet *a = partyPet(h, lead, r->left), *b = partyPet(h, lead, r->right);
  for (int i = 0; i < 2; i++) {
    Pet *p = i ? b : a;
    if (completed) {
      PlayHistory *memory = &h->family.social.history[p->species];
      memory->partner = i ? a->species : b->species;
      memory->last = r->kind;
      memory->tried |= 1u << r->kind;
      if (memory->tried == (1u << PAIR_KINDS) - 2)
        memory->tried = 0;
      if (r->kind == PAIR_CUDDLE)
        memory->comfortAfter = p->time + 90;
      // Give credit once, after the last real contact. Pair play does not
      // mint coins or count as the player's own care or friendship action.
      if (lively(r->kind)) {
        exert(&p->care, .35, 5, 1.2);
        activePlay(&p->care, 1);
        if (p == lead)
          entertained(&currentSpace(h)->toys, p);
      } else
        adjustCare(&p->care, 0, r->kind == PAIR_CUDDLE ? 4 : 2, 0);
      if (r->kind != PAIR_NAP)
        p->love = 1.05f;
    }
    releasePartner(p, i ? a->species : b->species, completed,
                   r->kind == PAIR_NAP);
  }
  *r = (PairRound){0};
  h->family.greetAt = fmax(h->family.greetAt, lead->time + 5);
}
static inline void stopPairs(Home *h, Pet *lead) {
  Social *s = &h->family.social;
  for (int i = 0; i < MAX_PAIRS; i++)
    endPair(h, lead, &s->rounds[i], 0);
  s->next = 0;
}
static inline void stopPairWith(Home *h, Pet *lead, Species id) {
  Social *s = &h->family.social;
  for (int i = 0; i < MAX_PAIRS; i++)
    if (inPair(s->rounds + i, id))
      endPair(h, lead, s->rounds + i, 0);
}
static inline int holdsPair(const Pet *p, const PairRound *r, Species other) {
  if (p->held || p->paused || p->screen != r->screen || !p->pair.pose ||
      p->pair.partner != other)
    return 0;
  return p->pair.pose == CURLED_UP ? p->activity == NAP
                                   : p->activity == TOGETHER;
}
static inline int pairIntact(Home *h, Pet *lead, const PairRound *r) {
  Space *s = currentSpace(h);
  if (h->trip.active || r->indoors != h->indoors || s->toys.round.total ||
      (r->spontaneous && h->prefs.manualPairs) ||
      !hereTogether(h, lead, r->left) || !hereTogether(h, lead, r->right) ||
      (inPair(r, lead->species) && (s->toys.focus || s->toys.dragging)) ||
      r->screen >= (s->world.screenCount ? s->world.screenCount : 1))
    return 0;
  Box area = workArea(&s->world, r->screen);
  float edge = 24 * r->scale + r->extent;
  if (area.b != r->floor || r->scale != s->world.scale ||
      r->center < area.x + edge - .01f || r->center > area.r - edge + .01f)
    return 0;
  Pet *a = partyPet(h, lead, r->left), *b = partyPet(h, lead, r->right);
  return holdsPair(a, r, b->species) && holdsPair(b, r, a->species);
}
static inline void prunePairs(Home *h, Pet *lead) {
  Social *s = &h->family.social;
  for (int i = 0; i < MAX_PAIRS; i++) {
    PairRound *r = s->rounds + i;
    if (r->kind && !pairIntact(h, lead, r))
      endPair(h, lead, r, 0);
  }
}

static inline PairGate pairReady(const Home *h, const Pet *lead, const Pet *a,
                                 const Pet *b, PairKind kind) {
  const Space *s = h->indoors ? &h->room : &h->desk;
  const Toys *t = &s->toys;
  if (kind <= NO_PAIR || kind >= PAIR_KINDS || a->species == b->species ||
      !hereTogether(h, lead, a->species) || !hereTogether(h, lead, b->species))
    return PAIR_AWAY;
  if (a->screen != b->screen || a->screen < 0 ||
      a->screen >= (s->world.screenCount ? s->world.screenCount : 1))
    return PAIR_SCREEN;
  if (h->trip.active || a->held || b->held || t->dragging ||
      a->activity == SCREEN_JUMP || b->activity == SCREEN_JUMP)
    return PAIR_BUSY;
  if (a->paused || b->paused)
    return PAIR_STAY;
  if (t->round.total || a->activity == EAT || b->activity == EAT ||
      ((a == lead || b == lead) && t->focus == BOWL && t->food) ||
      (borrowedItem(&h->family) == BOWL &&
       (h->family.borrower == (int)a->species + 1 ||
        h->family.borrower == (int)b->species + 1)))
    return PAIR_MEAL;
  if (lively(kind)) {
    if (a->care.energy <= TIRED_AT || b->care.energy <= TIRED_AT)
      return PAIR_TIRED;
    if (a->care.hunger >= VERY_HUNGRY_AT || b->care.hunger >= VERY_HUNGRY_AT)
      return PAIR_HUNGRY;
  }
  Box box = workArea(&s->world, a->screen);
  float w = (box.r - box.x) / s->world.scale;
  if (w < (lively(kind) ? 124 : 90) || box.b - box.y < 62 * s->world.scale)
    return PAIR_SPACE;
  return PAIR_OK;
}

// Find space for the actual path, not just the first two poses. Prefer a
// clear stretch near both pets, without sitting on food or another pair.
static inline int meetingPlace(Home *h, Pet *lead, Pet *a, Pet *b,
                               PairRound *r) {
  Space *s = currentSpace(h);
  Box box = workArea(&s->world, a->screen);
  int scale = s->world.scale;
  float available = (box.r - box.x) * .5f - 24 * scale;
  float reach = r->kind == PAIR_TAG     ? 72
                : r->kind == PAIR_CATCH ? 53
                : r->kind == PAIR_DANCE ? 31
                                        : 20;
  float extent = fminf(reach * scale, available);
  float lo = box.x + 24 * scale + extent, hi = box.r - 24 * scale - extent;
  float midpoint = clamp((a->x + b->x) * .5f, lo, hi);
  float best = INFINITY;
  for (int n = -1; n <= (int)ceilf((hi - lo) / (5 * scale)); n++) {
    float x = n < 0 ? midpoint : fminf(hi, lo + 5 * n * scale);
    float cost = fabsf(x - midpoint) * .36f;
    for (int i = 0; i < MAX_PAIRS; i++) {
      PairRound *other = &h->family.social.rounds[i];
      if (other->kind && other->screen == a->screen &&
          fabsf(x - other->center) < extent + other->extent + 40 * scale)
        cost = INFINITY;
    }
    if (cost >= best)
      continue;
    for (int k = BED; k <= BALL; k++) {
      const Item *item = s->toys.items + k;
      if (!item->visible || item->support != FLOOR_ID || item->y != box.b)
        continue;
      float gap =
          extent + scale * (18 + halfWidth((Layer)k)) - fabsf(item->x - x);
      if (gap > 0)
        cost += gap * (r->kind == PAIR_TAG ? .25f : 1.3f);
    }
    for (int i = -1; i < PET_COUNT; i++) {
      if (i >= 0 && !guestVisible(h, i))
        continue;
      const Pet *q = i < 0 ? lead : h->family.members + i;
      if (q == a || q == b || q->support != FLOOR_ID || q->screen != a->screen)
        continue;
      float gap = extent + scale * 37 - fabsf(x - q->x);
      if (gap > 0)
        cost += gap * (sleeping(q) || q == lead ? 4 : .45f);
    }
    if (cost < best) {
      best = cost;
      r->center = x;
    }
  }
  if (!isfinite(best))
    return 0;
  r->extent = extent;
  r->screen = a->screen;
  r->floor = box.b;
  r->indoors = h->indoors;
  r->scale = scale;
  return 1;
}
static inline void setTempo(PairRound *r, const Pet *a, const Pet *b) {
  // Match the slower playmate, including weight and species pace.
  float pace = fminf(paceScale(&a->care) * sqrtf(pets[a->species].pace),
                     paceScale(&b->care) * sqrtf(pets[b->species].pace));
  switch (r->kind) {
  case PAIR_TAG:
    r->tempo = (.74f + (r->extent * 2 / r->scale - 33) / 122) / pace;
    r->length = r->tempo * 4;
    break;
  case PAIR_CATCH:
    r->tempo = .86f / sqrtf(pace);
    r->length = r->tempo * 6 + 1.32f;
    break;
  case PAIR_DANCE:
    r->tempo = .68f / sqrtf(pace);
    r->length = r->tempo * 8;
    break;
  case PAIR_CUDDLE:
    r->length = 7.5f;
    break;
  case PAIR_NAP:
    r->length =
        1.65f + (fmin(a->care.energy, b->care.energy) <= TIRED_AT ? 22 : 14);
    break;
  default:
    break;
  }
}
static inline void callPartner(Pet *p, Species other) {
  endVisit(p);
  if (p->support != FLOOR_ID)
    drop(p);
  change(p, TOGETHER);
  p->pair = (PairAction){MEET_UP, other, 0};
  p->vx = p->vy = p->hello = p->love = 0;
  p->loftTrip = p->trickQueued = p->trickRequested = 0;
  p->destination = 0;
  p->landing = (Perch){0};
  p->pointer.recent = 0;
  p->bondPlay = (BondPlay){0};
}

static inline PairGate startPair(Home *h, Pet *lead, Species one, Species two,
                                 PairKind kind, int automatic) {
  if (!isPet(one) || !isPet(two))
    return PAIR_AWAY;
  Pet *a = partyPet(h, lead, one), *b = partyPet(h, lead, two);
  PairGate gate = pairReady(h, lead, a, b, kind);
  if (gate != PAIR_OK)
    return gate;
  Family *f = &h->family;
  Social *social = &f->social;
  if (automatic && (h->prefs.manualPairs || a->pair.pose || b->pair.pose))
    return PAIR_BUSY;
  if (a->x > b->x) {
    Pet *tmp = a;
    a = b;
    b = tmp;
  }
  PairRound round = {.kind = kind,
                     .left = a->species,
                     .right = b->species,
                     .spontaneous = automatic};
  // An explicit invitation can end an existing round for either participant.
  if (!automatic) {
    stopPairWith(h, lead, one);
    stopPairWith(h, lead, two);
  }
  int slot = 0;
  while (slot < MAX_PAIRS && social->rounds[slot].kind)
    slot++;
  if (slot >= MAX_PAIRS || !meetingPlace(h, lead, a, b, &round)) {
    if (automatic)
      return PAIR_SPACE;
    // Give the selected pair priority on a crowded screen. Pairs on
    // other displays carry on playing.
    for (int i = 0; i < MAX_PAIRS; i++) {
      PairRound *r = social->rounds + i;
      if (r->kind && r->screen == a->screen)
        endPair(h, lead, r, 0);
    }
    slot = 0;
    while (slot < MAX_PAIRS && social->rounds[slot].kind)
      slot++;
    if (slot >= MAX_PAIRS || !meetingPlace(h, lead, a, b, &round))
      return PAIR_SPACE;
  }
  if (f->borrower == (int)one + 1 || f->borrower == (int)two + 1)
    endFriendTurn(h, lead->time);
  if (a == lead || b == lead)
    stopPlay(&currentSpace(h)->toys, lead);
  if (a == lead || b == lead || f->meeting == (int)one + 1 ||
      f->meeting == (int)two + 1)
    f->meeting = 0;
  setTempo(&round, a, b);
  callPartner(a, b->species);
  callPartner(b, a->species);
  social->rounds[slot] = round;
  social->next = lead->time + 4;
  return PAIR_OK;
}

static inline int wantsCompany(Home *h, const Pet *lead, const Pet *q) {
  const Toys *t = &currentSpace(h)->toys;
  const Family *f = &h->family;
  if (q->pair.pose || q->time < q->socialAfter || q->held || q->paused ||
      q->activity != ROAM || !q->support || q->trickQueued || bonding(q) ||
      q->destination || q->pointer.recent > 0 || q->hello > 0 || q->love > 0 ||
      f->borrower == (int)q->species + 1 ||
      (f->meeting && (q == lead || f->meeting == (int)q->species + 1)))
    return 0;
  if (q == lead && (t->focus || q->time < t->chooseAfter))
    return 0;
  // Let a very hungry friend seek food or settle after some comfort.
  // A nap, a new bowl or an explicit invitation can always take priority.
  if ((q->care.hunger >= VERY_HUNGRY_AT || q->care.energy < 34) &&
      q->care.energy > TIRED_AT + 5 &&
      q->time < f->social.history[q->species].comfortAfter)
    return 0;
  if (q->care.hunger >= HUNGRY_AT && t->items[BOWL].visible && t->food &&
      q->care.energy > EXHAUSTED_AT)
    return 0;
  return 1;
}
static inline PairKind chooseTogether(const Pet *a, const Pet *b,
                                      const Social *social) {
  double energy = fmin(a->care.energy, b->care.energy);
  if (energy <= TIRED_AT + 5)
    return PAIR_NAP;
  if (energy < 34 || fmax(a->care.hunger, b->care.hunger) >= VERY_HUNGRY_AT)
    return PAIR_CUDDLE;
  const PlayHistory *x = &social->history[a->species],
                    *y = &social->history[b->species];
  if (!social->sequence && !x->last && !y->last)
    return PAIR_TAG;
  int bored = fmin(a->care.happiness, b->care.happiness) <= BORED_AT;
  // Prefer something neither pet has done recently, with a little
  // variation among equally good games. A bored pet wants to move.
  int best = -100;
  PairKind choice = PAIR_CATCH;
  for (PairKind k = PAIR_TAG; k < PAIR_KINDS; k++) {
    if (bored && !lively(k))
      continue;
    unsigned bit = 1u << k;
    int score = rand() % 7;
    score -= 8 * (!!(x->tried & bit) + !!(y->tried & bit));
    score -= 18 * ((x->last == k) + (y->last == k));
    if (k == PAIR_NAP && energy > 70)
      score -= 4;
    if (score > best) {
      choice = k;
      best = score;
    }
  }
  return choice;
}
static inline void makeFriends(Home *h, Pet *lead) {
  Family *f = &h->family;
  Social *s = &f->social;
  const Toys *t = &currentSpace(h)->toys;
  if (h->prefs.manualPairs || !f->placed || h->trip.active || t->round.total ||
      t->dragging) {
    s->next = 0;
    return;
  }
  if (!s->next)
    s->next = lead->time + 6;
  if (lead->time < s->next)
    return;
  s->next = lead->time + 1.25;
  // Rotate the first choice through the party, including guests playing
  // with each other while the selected Deskie does something else.
  Pet *ready[PET_COUNT];
  int n = 0;
  for (int k = 0; k < PET_COUNT; k++) {
    int id = (s->cursor + k) % PET_COUNT;
    if (!hereTogether(h, lead, (Species)id))
      continue;
    Pet *q = partyPet(h, lead, (Species)id);
    if (wantsCompany(h, lead, q))
      ready[n++] = q;
  }
  // Prefer a new playmate if there are several choices. Give friends
  // who only have each other a turn in the second pass.
  for (int repeat = 0; repeat < 2; repeat++)
    for (int i = 0; i + 1 < n; i++) {
      int tried = 0;
      for (int j = i + 1; j < n; j++) {
        Pet *a = ready[i], *b = ready[j];
        if (a->screen != b->screen)
          continue;
        const PlayHistory *x = &s->history[a->species],
                          *y = &s->history[b->species];
        int familiar = (x->last && x->partner == b->species) ||
                       (y->last && y->partner == a->species);
        if (familiar != repeat)
          continue;
        PairKind kind = chooseTogether(a, b, s);
        if (startPair(h, lead, a->species, b->species, kind, 1) == PAIR_OK) {
          s->cursor = (b->species + 1) % PET_COUNT;
          s->sequence++;
          s->next = lead->time + (n > 3 ? 4 : 19) + rand() % 5;
          return;
        }
        // Do not repeat the same expensive space scan for hundreds of
        // combinations on a packed desktop.
        if (++tried == 3)
          break;
      }
    }
}

static inline int walkOver(World *w, Pet *p, float target, int facing,
                           float dt) {
  Box anchor = w->area;
  w->area = workArea(w, p->screen);
  // Real gravity, including a drop from a window ledge or the loft. Skip
  // intervening platforms without ever moving a window or another user item.
  p->destination = FLOOR_ID;
  step(w, p, dt);
  p->destination = 0;
  w->area = anchor;
  if (p->support != FLOOR_ID)
    return 0;
  float speed = 114 * w->scale * paceScale(&p->care) * pets[p->species].pace;
  float gap = target - p->x;
  if (fabsf(gap) > speed * dt) {
    p->dir = gap > 0 ? 1 : -1;
    p->vx = p->dir * speed;
    p->x += p->vx * dt;
    return 0;
  }
  p->x = target;
  p->vx = p->vy = 0;
  p->dir = facing;
  return 1;
}
static inline void pairTick(Pet *p, float dt) {
  p->time += dt;
  p->elapsed += dt;
  p->pointer.recent = 0;
  p->cooldown -= dt;
  p->ignoreTime -= dt;
  passTime(&p->care, dt, sleeping(p),
           !p->support || fabsf(p->vx) > 0 || p->pair.pose == CATCH_TAP ||
               p->pair.pose == DANCE_STEP);
}

// Called once per physics tick before ordinary care/solo motion. A pair
// advances BOTH pets, never a second copy of a toy or the selected pet.
static inline void updatePairs(Home *h, Pet *lead, float dt) {
  if (dt <= 0)
    return;
  Social *social = &h->family.social;
  prunePairs(h, lead);
  makeFriends(h, lead);
  for (int i = 0; i < MAX_PAIRS; i++) {
    PairRound *r = social->rounds + i;
    if (!r->kind)
      continue;
    Pet *a = partyPet(h, lead, r->left), *b = partyPet(h, lead, r->right);
    if (!r->together) {
      if (r->wait > 30) {
        endPair(h, lead, r, 0);
        continue;
      }
      r->wait += dt;
      float x = r->center - r->extent,
            y = r->kind == PAIR_TAG ? x + 33 * r->scale : r->center + r->extent;
      World *w = &currentSpace(h)->world;
      int first = walkOver(w, a, x, 1, dt),
          second = walkOver(w, b, y, r->kind == PAIR_TAG ? 1 : -1, dt);
      if (first && second) {
        r->together = 1;
        a->elapsed = b->elapsed = 0;
      }
      continue;
    }
    if (r->clock >= r->length) {
      endPair(h, lead, r, 1);
      continue;
    }
    performPair(r, a, b, dt);
    pairTick(a, dt);
    pairTick(b, dt);
    r->clock += dt;
  }
}
