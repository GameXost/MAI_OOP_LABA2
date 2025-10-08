#include <gtest/gtest.h>
#include "../include/three.h"
#include <stdexcept>


//по умолчанию
TEST(ThreeConstructorTest, DefaultConstructor) {
    Three a;
    EXPECT_EQ(a.getSize(), 0);
}

// с заполнением
TEST(ThreeConstructorTest, FillConstructor) {
    Three a(5, 2);
    EXPECT_EQ(a.getSize(), 5);
}

// нулевое заполнением 
TEST(ThreeConstructorTest, FillConstructorWithZeros) {
    Three a(5, 0);
    EXPECT_EQ(a.getSize(), 0);
}

//список инициализации
TEST(ThreeConstructorTest, InitializerListConstructor) {
    Three a{1, 0, 2, 1};
    EXPECT_EQ(a.getSize(), 4);
}

//ведущие нули
TEST(ThreeConstructorTest, InitializerListWithLeadingZeros) {
    Three a{1, 2, 0, 0, 0};
    EXPECT_EQ(a.getSize(), 2);
}

//из строки
TEST(ThreeConstructorTest, StringConstructor) {
    Three a("21012");
    EXPECT_EQ(a.getSize(), 5);
}

// из строки с ведущими нулями
TEST(ThreeConstructorTest, StringConstructorWithLeadingZeros) {
    Three a("00012");
    EXPECT_EQ(a.getSize(), 2);
}

//из пустой строки
TEST(ThreeConstructorTest, EmptyStringConstructor) {
    Three a("");
    EXPECT_EQ(a.getSize(), 0);
}

//копирующий конструктор
TEST(ThreeConstructorTest, CopyConstructor) {
    Three a("12021");
    Three b(a);
    EXPECT_EQ(b.getSize(), a.getSize());
    EXPECT_TRUE(a.equal(b));
}

// перемещающий конструктор
TEST(ThreeConstructorTest, MoveConstructor) {
    Three a("12021");
    size_t originalSize = a.getSize();
    Three b(std::move(a));
    EXPECT_EQ(b.getSize(), originalSize);
    EXPECT_EQ(a.getSize(), 0);
}


//исключение при неверной цифре в fill конструкторе
TEST(ThreeConstructorTest, InvalidDigitInFillConstructor) {
    EXPECT_THROW(Three(5, 3), std::invalid_argument);
    EXPECT_THROW(Three(5, 255), std::invalid_argument);
}

//исключение при неверной цифре в списке инициализации
TEST(ThreeConstructorTest, InvalidDigitInInitializerList) {
    EXPECT_THROW(Three({1, 2, 3}), std::invalid_argument);
    EXPECT_THROW(Three({0, 5, 1}), std::invalid_argument);
}

//исключение при неверном символе в строке
TEST(ThreeConstructorTest, InvalidCharInString) {
    EXPECT_THROW(Three("12345"), std::invalid_argument);
    EXPECT_THROW(Three("abc"), std::invalid_argument);
    EXPECT_THROW(Three("12a21"), std::invalid_argument);
}


//сложения
TEST(ThreeArithmeticTest, Addition) {
    Three a("12"); //5
    Three b("21"); //7
	Three sum = a.add(b);
    Three expected("110"); //12
    EXPECT_TRUE(sum.equal(expected));
}

//сложение с переносом
TEST(ThreeArithmeticTest, AdditionWithCarry) {
    Three a("22"); // 8
    Three b("1");  // 1
    Three sum = a.add(b);
    Three expected("100"); // 9
    EXPECT_TRUE(sum.equal(expected));
}

//сложение с нулем
TEST(ThreeArithmeticTest, AdditionWithZero) {
    Three a("121");
    Three b;
    Three sum = a.add(b);
    EXPECT_TRUE(sum.equal(a));
}

//вычитание
TEST(ThreeArithmeticTest, Subtraction) {
    Three a("110"); // 12
    Three b("21");  // 7
    Three diff = a.subtract(b);
    Three expected("12"); //5
    EXPECT_TRUE(diff.equal(expected));
}

