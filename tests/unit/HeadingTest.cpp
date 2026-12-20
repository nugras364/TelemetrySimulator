#include <gtest/gtest.h>

#include <cmath>
#include <limits>
#include <variant>

#include "vts/domain/Heading.hpp"

namespace {

using vts::domain::Heading;
using vts::domain::HeadingError;

constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
constexpr double kInf = std::numeric_limits<double>::infinity();

void expectError(const Heading::Result& result, HeadingError expected) {
    ASSERT_TRUE(std::holds_alternative<HeadingError>(result));
    EXPECT_EQ(std::get<HeadingError>(result), expected);
}

TEST(Heading, KeepsValidValue) {
    const auto result = Heading::create(180.5);

    ASSERT_TRUE(std::holds_alternative<Heading>(result));
    EXPECT_DOUBLE_EQ(std::get<Heading>(result).degrees(), 180.5);
}

TEST(Heading, AcceptsBoundaries) {
    EXPECT_TRUE(std::holds_alternative<Heading>(Heading::create(0.0)));
    EXPECT_TRUE(std::holds_alternative<Heading>(Heading::create(359.999)));
    EXPECT_TRUE(std::holds_alternative<Heading>(Heading::create(std::nextafter(360.0, 0.0))));
}

TEST(Heading, RejectsOutOfRangeValues) {
    expectError(Heading::create(360.0), HeadingError::OutOfRange);
    expectError(Heading::create(-0.001), HeadingError::OutOfRange);
}

TEST(Heading, RejectsNonFiniteValues) {
    expectError(Heading::create(kNaN), HeadingError::NotFinite);
    expectError(Heading::create(kInf), HeadingError::NotFinite);
    expectError(Heading::create(-kInf), HeadingError::NotFinite);
}

TEST(Heading, StoresNegativeZeroAsPositiveZero) {
    const auto result = Heading::create(-0.0);

    ASSERT_TRUE(std::holds_alternative<Heading>(result));
    EXPECT_FALSE(std::signbit(std::get<Heading>(result).degrees()));
}

}  // namespace
