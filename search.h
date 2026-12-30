#pragma once
#include "pet_names.h"
#include <string.h>

static inline int petLetter(int c) {
  if (c >= 'A' && c <= 'Z')
    return c - 'A' + 'a';
  return nameAlnum(c) ? c : 0;
}
// Search ignores spaces, punctuation and case, including in "T. rex".
static inline int petContains(const char *text, const char *query) {
  if (!query[0])
    return 1;
  for (const char *start = text; *start; start++) {
    const char *s = start, *q = query;
    for (;;) {
      while (*q && !petLetter(*q))
        q++;
      if (!*q)
        return 1;
      while (*s && !petLetter(*s))
        s++;
      if (!*s || petLetter(*s) != petLetter(*q))
        break;
      q++;
      s++;
    }
  }
  return 0;
}

static inline void typeSearch(char *query, size_t cap, int c) {
  size_t n = strlen(query);
  if (c == 8) {
    if (n)
      query[n - 1] = 0;
  } else if (n + 1 < cap &&
             (petLetter(c) || (c == ' ' && n && query[n - 1] != ' '))) {
    query[n] = c == ' ' ? c : petLetter(c);
    query[n + 1] = 0;
  }
}

// Find pet names and breeds in either catalog. Keep the keyboard buffer in
// lower case so typed plurals and two-word names work with the same query.
static inline int animalName(const Progress *r, Species id, const char *q) {
  const char *animal = pets[id].animal;
  if ((r->names[id][0] && petContains(r->names[id], q)) ||
      petContains(pets[id].name, q) || petContains(animal, q))
    return 1;
  size_t n = strlen(q);
  if (n >= 3 && n < 32 && q[n - 1] == 's') {
    char singular[32];
    memcpy(singular, q, n);
    singular[n - 1] = 0;
    if (petContains(animal, singular))
      return 1;
    if (n > 4 && q[n - 2] == 'e') {
      singular[n - 2] = 0;
      if (q[n - 3] == 'i')
        singular[n - 3] = 'y';
      if (petContains(animal, singular))
        return 1;
    }
  }
  if (id == PETER &&
      (petContains("ckcs cavaliers", q) || petContains("cavalier spaniel", q)))
    return 1;
  if (isDog(id) && petContains("dogs puppy puppies", q))
    return 1;
  if ((id == MOCHI || id == MISO || id == PIPPA || id == PEPPER ||
       id == LULU) &&
      petContains("cats kittens", q))
    return 1;
  if ((id == MANGO || id == KIKO || id == COCO || id == ATLAS) &&
      petContains("monkeys primates", q))
    return 1;
  if ((id == COCO || id == ATLAS) && petContains("apes", q))
    return 1;
  if ((id == YUKI || id == EMBER || id == SOL || id == NOVA || id == GALE ||
       id == ASTRA) &&
      petContains("mythical creatures", q))
    return 1;
  if ((id == PICKLES || id == TANGO || id == NUGGET || id == HOOT ||
       id == PUDDLE || id == SOL) &&
      petContains("birds", q))
    return 1;
  if ((id == NOODLE || id == ONYX) && petContains("snakes", q))
    return 1;
  if (id == REX && petContains("dinosaurs", q))
    return 1;
  if (id == CLOVER && petContains("rabbits", q))
    return 1;
  if (id == FERN && petContains("deer", q))
    return 1;
  if (id >= NUGGET && id <= PUDDLE && petContains("farm animals", q))
    return 1;

  if ((id == SHELLY || id == REX || serpent(id)) && petContains("reptiles", q))
    return 1;
  if ((id == NOVA || id == ASTRA || id == ZIGGY) &&
      petContains("horse pony", q))
    return 1;
  return 0;
}