//вычитание равных чисел
TEST(ThreeArithmeticTest, SubtractionEqualNumbers) {
    Three a("121");
    Three b("121");
    Three diff = a.subtract(b);
    EXPECT_EQ(diff.getSize(), 0);
}

//вычитание с заимствованием
TEST(ThreeArithmeticTest, SubtractionWithBorrow) {
    Three a("100"); // 9
    Three b("1");   // 1
    Three diff = a.subtract(b);
    Three expected("22"); // 8
    EXPECT_TRUE(diff.equal(expected));
}

//исключение при отрицательном результате
TEST(ThreeArithmeticTest, SubtractionNegativeResult) {
    Three a("10");   // меньше
    Three b("1111"); // больше
    EXPECT_THROW(a.subtract(b), std::domain_error);
}

//копирование
TEST(ThreeArithmeticTest, Copy) {
    Three a("12021");
    Three b = a.copy();
    EXPECT_TRUE(a.equal(b));
    EXPECT_EQ(a.getSize(), b.getSize());
}


//равенство
TEST(ThreeComparisonTest, Equality) {
    Three a("121");
    Three b("121");
    EXPECT_TRUE(a.equal(b));
}

//неравенство
TEST(ThreeComparisonTest, Inequality) {
    Three a("121");
    Three b("122");
    EXPECT_FALSE(a.equal(b));
}

//больше, ответ по размеру
TEST(ThreeComparisonTest, GreaterThanBySize) {
    Three a("1111"); // 4 цифры
    Three b("21");   // 2 цифры
    EXPECT_TRUE(a.greaterThan(b));
    EXPECT_FALSE(b.greaterThan(a));
}

//больше с одинак размером
TEST(ThreeComparisonTest, GreaterThanSameSize) {
    Three a("122");
    Three b("121");
    EXPECT_TRUE(a.greaterThan(b));
    EXPECT_FALSE(b.greaterThan(a));
}

//больше, числа олинкаовы
TEST(ThreeComparisonTest, GreaterThanEqualNumbers) {
    Three a("121");
    Three b("121");
    EXPECT_FALSE(a.greaterThan(b));
}

//меньше по размеру
TEST(ThreeComparisonTest, LessThanBySize) {
    Three a("21");
    Three b("1111");
    EXPECT_TRUE(a.lessThan(b));
    EXPECT_FALSE(b.lessThan(a));
}

// меньше с одинаков размером
TEST(ThreeComparisonTest, LessThanSameSize) {
    Three a("121");
    Three b("122");
    EXPECT_TRUE(a.lessThan(b));
    EXPECT_FALSE(b.lessThan(a));
}

// меньше, одинаковые числа 
TEST(ThreeComparisonTest, LessThanEqualNumbers) {
    Three a("121");
    Three b("121");
    EXPECT_FALSE(a.lessThan(b));
}

// сравнение с нулем
TEST(ThreeComparisonTest, ComparisonWithZero) {
    Three a("121");
    Three zero;
    
    EXPECT_TRUE(a.greaterThan(zero));
    EXPECT_FALSE(a.lessThan(zero));
    EXPECT_FALSE(a.equal(zero));
}


//операции с пустыми объектами
TEST(ThreeEdgeCaseTest, OperationsWithEmpty) {
    Three a;
    Three b;
    
    Three sum = a.add(b);
    EXPECT_EQ(sum.getSize(), 0);
    
    EXPECT_TRUE(a.equal(b));
}

//большое число 
TEST(ThreeEdgeCaseTest, LargeNumber) {
    Three a("222222222222222");
    EXPECT_EQ(a.getSize(), 15);
}

//сложение больших чисел
TEST(ThreeEdgeCaseTest, LargeNumberAddition) {
    Three a("222222");
    Three b("222222");
    Three sum = a.add(b);
    EXPECT_GT(sum.getSize(), 0);
}


int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}