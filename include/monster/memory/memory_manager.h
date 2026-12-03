#pragma once
#include <cstddef>
#include <vector>

namespace monster {
class MemoryManager {
public:
    explicit MemoryManager(std::size_t limit_bytes);
    bool reserve(std::size_t bytes);
    bool release(std::size_t bytes) noexcept;
    void reset() noexcept;
    std::size_t used() const noexcept;
    std::size_t limit() const noexcept;
    std::size_t available() const noexcept;
    std::size_t high_watermark() const noexcept;
private:
    std::size_t limit_bytes_;
    std::size_t used_bytes_ = 0;
    std::size_t high_watermark_bytes_ = 0;
    std::vector<std::vector<unsigned char>> reservations_;
};
}
