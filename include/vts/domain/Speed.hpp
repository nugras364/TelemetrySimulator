#pragma once

#include <cstdint>
#include <variant>

namespace vts::domain {

enum class SpeedError : std::uint8_t { NotFinite, Negative };

// Ground speed in metres per second: finite and >= 0. Negative zero is stored as +0.
class Speed {
public:
    using Result = std::variant<Speed, SpeedError>;

    [[nodiscard]] static Result create(double metresPerSecond);

    [[nodiscard]] double mps() const noexcept { return mps_; }

private:
    explicit Speed(double mps) noexcept : mps_{mps} {}

    double mps_;
};

}  // namespace vts::domain
