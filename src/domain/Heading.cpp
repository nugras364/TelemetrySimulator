#include "vts/domain/Heading.hpp"

#include <cmath>

namespace vts::domain {
namespace {

constexpr double kMinHeadingDeg = 0.0;
constexpr double kMaxHeadingDegExclusive = 360.0;

}  // namespace

Heading::Result Heading::create(double degrees) {
    // Finiteness comes first so NaN cannot bypass range comparisons.
    if (!std::isfinite(degrees)) {
        return HeadingError::NotFinite;
    }
    if (degrees < kMinHeadingDeg || degrees >= kMaxHeadingDegExclusive) {
        return HeadingError::OutOfRange;
    }
    // -0.0 passes the range check; store +0.0 so it never prints as "-0".
    return Heading{degrees == 0.0 ? 0.0 : degrees};
}

}  // namespace vts::domain
