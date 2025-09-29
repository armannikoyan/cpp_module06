/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Serializer.hpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anikoyan <anikoyan@student.42yerevan.am>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 21:43:48 by anikoyan          #+#    #+#             */
/*   Updated: 2025/09/29 22:04:55 by anikoyan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <stdint.h>
#include <string>
#include <iostream>

class Data {
private:
    int id;
    std::string name;
    double value;
    
public:
    Data();
    Data(int id, const std::string& name, double value);
    Data(const Data& other);
    Data& operator=(const Data& other);
    ~Data();

    int getId() const;
    const std::string& getName() const;
    double getValue() const;

    void setId(int id);
    void setName(const std::string& name);
    void setValue(double value);

    bool operator==(const Data& other) const;

};

std::ostream& operator<<(std::ostream& os, const Data& data);

class Serializer
{
  private:
    Serializer();
    ~Serializer();
    Serializer(const Serializer& other);
    const Serializer& operator=(const Serializer& other);

  public:
    static uintptr_t serialize(Data* ptr);
    static Data* deserialize(uintptr_t raw);
};
