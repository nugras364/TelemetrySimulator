#include "vts/domain/Speed.hpp"

#include <cmath>

namespace vts::domain {

Speed::Result Speed::create(double metresPerSecond) {
    if (!std::isfinite(metresPerSecond)) {
        return SpeedError::NotFinite;
    }
    if (metresPerSecond < 0.0) {
        return SpeedError::Negative;
    }
    return Speed{metresPerSecond == 0.0 ? 0.0 : metresPerSecond};
}

}  // namespace vts::domain
