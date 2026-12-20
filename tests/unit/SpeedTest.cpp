#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <variant>

#include "vts/domain/Speed.hpp"

namespace {

using vts::domain::Speed;
using vts::domain::SpeedError;

constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr double kInf = std::numeric_limits<double>::infinity();

void expectError(const Speed::Result& result, SpeedError expected) {
    ASSERT_TRUE(std::holds_alternative<SpeedError>(result));
    EXPECT_EQ(std::get<SpeedError>(result), expected);
}

TEST(Speed, KeepsValidValue) {
    // Verifies: FR-003
    const auto result = Speed::create(4.2);

    ASSERT_TRUE(std::holds_alternative<Speed>(result));
    EXPECT_DOUBLE_EQ(std::get<Speed>(result).mps(), 4.2);
}

TEST(Speed, AcceptsZero) {
    // Verifies: FR-003
    EXPECT_TRUE(std::holds_alternative<Speed>(Speed::create(0.0)));
}

TEST(Speed, RejectsNegative) {
    // Verifies: FR-010
    expectError(Speed::create(-0.001), SpeedError::Negative);
    expectError(Speed::create(-kInf), SpeedError::NotFinite);
}

TEST(Speed, RejectsNonFinite) {
    // Verifies: FR-010
    expectError(Speed::create(kNaN), SpeedError::NotFinite);
    expectError(Speed::create(kInf), SpeedError::NotFinite);
}

TEST(Speed, StoresNegativeZeroAsPositiveZero) {
    // Verifies: FR-003
    const auto result = Speed::create(-0.0);

    ASSERT_TRUE(std::holds_alternative<Speed>(result));
    EXPECT_DOUBLE_EQ(std::get<Speed>(result).mps(), 0.0);
    EXPECT_FALSE(std::signbit(std::get<Speed>(result).mps()));
}

}  // namespace
