// Host test. From Firmware run
// c++ -std=c++17 tools/test_movingline.cpp -o /tmp/test_movingline && /tmp/test_movingline
#include <cassert>
#include <cstring>
#include "../src/movingline.cpp"

static int duration;
static bool enabled;
int cfgCardSweepSteps(int) { return duration; }
bool cfgCardMovingLine(int) { return enabled; }

int main() {
  movingLineBox(246, 473, 433, 475);
  for (duration = 1; duration <= LINE_SWEEP_STEPS; ++duration) {
    enabled = false;
    movingLineFrame(false);
    assert(!movingLineActive());
    enabled = true;
    const int fields = duration * 25;
    for (int i = 0; i < fields; ++i) {
      movingLineFrame(false);
      for (int parity = 0; parity < 2; ++parity) {
        const int time = 2 * i + parity;
        const int position = time < fields ? time : 2 * fields - 1 - time;
        assert(drawFp[parity] == 246 * 16 +
               (223 * 16 * position + (fields - 1) / 2) / (fields - 1));
      }
    }
    assert(phase == 0);
  }

  // The odd period must also wrap between the two fields of a frame.
  duration = 4;
  int offset = 588;
  const uint8_t pulse[] = {73, 182, 235, 182, 73};
  for (int field = 0; field < 442; ++field) {
    if (!(field & 1)) movingLineFrame(true);
    const int centre = 469 - (offset - 500) / 2;
    uint8_t row[2 * SCREEN_W];
    memset(row, 16, sizeof(row));
    movingLineDrawRow(row, 440 + (field & 1));
    for (int x = 0; x < SCREEN_W; ++x) {
      int index = x - centre + 2;
      assert(row[2 * x] == 16);
      assert(row[2 * x + 1] == (index >= 0 && index < 5 ? pulse[index] : 16));
    }
    offset = offset == 940 ? 500 : offset + 2;
  }
  assert(offset == 588);
  movingLineFrame(false);
  assert(drawFp[0] == 246 * 16);
}
