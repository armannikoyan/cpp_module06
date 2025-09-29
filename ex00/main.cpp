/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anikoyan <anikoyan@student.42yerevan.am>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 17:34:58 by anikoyan          #+#    #+#             */
/*   Updated: 2025/09/29 21:39:08 by anikoyan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"
#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <cstdlib>

std::string captureOutput(void (*testFunc)())
{
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    testFunc();
    
    std::cout.rdbuf(old);
    return buffer.str();
}

void testCharCases()
{
    std::cout << "=== CHAR TESTS ===" << std::endl;
    
    ScalarConverter::convert("a");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("Z");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("5");
    std::cout << "---" << std::endl;
    
    ScalarConverter::convert(" ");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("!");
    std::cout << "---" << std::endl;
}

void testIntCases()
{
    std::cout << "=== INT TESTS ===" << std::endl;
    
    ScalarConverter::convert("0");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("42");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-42");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("2147483647");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-2147483648");
    std::cout << "---" << std::endl;
    
    ScalarConverter::convert("127");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("128");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-128");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-129");
    std::cout << "---" << std::endl;
}

void testIntOverflowCases() {
    std::cout << "=== INT OVERFLOW TESTS ===" << std::endl;
    
    ScalarConverter::convert("2147483648");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-2147483649");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("9999999999999999999");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-9999999999999999999");
    std::cout << "---" << std::endl;
}

void testFloatCases() {
    std::cout << "=== FLOAT TESTS ===" << std::endl;
    
    ScalarConverter::convert("0.0f");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("42.0f");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-42.5f");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("3.14f");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("123.456f");
    std::cout << "---" << std::endl;
    
    ScalarConverter::convert("100f");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-100f");
    std::cout << "---" << std::endl;
    
    ScalarConverter::convert("340282346638528859811704183484516925440.0f"); // ~FLT_MAX
    std::cout << "---" << std::endl;
}

void testFloatSpecialCases() {
    std::cout << "=== FLOAT SPECIAL TESTS ===" << std::endl;
    
    ScalarConverter::convert("nanf");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("inff");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("+inff");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-inff");
    std::cout << "---" << std::endl;
    
    ScalarConverter::convert("nanf");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("500.0f");
    std::cout << "---" << std::endl;
}

void testDoubleCases() {
    std::cout << "=== DOUBLE TESTS ===" << std::endl;
    
    ScalarConverter::convert("0.0");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("42.0");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-42.5");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("3.14");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("123.456");
    std::cout << "---" << std::endl;
    
    ScalarConverter::convert("1.7976931348623158e+308"); // ~DBL_MAX
    std::cout << "---" << std::endl;
}

void testDoubleSpecialCases() {
    std::cout << "=== DOUBLE SPECIAL TESTS ===" << std::endl;
    
    ScalarConverter::convert("nan");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("inf");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("+inf");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-inf");
    std::cout << "---" << std::endl;
}

void testScientificNotation() {
    std::cout << "=== SCIENTIFIC NOTATION TESTS ===" << std::endl;
    
    ScalarConverter::convert("1e10");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("1e10f");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-2.5e-5");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-2.5e-5f");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("3e8");
    std::cout << "---" << std::endl;
}

void testEdgeCases() {
    std::cout << "=== EDGE CASE TESTS ===" << std::endl;
    
    ScalarConverter::convert("127");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("126");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("128");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-128");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-127");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-129");
    std::cout << "---" << std::endl;
    
    ScalarConverter::convert("0");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("0.0");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("0.0f");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-0.0");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("-0.0f");
    std::cout << "---" << std::endl;
}

void testInvalidCases() {
    std::cout << "=== INVALID CASE TESTS ===" << std::endl;
    
    try {
        ScalarConverter::convert("");
        std::cout << "UNEXPECTED: Empty string should throw" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Expected exception: " << e.what() << std::endl;
    }
    std::cout << "---" << std::endl;
    
    try {
        ScalarConverter::convert("abc");
        std::cout << "UNEXPECTED: Invalid string should throw" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Expected exception: " << e.what() << std::endl;
    }
    std::cout << "---" << std::endl;
    
    try {
        ScalarConverter::convert("123abc");
        std::cout << "UNEXPECTED: Mixed string should throw" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Expected exception: " << e.what() << std::endl;
    }
    std::cout << "---" << std::endl;
    
    try {
        ScalarConverter::convert("12.34.56");
        std::cout << "UNEXPECTED: Multiple dots should throw" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Expected exception: " << e.what() << std::endl;
    }
    std::cout << "---" << std::endl;
    
    try {
        ScalarConverter::convert("12.34f5");
        std::cout << "UNEXPECTED: Characters after f should throw" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Expected exception: " << e.what() << std::endl;
    }
    std::cout << "---" << std::endl;
    
    try {
        ScalarConverter::convert("--123");
        std::cout << "UNEXPECTED: Multiple signs should throw" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Expected exception: " << e.what() << std::endl;
    }
    std::cout << "---" << std::endl;
    
    try {
        ScalarConverter::convert("+");
        std::cout << "UNEXPECTED: Only sign should throw" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Expected exception: " << e.what() << std::endl;
    }
    std::cout << "---" << std::endl;
    
    try {
        ScalarConverter::convert(".");
        std::cout << "UNEXPECTED: Only dot should throw" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Expected exception: " << e.what() << std::endl;
    }
    std::cout << "---" << std::endl;
    
    try {
        ScalarConverter::convert("f");
        std::cout << "UNEXPECTED: Only f should throw" << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Expected exception: " << e.what() << std::endl;
    }
    std::cout << "---" << std::endl;
}

void testPrecisionCases() {
    std::cout << "=== PRECISION TESTS ===" << std::endl;
    
    ScalarConverter::convert("42.0");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("42.00");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("42.0000000000000000000000");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("42.5");
    std::cout << "---" << std::endl;
    ScalarConverter::convert("42.50");
    std::cout << "---" << std::endl;
}

int main() {
    try {
        testCharCases();
        testIntCases();
        testIntOverflowCases();
        testFloatCases();
        testFloatSpecialCases();
        testDoubleCases();
        testDoubleSpecialCases();
        testScientificNotation();
        testEdgeCases();
        testInvalidCases();
        testPrecisionCases();
        
        std::cout << "All tests completed!" << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Unexpected exception: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
