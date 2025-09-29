/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Data.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anikoyan <anikoyan@student.42yerevan.am>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 22:09:00 by anikoyan          #+#    #+#             */
/*   Updated: 2025/09/29 22:09:24 by anikoyan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Data.hpp"

Data::Data() : id(0), name("default"), value(0.0) {}

Data::Data(int id, const std::string& name, double value) 
    : id(id), name(name), value(value) {}

Data::Data(const Data& other) 
    : id(other.id), name(other.name), value(other.value) {}

Data& Data::operator=(const Data& other) {
    if (this != &other) {
        id = other.id;
        name = other.name;
        value = other.value;
    }
    return *this;
}

Data::~Data() {}

int Data::getId() const { return id; }
const std::string& Data::getName() const { return name; }
double Data::getValue() const { return value; }

void Data::setId(int id) { this->id = id; }
void Data::setName(const std::string& name) { this->name = name; }
void Data::setValue(double value) { this->value = value; }

bool Data::operator==(const Data& other) const
{
    return id == other.id && name == other.name && value == other.value;
}

std::ostream& operator<<(std::ostream& os, const Data& data)
{
    os << "Data{id=" << data.getId() << ", name=\"" << data.getName() 
       << "\", value=" << data.getValue() << "}";
    return os;
}

