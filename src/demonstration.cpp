#include "../include/demonstration.h"

void demonstrate_with_ints() {
    std::cout << "=== Demonstration with int ===" << std::endl;
    
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    
    for (int i = 0; i < 100; ++i) {
        arr.push_back(i * i);
    }
    
    std::cout << "Size: " << arr.size() << std::endl;
    std::cout << "Capacity: " << arr.capacity() << std::endl;
    
    std::cout << "Elements: ";
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
    std::cout << "Elements by using range-based for: ";
    for (const auto& elem : arr) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
    arr.pop_back();
    arr.pop_back();
    
    std::cout << "After removal 2 elements: ";
    for (const auto& elem : arr) {
        std::cout << elem << " ";
    }
    std::cout << std::endl;
}

void demonstrate_with_complex_type() {
    std::cout << "\n=== Demonstration with complex type ===" << std::endl;
    
    per_object_memory_resource mr;
    dynamic_array<Person> people(&mr);

    people.push_back(Person("Alice", 30, 50000.0));
    people.push_back(Person("Bob", 25, 45000.0));
    people.push_back(Person("Charlie", 35, 60000.0));
    people.push_back(Person("Diana", 28, 52000.0));
    
    std::cout << "Quantity of people: " << people.size() << std::endl;
    std::cout << "People:" << std::endl;
    for (auto it = people.begin(); it != people.end(); ++it) {
        std::cout << "  " << *it << std::endl;
    }
    
    auto it = people.begin();
    ++it; 
    it->age = 26; 

    std::cout << "\nAfter the modification:" << std::endl;
    for (const auto& person : people) {
        std::cout << "  " << person << std::endl;
    }
    
    std::cout << "\nAccess by index:" << std::endl;
    for (size_t i = 0; i < people.size(); ++i) {
        std::cout << "  people[" << i << "] = " << people[i] << std::endl;
    }
}