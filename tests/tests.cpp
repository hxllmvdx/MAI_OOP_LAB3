#include "../include/SquareAndRectangle.h"
#include "../include/Triangle.h"
#include <gtest/gtest.h>
#include <sstream>

TEST(PointTests, TestConstructors) {
    Point a;
    Point b(1.5, 2.5);
    Point c = b;

    ASSERT_DOUBLE_EQ(a.x, 0.0);
    ASSERT_DOUBLE_EQ(a.y, 0.0);
    ASSERT_DOUBLE_EQ(b.x, 1.5);
    ASSERT_DOUBLE_EQ(b.y, 2.5);
    ASSERT_DOUBLE_EQ(c.x, 1.5);
    ASSERT_DOUBLE_EQ(c.y, 2.5);

    Point d = std::move(c);

    ASSERT_DOUBLE_EQ(c.x, 0.0);
    ASSERT_DOUBLE_EQ(c.y, 0.0);
    ASSERT_DOUBLE_EQ(d.x, 1.5);
    ASSERT_DOUBLE_EQ(d.y, 2.5);
}

TEST(PointTests, TestOperators) {
    Point a(1.11, 2.22);
    Point b = a;
    Point c(1.23, 1.23);

    ASSERT_EQ(a == b, true);
    ASSERT_EQ(a == c, false);
    ASSERT_EQ(a != b, false);
    ASSERT_EQ(a != c, true);
}

template<typename T>
class FigureTest : public ::testing::Test {
};


using Figures = ::testing::Types<Triangle, SqAndRec>;
TYPED_TEST_SUITE(FigureTest, Figures);

TYPED_TEST(FigureTest, TestDoubleConversion) {
    double area;
    std::istringstream input;
    TypeParam fig;

    if constexpr (std::is_same_v<TypeParam, Triangle>) {
        input.str("0 0 1 0 0");
        area = 0.4330127018922193;
    } else if constexpr (std::is_same_v<TypeParam, SqAndRec>) {
        input.str("0 0 1 1 90 1");
        area = 1.0;
    }

    input >> fig;
    EXPECT_DOUBLE_EQ(static_cast<double>(fig), area);
}

TYPED_TEST(FigureTest, TestGettingCenter) {
    Point center;
    std::istringstream input;
    TypeParam fig;

    if constexpr (std::is_same_v<TypeParam, Triangle>) {
        input.str("0 0 1 0 0");
        center = Point(0.5, 0.288675);
    } else if constexpr (std::is_same_v<TypeParam, SqAndRec>) {
        input.str("0 0 1 1 90 1");
        center = Point(0.5, 0.5);
    }

    input >> fig;

    EXPECT_EQ(fig.get_center() == center, true);
}

TYPED_TEST(FigureTest, TestCopyConstructors) {
    std::istringstream input;
    TypeParam fig1;
    TypeParam fig2;

    if constexpr (std::is_same_v<TypeParam, Triangle>) {
        input.str("0 0 1 0 0");
        input >> fig1;
        fig2 = fig1;
    } else if constexpr (std::is_same_v<TypeParam, SqAndRec>) {
        input.str("0 0 1 1 90 1");
        input >> fig1;
        fig2 = fig1;
    }

    EXPECT_EQ(fig1 == fig2, true);
}

TYPED_TEST(FigureTest, TestMoveConstructors) {
    std::istringstream input;
    TypeParam fig1, fig2;

    if constexpr (std::is_same_v<TypeParam, Triangle>) {
        input.str("0 0 1 0 0");
        input >> fig1;
        fig2 = std::move(fig1);
    } else if constexpr (std::is_same_v<TypeParam, SqAndRec>) {
        input.str("0 0 1 1 90 1");
        input >> fig1;
        fig2 = std::move(fig1);
    }

    EXPECT_NO_THROW(fig2.get_center());
}

TYPED_TEST(FigureTest, TestEqualsOperator) {
    TypeParam fig1, fig2;
    std::istringstream input1, input2;

    if constexpr (std::is_same_v<TypeParam, Triangle>) {
        input1.str("0 0 1 0 0");
        input2.str("0 0 1 0 0");
        input1 >> fig1;
        input2 >> fig2;
    } else if constexpr (std::is_same_v<TypeParam, SqAndRec>) {
        input1.str("0 0 1 1 90 1");
        input2.str("0 0 1 1 90 1");
        input1 >> fig1;
        input2 >> fig2;
    }

    EXPECT_EQ(fig1 == fig2, true);
}

TEST(IOStreamTest, IOStreamTest)
{
    Triangle t;
    std::istringstream input("0 0 1 0 0");
    input >> t;

    std::ostringstream output;
    output << t;

    EXPECT_FALSE(output.str().empty());
    EXPECT_GT(output.str().length(), 10);
}