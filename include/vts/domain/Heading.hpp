#pragma once

#include <cstdint>
#include <variant>

namespace vts::domain {

enum class HeadingError : std::uint8_t { NotFinite, OutOfRange };

// A compass heading that is valid by construction: [0, 360) degrees.
class Heading {
public:
    using Result = std::variant<Heading, HeadingError>;

    [[nodiscard]] static Result create(double degrees);

    [[nodiscard]] double degrees() const noexcept { return degrees_; }

private:
    explicit Heading(double degrees) noexcept : degrees_{degrees} {}

    double degrees_;
};

}  // namespace vts::domain
