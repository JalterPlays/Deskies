#pragma once
#include "controls.h"
#include "home.h"
#include <stdio.h>

// Reuse the searchable collection to choose either role without changing
// who the player controls. Guests are also free to play with other guests.
static inline int ownedPlayer(const Home *h, Species id) {
  return isPet(id) && !!(h->family.adopted & petBit(id));
}
static inline Species preferredPartner(const Home *h, const Pet *lead,
                                       Species first, Species previous) {
  const PairRound *r = pairFor(&h->family.social, first);
  if (r)
    return r->left == first ? r->right : r->left;
  PetSet all = h->family.adopted & ~petBit(first);
  PetSet visitingNow = (activeParty(h) | petBit(lead->species)) & all;
  PetSet choices = visitingNow ? visitingNow : all;
  if (isPet(previous) && (choices & petBit(previous)))
    return previous;
  if (capybara(first)) {
    Species other = first == YUZU ? CHAI : YUZU;
    if (choices & petBit(other))
      return other;
  }
  for (int i = 0; i < PET_COUNT; i++)
    if (choices & petBit(rosterOrder[i]))
      return rosterOrder[i];
  return PET_COUNT;
}
static inline const char *pairReason(PairGate gate) {
  switch (gate) {
  case PAIR_STAY:
    return "Resume roaming to play";
  case PAIR_MEAL:
    return "Finishing a meal";
  case PAIR_HUNGRY:
    return "Feed first or take a rest";
  case PAIR_TIRED:
    return "Sleepy! Try a cuddle or nap";
  case PAIR_SCREEN:
    return "Meet on the same screen";
  case PAIR_SPACE:
    return "Choose a larger screen";
  case PAIR_BUSY:
    return "Waiting for both pets";
  case PAIR_AWAY:
    return "Waiting for a friend";
  default:
    return "Tap a portrait to change pets";
  }
}
// The list of eligible indoor guests is the same one used for meals and
// rendering. Never override a pin or eject an unrelated guest to make room.
static inline PairArrival invitation(const Home *h, const Pet *lead,
                                     PairPanel *s) {
  const FloorPlan *floor = &h->rooms;
  PetSet wanted =
      (petBit(s->pet[0]) | petBit(s->pet[1])) & ~petBit(lead->species);
  PetSet newPlayers = wanted & ~h->family.company;
  if (h->indoors) {
    for (int i = 0; i < 2; i++) {
      Species id = s->pet[i];
      int pin = floor->pinned[id];
      if ((wanted & petBit(id)) && pin && pin != (int)floor->current + 1) {
        snprintf(s->hint, sizeof s->hint, "%s in %s", petName(&h->progress, id),
                 floor->slots[pin - 1].name);
        return OTHER_ROOM;
      }
    }
    // Guests off is a preference. Ask for an explicit tap to enable it.
    PetSet after = roomSeats(floor, h->family.company | wanted, floor->current,
                             h->decor.wide);
    PetSet required = wanted | activeParty(h);
    if ((after & required) != required) {
      strcpy(s->hint, "Room full. Try another pair.");
      return ROOM_FULL;
    }
  }
  PetSet group = h->family.company | wanted;
  PetSet eligible = h->indoors
                        ? roomSeats(floor, group, floor->current, h->decor.wide)
                        : group;
  if ((newPlayers && 1 + starCount(group) > petLimit(&h->prefs)) ||
      (wanted & seatsFor(h, eligible)) != wanted) {
    snprintf(s->hint, sizeof s->hint, "Deskies out limit is %d",
             petLimit(&h->prefs));
    strcpy(s->join, "Change limit");
    return PARTY_FULL;
  }
  if (h->indoors) {
    if (!floor->guests) {
      strcpy(s->hint, "Guests are off in Home");
      strcpy(s->join, newPlayers ? "Invite and show guests" : "Show guests");
      return GUESTS_OFF;
    }
  }
  if (newPlayers) {
    strcpy(s->hint, "Tap a portrait to change pets");
    if (newPlayers == wanted && starCount(wanted) > 1)
      strcpy(s->join, "Invite both");
    else
      snprintf(s->join, sizeof s->join, "Invite %s",
               petName(&h->progress, (newPlayers & petBit(s->pet[0]))
                                         ? s->pet[0]
                                         : s->pet[1]));
    return CAN_INVITE;
  }
  if ((wanted & h->family.placed) != wanted) {
    strcpy(s->hint, "Waiting for a friend");
    return WAITING_GUESTS;
  }
  return BOTH_HERE;
}
static inline void refreshPairPanel(PanelState *ui, Home *h, Pet *lead) {
  if (ui->page != TOGETHER_PAGE)
    return;
  PairPanel *old = &ui->pair;
  PairPanel s;
  memset(&s, 0, sizeof s);
  s.pet[0] = old->pet[0];
  s.pet[1] = old->pet[1];
  s.manual = h->prefs.manualPairs;
  if (!ownedPlayer(h, s.pet[0]))
    s.pet[0] = lead->species;
  if (!ownedPlayer(h, s.pet[1]) || s.pet[0] == s.pet[1])
    s.pet[1] = preferredPartner(h, lead, s.pet[0], PET_COUNT);
  if (!isPet(s.pet[1])) {
    s.arrival = NEED_FRIEND;
    strcpy(s.hint, "Adopt a second Deskie in Pets");
  } else {
    s.arrival = invitation(h, lead, &s);
    if (s.arrival == BOTH_HERE) {
      Pet *a = partyPet(h, lead, s.pet[0]), *b = partyPet(h, lead, s.pet[1]);
      s.activeGate = pairReady(h, lead, a, b, PAIR_TAG);
      s.quietGate = pairReady(h, lead, a, b, PAIR_NAP);
      const PairRound *r = pairFor(&h->family.social, s.pet[0]);
      s.occupied = !!(r || pairFor(&h->family.social, s.pet[1]));
      if (r && inPair(r, s.pet[1])) {
        s.playing = r->kind;
        s.pose = a->pair.pose;
        strcpy(s.hint, pairFeeling(s.pose));
      } else
        strcpy(s.hint, pairReason(s.activeGate));
    }
  }
  if (memcmp(old, &s, sizeof s)) {
    memcpy(old, &s, sizeof s);
    ui->settingsRevision++;
  }
}
static inline void openPairPanel(PanelState *ui, Home *h, Pet *lead) {
  PairPanel *s = &ui->pair;
  Species last = s->pet[1] == s->pet[0] ? PET_COUNT : s->pet[1];
  s->pet[0] = lead->species;
  s->pet[1] = preferredPartner(h, lead, s->pet[0],
                               s->pet[0] == last ? PET_COUNT : last);
  ui->page = TOGETHER_PAGE;
  ui->saveError = 0;
  refreshPairPanel(ui, h, lead);
}
static inline int choosePlayer(PanelState *ui, Home *h, Pet *lead, int k) {
  PairPanel *s = &ui->pair;
  if (ui->page != INDEX_PAGE || s->picking < 1 || s->picking > 2 ||
      !rosterActionable(ui, lead->species, k))
    return 0;
  if (k >= RC_CHOOSE && k < RC_INVITE) {
    Species id = (Species)(k - RC_CHOOSE);
    if (!ownedPlayer(h, id) || id == s->pet[2 - s->picking])
      return 0;
    s->pet[s->picking - 1] = id;
  } else if (k != RC_BACK)
    return 0;
  clearPetQuery(ui);
  s->picking = 0;
  ui->page = TOGETHER_PAGE;
  refreshPairPanel(ui, h, lead);
  return 1;
}
static inline int pairCommand(PanelState *ui, Home *h, Pet *lead, int key) {
  if (ui->page != TOGETHER_PAGE || !canChangePet(h, lead))
    return 0;
  refreshPairPanel(ui, h, lead);
  if (!progressButton(ui, key) || !pairEnabled(ui, key))
    return 0;
  PairPanel *s = &ui->pair;
  if (key == PC_PAIR_FIRST || key == PC_PAIR_SECOND) {
    clearPetQuery(ui);
    s->picking = key == PC_PAIR_FIRST ? 1 : 2;
    ui->page = INDEX_PAGE;
  } else if (key == PC_PAIR_JOIN) {
    if (s->arrival == PARTY_FULL) {
      ui->maxOut = petLimit(&h->prefs);
      openLimit(ui);
      return 1;
    }
    if (h->indoors)
      h->rooms.guests = 1;
    h->family.company |=
        (petBit(s->pet[0]) | petBit(s->pet[1])) & ~petBit(lead->species);
    syncParty(h, lead);
    h->family.greetAt = lead->time + 2;
  } else if (key == PC_AUTO_PAIRS) {
    h->prefs.manualPairs = !h->prefs.manualPairs;
    prunePairs(h, lead);
    h->family.meeting = 0;
    h->family.social.next = 0;
  } else if (key == PC_PAIR_STOP) {
    for (int i = 0; i < 2; i++)
      stopPairWith(h, lead, s->pet[i]);
    h->family.social.next = lead->time + 14;
  } else if (key >= PC_GAME && key < PC_PAIR_STOP) {
    if (startPair(h, lead, s->pet[0], s->pet[1], (PairKind)(1 + key - PC_GAME),
                  0) != PAIR_OK)
      return 0;
  } else
    return 0;
  refreshPairPanel(ui, h, lead);
  return 1;
}
