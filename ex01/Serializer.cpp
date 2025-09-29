/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Serializer.cpp                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anikoyan <anikoyan@student.42yerevan.am>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 21:53:42 by anikoyan          #+#    #+#             */
/*   Updated: 2025/09/29 22:00:00 by anikoyan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"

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

uintptr_t Serializer::serialize(Data* ptr)
{
  return reinterpret_cast<uintptr_t>(ptr);
}

Data* Serializer::deserialize(uintptr_t raw)
{
  return reinterpret_cast<Data *>(raw);
}
