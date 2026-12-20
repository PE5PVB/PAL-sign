#include "movingline.h"

#include "gfx.h"
#include "settings.h"

// Full white plus a blended sample at each edge; 4 at 13.5 MHz is 296 ns.
static const int LINE_W = 4;

static bool inUse = false;
static bool paused = false;
static int bx0, bx1, by0, by1;  // the declared box, [x0,x1) x [y0,y1)
static int phase = 0;           // counts fields, so +2 per picture

// What movingLineDrawRow() reads, refreshed once per picture in
// movingLineFrame(): stripe position per field, in 1/16 sample.
static bool drawOn = false;
static int drawFp[2];

void movingLineBox(int x0, int x1, int y0, int y1) {
  inUse = true;
  bx0 = x0;
  bx1 = x1;
  by0 = y0;
  by1 = y1;
}

void movingLineClearInUse() {
  inUse = false;
  drawOn = false;
}

bool movingLineInUse() { return inUse; }

void movingLineGetBox(int *x0, int *x1, int *y0, int *y1) {
  *x0 = bx0;
  *x1 = bx1;
  *y0 = by0;
  *y1 = by1;
}

void movingLinePause(bool v) { paused = v; }

bool movingLineActive() { return drawOn && !paused; }

// PT8633 V63 RAMADRDA increments the read offset by two words per
// MOVEBIT edge (one luma sample per field). 500..940 inclusive gives
// 221 fields. The initial offset after reset is 588.
static const int PTV_FIELDS = 221;
static bool ptvPulse = false;
static int ptvPhase = 0;
static int ptvX[2];

void movingLineFrame(bool ptv) {
  if (!inUse || paused || !cfgCardMovingLine(-1)) {
    drawOn = false;
    phase = 0;
    ptvPulse = false;
    return;
  }
  if (ptv) {
    if (!ptvPulse) ptvPhase = (588 - 500) / 2;
    ptvPulse = true;
    // Centre the original path on the full G00 black plateau.
    const int right = (bx0 + bx1 - 1) / 2 + PTV_FIELDS / 2;
    for (int fld = 0; fld < 2; ++fld) {
      ptvX[fld] = right - ptvPhase;
      if (++ptvPhase == PTV_FIELDS) ptvPhase = 0;
    }
    phase = 0;
    drawOn = true;
    return;
  }
  ptvPulse = false;
  int travelFp = ((bx1 - LINE_W) - bx0) * 16;
  if (travelFp < 0) travelFp = 0;
  // PAL has 50 fields/s. Each duration step adds 25 fields per leg.
  const int sweepFields = 25 * cfgCardSweepSteps(-1);
  const int periodFields = 2 * sweepFields;
  const int steps = sweepFields - 1;
  for (int fld = 0; fld < 2; fld++) {
    // Fold the field count into a triangle: up one leg, mirrored down
    // the other.
    const int ph = (phase + fld) % periodFields;
    const int f = (ph < sweepFields) ? ph : (periodFields - 1) - ph;
    drawFp[fld] = bx0 * 16 + (travelFp * f + steps / 2) / steps;
  }
  drawOn = true;
  phase = (phase + 2) % periodFields;
}

// Pulls luma towards peak white by cov16/16, never down; luma only,
// which is why the box needs neutral chroma.
static inline void lumaTowardsWhite(uint8_t *base, int x, int cov16) {
  if (x < 0 || x >= SCREEN_W || cov16 <= 0) return;
  const int idx = (x >> 1) * 4 + ((x & 1) ? 3 : 1);
  const int d = 235 - base[idx];
  if (d <= 0) return;
  base[idx] = (uint8_t)(base[idx] + (d * cov16) / 16);
}

void movingLineDrawRow(uint8_t *base, int y) {
  if (!drawOn || paused || y < by0 || y >= by1) return;
  if (ptvPulse) {
    // PT8633 00206635.BIN, pulse page at 0xB000. Rounded from
    // 10-bit luma 293, 726, 940, 726, 293. Preserve brighter text.
    static const uint8_t pulse[] = {73, 182, 235, 182, 73};
    const int top = (by0 + by1 - 38) / 2;  // 19 lines in each field
    if (y < top || y >= top + 38) return;
    const int left = ptvX[y & 1] - 2;
    for (int i = 0; i < 5; ++i) {
      const int x = left + i;
      if (x < bx0 || x >= bx1 || x < 0 || x >= SCREEN_W) continue;
      uint8_t &luma = base[2 * x + 1];
      if (luma < pulse[i]) luma = pulse[i];
    }
    return;
  }
  // The two edge samples take luma in proportion to how much of them
  // the pulse covers, so a 1/16 sample step reads as smooth motion.
  const int fp = drawFp[y & 1];
  const int ix = fp >> 4;
  const int frac = fp & 15;
  lumaTowardsWhite(base, ix, 16 - frac);
  for (int i = 1; i < LINE_W; i++) lumaTowardsWhite(base, ix + i, 16);
  lumaTowardsWhite(base, ix + LINE_W, frac);
}
