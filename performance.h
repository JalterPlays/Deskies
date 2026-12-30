#pragma once
#include "preferences.h"

// All times below are milliseconds. The timer is a wake-up request, not a
// step size. Motion and care still use elapsed time and small physics steps.
static const int targetFPS[PERFORMANCE_COUNT] = {30, 15, 60};
typedef struct {
  int desktop, room, panel; // Visible surfaces, after checking for coverage.
  int indoors, activeUI, planning, dragging, travelling, tracking;
  int resting;
} FrameNeeds;
typedef struct {
  unsigned timer, room, panel, scan, guestBudget;
  int covered, skipDesktop, skipRoom, skipPanel;
} FramePlan;

static inline FramePlan planFrames(Performance mode, FrameNeeds n) {
  int saver = mode == PERF_SAVER, smooth = mode == PERF_SMOOTH;
  unsigned frame = 1000 / targetFPS[mode];
  FramePlan plan = {.timer = frame,
                    .room = n.indoors ? (saver ? 64 : 30)
                                      : (saver    ? 240
                                         : smooth ? 80
                                                  : 145),
                    .panel = n.activeUI || smooth ? 40
                             : saver              ? 140
                                                  : 80,
                    .scan = n.tracking ? 64
                            : smooth   ? 65
                            : saver    ? 215
                                       : 120,
                    .guestBudget = saver    ? 2
                                   : smooth ? 6
                                            : 4};
  if (n.travelling || n.dragging) {
    // React to a real drag or crossing without making the rest of a
    // session pay for a high-frequency timer.
    plan.timer = saver ? 32 : 16;
    plan.room = 30;
    return plan;
  }
  if (n.planning) {
    plan.room = saver ? 64 : 30;
    plan.timer = plan.room;
  }
  // Keep controls and care current even when the artwork cannot be seen.
  plan.skipDesktop = !n.desktop && !n.indoors;
  plan.skipRoom = !n.room && !n.planning;
  plan.skipPanel = !n.panel;
  if (!n.panel)
    plan.panel = 240;
  if (!n.room)
    plan.room = 300;
  if (!n.desktop && !n.room && !n.panel) {
    plan.timer = saver ? 180 : 125;
    plan.scan = n.tracking ? 350 : 650;
    plan.covered = 1;
  } else if (!n.desktop && !(n.room && (n.indoors || n.planning))) {
    // A panel or empty room is the only visible animation.
    plan.timer = n.panel ? plan.panel : plan.room;
    if (plan.timer > 125)
      plan.timer = 125;
    plan.scan = 250;
  } else if (n.resting && !n.planning && !n.activeUI) {
    plan.timer = saver ? 100 : smooth ? 40 : 65;
  }
  return plan;
}

enum { STEP_MS = 8, MAX_FRAME_MS = 250 };
static inline unsigned physicsSteps(unsigned *carry, unsigned elapsed) {
  // Retain fractions between paints. In one second a sleeping pet, a
  // 15 FPS pet and a 60 FPS pet all receive the same 125 motion ticks.
  *carry += elapsed > MAX_FRAME_MS ? MAX_FRAME_MS : elapsed;
  unsigned steps = *carry / STEP_MS;
  *carry %= STEP_MS;
  return steps;
}

// Nearest-neighbor pixel triples are the normal desktop size. Expand one
// original row at a time, avoiding two divisions per destination pixel.
// Travel can switch size every frame. Use the exact mapping for that case.
static inline void scaleTile(uint32_t *out, int stride, int size,
                             const uint32_t src[48][48], int inset) {
  int width = 48 - inset * 2;
  if (size == 3 * width) {
    for (int y = 0; y < width; y++) {
      uint32_t *line = out + 3 * y * stride;
      for (int x = 0; x < width; x++)
        line[3 * x] = line[3 * x + 1] = line[3 * x + 2] =
            src[y + inset][x + inset];
      memcpy(line + stride, line, size * sizeof *out);
      memcpy(line + 2 * stride, line, size * sizeof *out);
    }
    return;
  }
  for (int y = 0; y < size; y++) {
    const uint32_t *line = src[inset + y * width / size];
    for (int x = 0; x < size; x++)
      out[y * stride + x] = line[inset + x * width / size];
  }
}
static inline void scaleSprite(uint32_t *out, int stride, int size,
                               const uint32_t src[48][48]) {
  scaleTile(out, stride, size, src, 0);
}
