#include <gtest/gtest.h>

#include <limits>
#include <variant>

#include "vts/domain/GeoPosition.hpp"

namespace {

using vts::domain::GeoPosition;
using vts::domain::PositionError;

constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr double kInf = std::numeric_limits<double>::infinity();

void expectError(const GeoPosition::Result& result, PositionError expected) {
    ASSERT_TRUE(std::holds_alternative<PositionError>(result));
    EXPECT_EQ(std::get<PositionError>(result), expected);
}

TEST(GeoPosition, KeepsValidValues) {
    // Verifies: FR-002
    const auto result = GeoPosition::create(69.12, -105.06, 12.5);

    ASSERT_TRUE(std::holds_alternative<GeoPosition>(result));
    const auto& position = std::get<GeoPosition>(result);
    EXPECT_DOUBLE_EQ(position.latitudeDeg(), 69.12);
    EXPECT_DOUBLE_EQ(position.longitudeDeg(), -105.06);
    EXPECT_DOUBLE_EQ(position.altitudeM(), 12.5);
}

TEST(GeoPosition, AcceptsExactBoundaries) {
    // Verifies: FR-002
    EXPECT_TRUE(std::holds_alternative<GeoPosition>(GeoPosition::create(90.0, 180.0, 0.0)));
    EXPECT_TRUE(std::holds_alternative<GeoPosition>(GeoPosition::create(-90.0, -180.0, 0.0)));
}

TEST(GeoPosition, RejectsOutOfRangeLatitude) {
    // Verifies: FR-009
    expectError(GeoPosition::create(90.0001, 0.0, 0.0), PositionError::LatitudeOutOfRange);
    expectError(GeoPosition::create(-90.0001, 0.0, 0.0), PositionError::LatitudeOutOfRange);
}

TEST(GeoPosition, RejectsOutOfRangeLongitude) {
    // Verifies: FR-009
    expectError(GeoPosition::create(0.0, 180.0001, 0.0), PositionError::LongitudeOutOfRange);
    expectError(GeoPosition::create(0.0, -180.0001, 0.0), PositionError::LongitudeOutOfRange);
}

TEST(GeoPosition, RejectsNonFiniteValues) {
    // Verifies: FR-009
    expectError(GeoPosition::create(kNaN, 0.0, 0.0), PositionError::NotFinite);
    expectError(GeoPosition::create(0.0, kInf, 0.0), PositionError::NotFinite);
    expectError(GeoPosition::create(0.0, 0.0, kNaN), PositionError::NotFinite);
}

}  // namespace
