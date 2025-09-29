/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anikoyan <anikoyan@student.42yerevan.am>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:44:06 by anikoyan          #+#    #+#             */
/*   Updated: 2025/09/29 21:36:43 by anikoyan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ScalarConverter.hpp"

static bool isSpecialFloat(const std::string& str)
{
    return str == "nanf" || str == "+inff"
      || str == "-inff" || str == "inff";

}
static bool isSpecialDouble(const std::string& str)
{
    return str == "nan" || str == "+inf"
      || str == "-inf" || str == "inf";
}

static void printChar(char c)
{
    if (std::isprint(static_cast<unsigned char>(c)))
        std::cout << "char: '" << c << "'\n";
    else
        std::cout << "char: Non displayable\n";
}

static void printImpossibleChar()
{
    std::cout << "char: impossible\n";
}

static void printInt(int i)
{
    std::cout << "int: " << i << "\n";
}

static void printImpossibleInt()
{
    std::cout << "int: impossible\n";
}

static void printFloat(float f, bool isSpecial = false)
{
    std::cout << "float: ";
    if (isSpecial)
        std::cout << f << "f\n";
    else
    {
        if (f == static_cast<long long>(f))
            std::cout << f << ".0f\n";
        else
            std::cout << f << "f\n";
    }
}

static void printImpossibleFloat()
{
    std::cout << "float: impossible\n";
}

static void printDouble(double d, bool isSpecial = false)
{
    std::cout << "double: ";
    if (isSpecial)
        std::cout << d << "\n";
    else
    {
        if (d == static_cast<long long>(d))
            std::cout << d << ".0\n";
        else
            std::cout << d << "\n";
    }
}

static void printImpossibleDouble()
{
    std::cout << "double: impossible\n";
}

static void convertFromChar(char c)
{
    printChar(c);
    printInt(static_cast<int>(c));
    printFloat(static_cast<float>(c));
    printDouble(static_cast<double>(c));
}

static void convertFromInt(const std::string& number)
{
    char* endptr;
    long l = strtol(number.c_str(), &endptr, 10);
    
    if (*endptr != '\0' || l > std::numeric_limits<int>::max()
        || l < std::numeric_limits<int>::min())
    {
        printImpossibleChar();
        printImpossibleInt();
        printImpossibleFloat();
        printImpossibleDouble();

        return;
    }
    
    int i = static_cast<int>(l);
    
    if (i < std::numeric_limits<char>::min()
        || i > std::numeric_limits<char>::max())
        printImpossibleChar();
    else
        printChar(static_cast<char>(i));
    
    printInt(i);
    printFloat(static_cast<float>(i));
    printDouble(static_cast<double>(i));
}

static void convertFromFloat(const std::string& number)
{
    std::string cleanNumber = number;
    if (cleanNumber.size() > 0 && cleanNumber[cleanNumber.size() - 1] == 'f')
        cleanNumber = cleanNumber.substr(0, cleanNumber.size() - 1);
    
    char* endptr;
    double d = strtod(cleanNumber.c_str(), &endptr);
    
    if (*endptr != '\0')
        throw std::invalid_argument("Invalid float: " + number);
    
    float f = static_cast<float>(d);
    
    bool isSpecial = isSpecialFloat(number);
    
    if (isSpecial || f != f || f < std::numeric_limits<char>::min()
        || f > std::numeric_limits<char>::max())
        printImpossibleChar();
    else {
        char c = static_cast<char>(f);
        if (std::isprint(static_cast<unsigned char>(c)))
            std::cout << "char: '" << c << "'\n";
        else
            std::cout << "char: Non displayable\n";
    }
    
    if (isSpecial || f != f || f < std::numeric_limits<int>::min()
        || f > std::numeric_limits<int>::max())
        printImpossibleInt();
    else
        printInt(static_cast<int>(f));
    
    printFloat(f, isSpecial);
    printDouble(static_cast<double>(f), isSpecial);
}

static void convertFromDouble(const std::string& number)
{
    char* endptr;
    double d = strtod(number.c_str(), &endptr);
    
    if (*endptr != '\0')
        throw std::invalid_argument("Invalid double: " + number);
    
    bool isSpecial = isSpecialDouble(number);
    
    if (isSpecial || d != d || d < std::numeric_limits<char>::min()
        || d > std::numeric_limits<char>::max())
        printImpossibleChar();
    else
    {
        char c = static_cast<char>(d);
        if (std::isprint(static_cast<unsigned char>(c)))
            std::cout << "char: '" << c << "'\n";
        else
            std::cout << "char: Non displayable\n";
    }
    
    if (isSpecial || d != d || d < std::numeric_limits<int>::min()
        || d > std::numeric_limits<int>::max())
        printImpossibleInt();
    else
        printInt(static_cast<int>(d));
    
    if (isSpecial || d != d || 
        (d >= -std::numeric_limits<float>::max()
         && d <= std::numeric_limits<float>::max()))
        printFloat(static_cast<float>(d), isSpecial);
    else
        printImpossibleFloat();
    
    printDouble(d, isSpecial);
}

static Type detectType(const std::string& number)
{
  if (isSpecialFloat(number))
    return FLOAT;
  else if (isSpecialDouble(number))
    return DOUBLE;

  if (number.length() == 1 && std::isprint(number[0])
      && !std::isdigit(number[0]))
    return CHAR;

  if (number[number.size() - 1] == 'f' || number[number.size() - 1] == 'F')
  {
    std::string withoutF = number.substr(0, number.size() - 1);
    char* endptr;
    strtod(withoutF.c_str(), &endptr);
    if (*endptr == '\0')
      return FLOAT;
  }

  bool hasDot = false;
  bool hasDigit = false;
  bool hasExponent = false;
  bool exponentNeedsDigit = false;

  for (size_t i = 0; i < number.size(); ++i)
  {
    char c = number[i];

    if (std::isdigit(c))
    {
      hasDigit = true;
      exponentNeedsDigit = false;
    }
    else if (c == '.' && !hasDot && !hasExponent)
      hasDot = true;
    else if ((c == 'e' || c == 'E') && !hasExponent && hasDigit)
    {
      hasExponent = true;
      exponentNeedsDigit = true;
    }
    else if ((c == '+' || c == '-') && (i == 0 || number[i-1] == 'e' || number[i-1] == 'E'))
      continue;
    else
      throw std::invalid_argument("Invalid argument: " + number);
  }

  if (exponentNeedsDigit)
    throw std::invalid_argument("Invalid argument: " + number);

  if (hasDot || hasExponent)
    return DOUBLE;

  if (hasDigit)
    return INT;

  throw std::invalid_argument("Invalid argument: " + number);
}

void ScalarConverter::convert(const std::string& number)
{
  if (number.empty())
    throw std::invalid_argument("Empty string");

  Type type = detectType(number);

  switch (type)
  {
    case CHAR:
      convertFromChar(number[0]);
      break;
    case INT:
      convertFromInt(number);
      break;
    case FLOAT:
      convertFromFloat(number);
      break;
    case DOUBLE:
      convertFromDouble(number);
      break;
  }
}
