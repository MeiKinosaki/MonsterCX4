#include "monster/memory/memory_manager.h"
#include <algorithm>
#include <iterator>
#include <new>
#include <stdexcept>

namespace monster {
MemoryManager::MemoryManager(std::size_t limit_bytes) : limit_bytes_(limit_bytes) {}

bool MemoryManager::reserve(std::size_t bytes) {
    if (bytes > available()) return false;
    try {
        reservations_.emplace_back(bytes, static_cast<unsigned char>(0));
    } catch (const std::bad_alloc&) {
        return false;
    } catch (const std::length_error&) {
        return false;
    }
    used_bytes_ += bytes;
    high_watermark_bytes_ = std::max(high_watermark_bytes_, used_bytes_);
    return true;
}

bool MemoryManager::release(std::size_t bytes) noexcept {
    const auto it = std::find_if(reservations_.rbegin(), reservations_.rend(),
        [bytes](const auto& block) { return block.size() == bytes; });
    if (it == reservations_.rend()) return false;
    used_bytes_ -= bytes;
    reservations_.erase(std::next(it).base());
    return true;
}

void MemoryManager::reset() noexcept {
    reservations_.clear();
    used_bytes_ = 0;
}
std::size_t MemoryManager::used() const noexcept { return used_bytes_; }
std::size_t MemoryManager::limit() const noexcept { return limit_bytes_; }
std::size_t MemoryManager::available() const noexcept { return limit_bytes_ - used_bytes_; }
std::size_t MemoryManager::high_watermark() const noexcept { return high_watermark_bytes_; }
}
