#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstdio>

#include "../filter_tracker.h"

using namespace levoit;

static bool near_f(float a, float b, float eps = 0.05f) {
  return std::fabs(a - b) <= eps;
}

int main() {
  // Fresh slot = 100%, 0.0 h
  FilterSlotStats s0;
  assert(near_f(calc_filter_life_percent(s0.filter_seconds, s0.lifetime_months), 100.0f));
  assert(near_f(calc_runtime_hours(s0.runtime_minutes), 0.0f));

  // Core 300S (214 m³/h, 6 months = 924,480 m³) at 50% -> 50.0%
  assert(calc_filter_capacity_cadr(214, 6) == 924480ULL);
  assert(near_f(calc_filter_life_percent_from_cadr(462240, 214, 6), 50.0f));

  // Percentage round-trip & clamping
  for (float pct : {0.0f, 25.0f, 62.0f, 100.0f}) {
    uint32_t sec = calc_filter_seconds_from_percent(pct, 6.0f);
    assert(near_f(calc_filter_life_percent(sec, 6.0f), pct, 0.01f));
    uint32_t cadr_used = calc_used_cadr_from_percent(pct, 214, 6);
    assert(near_f(calc_filter_life_percent_from_cadr(cadr_used, 214, 6), pct, 0.01f));
  }
  assert(calc_filter_seconds_from_percent(150.0f, 6.0f) == 0);
  assert(calc_filter_seconds_from_percent(-10.0f, 6.0f) == calc_filter_capacity_seconds(6));

  // Runtime hours rounding
  assert(near_f(calc_runtime_hours(90), 1.5f, 0.01f));

  // Independent multi-slot state simulation + scoped reset
  FilterSlotStats slots[FILTER_SLOT_COUNT];
  slots[0].filter_seconds = calc_filter_seconds_from_percent(40.0f, 6.0f);
  slots[0].runtime_minutes = 120;
  slots[1].filter_seconds = calc_filter_seconds_from_percent(80.0f, 6.0f);
  slots[1].runtime_minutes = 30;
  assert(near_f(calc_filter_life_percent(slots[0].filter_seconds, 6.0f), 40.0f));
  assert(near_f(calc_filter_life_percent(slots[1].filter_seconds, 6.0f), 80.0f));
  slots[0] = FilterSlotStats{};
  assert(near_f(calc_filter_life_percent(slots[0].filter_seconds, 6.0f), 100.0f));
  assert(near_f(calc_filter_life_percent(slots[1].filter_seconds, 6.0f), 80.0f));

  std::printf("test_filter_tracker: ALL CHECKS PASSED\n");
  return 0;
}
