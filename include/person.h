#ifndef _PERSON_HPP_
#define _PERSON_HPP_

#include "per_object_memory_resource.h"
#include "dynamic_array.h"
#include <iostream>
#include <string>

struct Person {
    std::string name;
    int age;
    double salary;
    
    Person() : name(""), age(0), salary(0.0) {}
    Person(const std::string& n, int a, double s) : name(n), age(a), salary(s) {}
    
    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        os << "Person{name: " << p.name << ", age: " << p.age << ", salary: " << p.salary << "}";
        return os;
    }
    
    bool operator==(const Person& other) const {
        return name == other.name && age == other.age && salary == other.salary;
    }
};

#endif