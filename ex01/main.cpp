/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: anikoyan <anikoyan@student.42yerevan.am>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/29 22:00:04 by anikoyan          #+#    #+#             */
/*   Updated: 2025/09/29 22:10:51 by anikoyan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Serializer.hpp"
#include "Data.hpp"
#include <iostream>
#include <cassert>

void testBasicSerialization()
{
    std::cout << "=== BASIC SERIALIZATION TESTS ===" << std::endl;
    
    Data* original = new Data(1, "test", 3.14);
    std::cout << "Original: " << *original << std::endl;
    std::cout << "Original address: " << original << std::endl;
    
    uintptr_t serialized = Serializer::serialize(original);
    std::cout << "Serialized value: " << serialized << std::endl;
    
    Data* deserialized = Serializer::deserialize(serialized);
    std::cout << "Deserialized: " << *deserialized << std::endl;
    std::cout << "Deserialized address: " << deserialized << std::endl;
    
    assert(original == deserialized);
    std::cout << "✓ Addresses match after serialization/deserialization" << std::endl;
    
    assert(*original == *deserialized);
    std::cout << "✓ Data content preserved after serialization/deserialization" << std::endl;
    
    delete original;
    std::cout << "---" << std::endl;
}

void testMultipleObjects()
{
    std::cout << "=== MULTIPLE OBJECTS TESTS ===" << std::endl;
    
    Data* data1 = new Data(1, "first", 10.5);
    Data* data2 = new Data(2, "second", 20.7);
    Data* data3 = new Data(3, "third", 30.9);
    
    std::cout << "Data1: " << *data1 << std::endl;
    std::cout << "Data2: " << *data2 << std::endl;
    std::cout << "Data3: " << *data3 << std::endl;
    
    uintptr_t serial1 = Serializer::serialize(data1);
    uintptr_t serial2 = Serializer::serialize(data2);
    uintptr_t serial3 = Serializer::serialize(data3);
    
    Data* deserial1 = Serializer::deserialize(serial1);
    Data* deserial2 = Serializer::deserialize(serial2);
    Data* deserial3 = Serializer::deserialize(serial3);
    
    assert(data1 == deserial1 && *data1 == *deserial1);
    assert(data2 == deserial2 && *data2 == *deserial2);
    assert(data3 == deserial3 && *data3 == *deserial3);
    
    std::cout << "✓ All objects serialized/deserialized correctly" << std::endl;
    
    delete data1;
    delete data2;
    delete data3;
    std::cout << "---" << std::endl;
}

void testNullPointer()
{
    std::cout << "=== NULL POINTER TESTS ===" << std::endl;
    
    Data* nullData = NULL;
    uintptr_t serialized = Serializer::serialize(nullData);
    std::cout << "Serialized null pointer: " << serialized << std::endl;
    
    Data* deserialized = Serializer::deserialize(serialized);
    std::cout << "Deserialized null pointer: " << deserialized << std::endl;
    
    assert(deserialized == NULL);
    std::cout << "✓ Null pointer handling works correctly" << std::endl;
    
    std::cout << "---" << std::endl;
}

void testDataModification()
{
    std::cout << "=== DATA MODIFICATION TESTS ===" << std::endl;
    
    Data* original = new Data(100, "modify_test", 99.99);
    std::cout << "Before modification: " << *original << std::endl;
    
    uintptr_t serialized = Serializer::serialize(original);
    
    original->setId(200);
    original->setName("modified");
    original->setValue(88.88);
    std::cout << "After modification: " << *original << std::endl;
    
    Data* deserialized = Serializer::deserialize(serialized);
    std::cout << "Deserialized after modification: " << *deserialized << std::endl;
    
    assert(original == deserialized);
    assert(original->getId() == 200);
    assert(deserialized->getId() == 200);
    assert(*original == *deserialized);
    
    std::cout << "✓ Modifications reflected in deserialized pointer" << std::endl;
    
    delete original;
    std::cout << "---" << std::endl;
}

void testMemoryAddresses()
{
    std::cout << "=== MEMORY ADDRESS TESTS ===" << std::endl;
    
    Data* data = new Data(42, "address_test", 3.14159);
    
    uintptr_t serialized = Serializer::serialize(data);
    
    std::cout << "Original pointer: " << data << std::endl;
    std::cout << "Serialized value: " << serialized << std::endl;
    std::cout << "Serialized value (hex): 0x" << std::hex << serialized << std::dec << std::endl;
    
    Data* deserial1 = Serializer::deserialize(serialized);
    uintptr_t reserialized = Serializer::serialize(deserial1);
    Data* deserial2 = Serializer::deserialize(reserialized);
    
    assert(data == deserial1);
    assert(deserial1 == deserial2);
    assert(serialized == reserialized);
    
    std::cout << "✓ Multiple serialization/deserialization cycles work correctly" << std::endl;
    
    delete data;
    std::cout << "---" << std::endl;
}

void testEdgeCases()
{
    std::cout << "=== EDGE CASE TESTS ===" << std::endl;
    
    Data* minData = new Data(-2147483647, "", -1.79769e+308);
    uintptr_t serialMin = Serializer::serialize(minData);
    Data* deserialMin = Serializer::deserialize(serialMin);
    assert(minData == deserialMin);
    std::cout << "✓ Minimum values handled correctly" << std::endl;
    delete minData;
    
    Data* zeroData = new Data(0, "zero", 0.0);
    uintptr_t serialZero = Serializer::serialize(zeroData);
    Data* deserialZero = Serializer::deserialize(serialZero);
    assert(zeroData == deserialZero);
    std::cout << "✓ Zero values handled correctly" << std::endl;
    delete zeroData;
    
    Data* largeData = new Data(999, "This is a very long string for testing purposes", 12345.6789);
    uintptr_t serialLarge = Serializer::serialize(largeData);
    Data* deserialLarge = Serializer::deserialize(serialLarge);
    assert(largeData == deserialLarge);
    assert(*largeData == *deserialLarge);
    std::cout << "✓ Large data handled correctly" << std::endl;
    delete largeData;
    
    std::cout << "---" << std::endl;
}

void testReuseSerializedValue()
{
    std::cout << "=== REUSE SERIALIZED VALUE TESTS ===" << std::endl;
    
    Data* first = new Data(1, "first", 1.1);
    uintptr_t serialized = Serializer::serialize(first);
    
    delete first;
    
    Data* second = new Data(2, "second", 2.2);
    
    Data* deserialized = Serializer::deserialize(serialized);
    
    std::cout << "First object was at: " << serialized << std::endl;
    std::cout << "Second object is at: " << second << std::endl;
    std::cout << "Deserialized pointer: " << deserialized << std::endl;
    
    if (deserialized == second)
        std::cout << "✓ Memory was reused - deserialized points to new object" << std::endl;
    else
        std::cout << "✓ Memory was not reused - demonstrates serialization is just address conversion" << std::endl;
    
    delete second;
    std::cout << "---" << std::endl;
}

int main()
{
    std::cout << "STARTING SERIALIZER TESTS\n" << std::endl;
    
    try {
        testBasicSerialization();
        testMultipleObjects();
        testNullPointer();
        testDataModification();
        testMemoryAddresses();
        testEdgeCases();
        testReuseSerializedValue();
        
        std::cout << "\n✅ ALL TESTS PASSED SUCCESSFULLY!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "\n❌ TEST FAILED: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "\n❌ UNKNOWN TEST FAILURE" << std::endl;
        return 1;
    }
}
