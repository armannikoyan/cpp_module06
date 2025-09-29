/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ScalarConverter.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anikoyan <anikoyan@student.42yerevan.am>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 14:41:34 by anikoyan          #+#    #+#             */
/*   Updated: 2025/09/29 17:23:26 by anikoyan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>
#include <iostream>
#include <limits>
#include <cctype>
#include <cstdlib>

class ScalarConverter
{
  private:
    ScalarConverter();
    ~ScalarConverter();
    ScalarConverter(const ScalarConverter& other);
    const ScalarConverter& operator=(const ScalarConverter& other);

  public:
    static void convert(const std::string& number);
};

enum Type
{
  CHAR,
  INT,
  FLOAT,
  DOUBLE
};
