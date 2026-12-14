#pragma once

#include <cstdint>
#include <variant>

namespace vts::domain {

enum class PositionError : std::uint8_t { NotFinite, LatitudeOutOfRange, LongitudeOutOfRange };

// A position that is valid by construction: there is no way to obtain a
// GeoPosition holding an out-of-range or non-finite value.
class GeoPosition {
public:
    using Result = std::variant<GeoPosition, PositionError>;

    [[nodiscard]] static Result create(double latitudeDeg, double longitudeDeg, double altitudeM);

    [[nodiscard]] double latitudeDeg() const noexcept { return latitudeDeg_; }
    [[nodiscard]] double longitudeDeg() const noexcept { return longitudeDeg_; }
    [[nodiscard]] double altitudeM() const noexcept { return altitudeM_; }

private:
    GeoPosition(double latitudeDeg, double longitudeDeg, double altitudeM) noexcept
        : latitudeDeg_{latitudeDeg}, longitudeDeg_{longitudeDeg}, altitudeM_{altitudeM} {}

    double latitudeDeg_;
    double longitudeDeg_;
    double altitudeM_;
};

}  // namespace vts::domain
