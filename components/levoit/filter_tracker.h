#pragma once
// Pure multi-slot filter math & NVS key mapping (zero ESPHome dependencies).
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace levoit {

static constexpr size_t FILTER_SLOT_COUNT = 5;

struct FilterSlotStats {
  uint32_t filter_seconds{0};   // speed-weighted seconds of wear at rated CADR
  uint32_t runtime_minutes{0};  // fan-on wall minutes for this filter slot
  uint8_t lifetime_months{6};   // configured lifetime in months (1..12)
  uint8_t reserved[3]{0, 0, 0};
};

inline uint64_t calc_filter_capacity_seconds(uint8_t lifetime_months) {
  return static_cast<uint64_t>(lifetime_months) * 30ULL * 24ULL * 3600ULL;
}

inline uint64_t calc_filter_capacity_cadr(uint16_t cadr, uint8_t lifetime_months) {
  return static_cast<uint64_t>(cadr) * 24ULL * 30ULL * static_cast<uint64_t>(lifetime_months);
}

inline uint32_t calc_seconds_from_used_cadr(uint32_t used_cadr, uint16_t cadr) {
  if (cadr == 0)
    return 0;
  const uint64_t secs = (static_cast<uint64_t>(used_cadr) * 3600ULL + static_cast<uint64_t>(cadr) / 2ULL) / static_cast<uint64_t>(cadr);
  return secs > 0xFFFFFFFFULL ? 0xFFFFFFFFU : static_cast<uint32_t>(secs);
}

inline float calc_filter_life_percent(uint32_t filter_seconds, float lifetime_months) {
  if (lifetime_months <= 0.0f)
    return 100.0f;
  const float capacity_seconds = lifetime_months * 30.0f * 24.0f * 3600.0f;
  if (capacity_seconds <= 0.0f)
    return 100.0f;
  float life_left = 100.0f - (static_cast<float>(filter_seconds) / capacity_seconds * 100.0f);
  if (life_left < 0.0f)
    life_left = 0.0f;
  if (life_left > 100.0f)
    life_left = 100.0f;
  return life_left;
}

inline float calc_filter_life_percent_from_cadr(uint32_t used_cadr, uint16_t cadr, uint8_t lifetime_months) {
  const uint64_t cap = calc_filter_capacity_cadr(cadr, lifetime_months);
  if (cap == 0)
    return 100.0f;
  float life_left = 100.0f - (static_cast<float>(used_cadr) / static_cast<float>(cap) * 100.0f);
  if (life_left < 0.0f)
    life_left = 0.0f;
  if (life_left > 100.0f)
    life_left = 100.0f;
  return life_left;
}

inline uint32_t calc_filter_seconds_from_percent(float pct, float lifetime_months) {
  if (lifetime_months <= 0.0f)
    return 0;
  float clamped = std::max(0.0f, std::min(100.0f, pct));
  const double capacity = static_cast<double>(lifetime_months) * 30.0 * 24.0 * 3600.0;
  const double used = capacity * (100.0 - static_cast<double>(clamped)) / 100.0;
  return used <= 0.0 ? 0u : static_cast<uint32_t>(std::llround(used));
}

inline uint32_t calc_used_cadr_from_percent(float pct, uint16_t cadr, uint8_t lifetime_months) {
  const uint64_t cap = calc_filter_capacity_cadr(cadr, lifetime_months);
  float clamped = std::max(0.0f, std::min(100.0f, pct));
  const double used = static_cast<double>(cap) * (100.0 - static_cast<double>(clamped)) / 100.0;
  return used <= 0.0 ? 0u : static_cast<uint32_t>(std::llround(used));
}

inline float calc_runtime_hours(uint32_t runtime_minutes) {
  return std::round((static_cast<float>(runtime_minutes) / 60.0f) * 10.0f) / 10.0f;
}

// Static NVS preference keys per slot (slot 0 preserves the legacy keys).
inline const char *filter_slot_fsec_key(uint8_t slot) {
  static constexpr const char *const KEYS[FILTER_SLOT_COUNT] = {
      "levoit_filter_seconds",
      "levoit_fsec_1",
      "levoit_fsec_2",
      "levoit_fsec_3",
      "levoit_fsec_4",
  };
  return KEYS[slot < FILTER_SLOT_COUNT ? slot : 0];
}

inline const char *filter_slot_frun_key(uint8_t slot) {
  static constexpr const char *const KEYS[FILTER_SLOT_COUNT] = {
      "levoit_runtime",
      "levoit_frun_1",
      "levoit_frun_2",
      "levoit_frun_3",
      "levoit_frun_4",
  };
  return KEYS[slot < FILTER_SLOT_COUNT ? slot : 0];
}

inline const char *filter_slot_fmon_key(uint8_t slot) {
  static constexpr const char *const KEYS[FILTER_SLOT_COUNT] = {
      "levoit_fmon_0",
      "levoit_fmon_1",
      "levoit_fmon_2",
      "levoit_fmon_3",
      "levoit_fmon_4",
  };
  return KEYS[slot < FILTER_SLOT_COUNT ? slot : 0];
}

}  // namespace levoit
