#include "gym_native.h"

namespace esphome::gym_native {
bool GymNative::media_wanted(uint32_t context, const std::string &route) {
  if (context != context_.load() || media_paused_.load()) return false;
  lock_request();
  const bool wanted = wanted_command_.empty() &&
      (route == wanted_media_ || route == wanted_prefetch_);
  unlock_request();
  return wanted;
}

void GymNative::media_worker() {
  constexpr uint32_t retry_after[] = {2000, 5000, 15000};
  uint32_t context = 0, media = 0, attempted_at = 0;
  unsigned failures = 0;
  bool delivered = false, attempted_prefetch = false;
  // Worker-owned snapshots: retain capacity, never hold the request lock over I/O.
  std::string selected, prefetch;
  for (;;) {
    lock_request();
    if (context != context_.load() || media != media_generation_.load()) {
      context = context_.load();
      media = media_generation_.load();
      selected = wanted_media_;
      prefetch = wanted_prefetch_;
      failures = 0;
      delivered = false;
      attempted_prefetch = false;
    }
    const bool busy = pending_media_ready_ || !wanted_command_.empty();
    unlock_request();

    const bool foreground = !delivered && !selected.empty();
    const auto &route = foreground ? selected : prefetch;
    const uint32_t elapsed = millis() - attempted_at;
    const bool due = foreground ? (!failures || elapsed >= retry_after[failures - 1])
                                : (!attempted_prefetch || elapsed >= 30000);
    if (busy || !due || route.empty() || media_paused_.load() ||
        !wifi::global_wifi_component->is_connected()) {
      vTaskDelay(pdMS_TO_TICKS(20));
      continue;
    }

    SharedMedia binary = cache_.find(route);
    bool ok = bool(binary);
    if (ok && foreground)
      ++cache_hits_;
    if (!ok) {
      if (route.compare(0, 11, "/packed-hq/") == 0) {
        cache_.discard_unused();
        cache_bytes_ = cache_.bytes();
      }
      if (foreground)
        ++media_downloads_;
      else
        ++prefetch_downloads_;
      auto download = std::make_shared<MediaBuffer>();
      std::string body;
      ok = get(route, body, MediaBuffer::MAX_BYTES, context, media, download.get());
      last_wire_bytes_ = ok ? download->size() : 0;
      ok = ok && unpack_media(*download);
      if (ok) {
        binary = std::move(download);
        cache_.put(route, binary);
        cache_bytes_ = cache_.bytes();
      }
    }

    lock_request();
    if (context == context_.load() && !media_paused_.load() && wanted_command_.empty()) {
      attempted_at = millis();
      const bool same = media == media_generation_.load();
      if (same && !foreground) {
        attempted_prefetch = true;
        prefetch_ready_ = ok;
      }
      // Adopt a successful prefetch on tap, but never transplant an old error.
      const bool adopted = !same && !foreground && ok && route == wanted_media_;
      if ((adopted || (same && foreground)) && route == wanted_media_ && !pending_media_ready_) {
        const bool retry = !ok && route.rfind("/packed/still/", 0) == 0 &&
                           failures < sizeof(retry_after) / sizeof(retry_after[0]);
        if (retry) {
          ++failures;
        } else {
          pending_binary_ = std::move(binary);
          pending_media_route_ = route;
          pending_media_context_ = context;
          pending_media_generation_ = media_generation_.load();
          pending_media_ready_ = true;
          delivered = true;
          if (adopted) {
            media = pending_media_generation_;
            selected = wanted_media_;
            prefetch = wanted_prefetch_;
            attempted_prefetch = false;
          }
        }
      }
    }
    unlock_request();
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

}  // namespace esphome::gym_native
