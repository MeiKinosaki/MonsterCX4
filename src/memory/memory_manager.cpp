#include "monster/memory/memory_manager.h"
#include <new>

namespace monster {
MemoryManager::MemoryManager(std::size_t limit_bytes) : limit_bytes_(limit_bytes) {}

bool MemoryManager::reserve(std::size_t bytes) {
    if (bytes > limit_bytes_ - used_bytes_) return false;
    try {
        reservations_.emplace_back(bytes);
    } catch (const std::bad_alloc&) {
        return false;
    }
    used_bytes_ += bytes;
    return true;
}
void MemoryManager::reset() noexcept {
    reservations_.clear();
    used_bytes_ = 0;
}
std::size_t MemoryManager::used() const noexcept { return used_bytes_; }
std::size_t MemoryManager::limit() const noexcept { return limit_bytes_; }
}
