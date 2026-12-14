#include "vts/domain/GeoPosition.hpp"

#include <cmath>

namespace vts::domain {
namespace {

constexpr double kMaxLatitudeDeg = 90.0;
constexpr double kMaxLongitudeDeg = 180.0;

}  // namespace

GeoPosition::Result GeoPosition::create(double latitudeDeg, double longitudeDeg, double altitudeM) {
    // Finiteness comes first: every comparison with NaN is false, so a range
    // check alone would let NaN through.
    if (!std::isfinite(latitudeDeg) || !std::isfinite(longitudeDeg) || !std::isfinite(altitudeM)) {
        return PositionError::NotFinite;
    }
    if (std::abs(latitudeDeg) > kMaxLatitudeDeg) {
        return PositionError::LatitudeOutOfRange;
    }
    if (std::abs(longitudeDeg) > kMaxLongitudeDeg) {
        return PositionError::LongitudeOutOfRange;
    }
    return GeoPosition{latitudeDeg, longitudeDeg, altitudeM};
}

}  // namespace vts::domain
