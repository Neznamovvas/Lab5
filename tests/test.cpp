#include <gtest/gtest.h>
#include "../include/dynamic_array.h"
#include "../include/per_object_memory_resource.h"
#include "../include/person.h"
#include <string>
#include <vector>


TEST(DynamicArrayTest, DefaultConstructor) {
    dynamic_array<int> arr;
    EXPECT_EQ(arr.size(), 0);
    EXPECT_EQ(arr.capacity(), 0);
    EXPECT_TRUE(arr.empty());
}

TEST(DynamicArrayTest, PushBackAndAccess) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    
    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);
    
    EXPECT_EQ(arr.size(), 3);
    EXPECT_FALSE(arr.empty());
    EXPECT_GE(arr.capacity(), 3);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);
}

TEST(DynamicArrayTest, AtMethod) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    arr.push_back(100);
    arr.push_back(200);
    
    EXPECT_EQ(arr[0], 100);
    EXPECT_EQ(arr[1], 200);
    EXPECT_THROW(arr[2], std::out_of_range);
}

TEST(DynamicArrayTest, PopBack) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    arr.pop_back();
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr.back(), 2);
    
    arr.pop_back();
    EXPECT_EQ(arr.size(), 1);
    EXPECT_EQ(arr.back(), 1);
    
    arr.pop_back();
    EXPECT_EQ(arr.size(), 0);
    EXPECT_TRUE(arr.empty());
}

TEST(DynamicArrayTest, Clear) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    EXPECT_EQ(arr.size(), 3);
    arr.clear();
    EXPECT_EQ(arr.size(), 0);
    EXPECT_TRUE(arr.empty());
    EXPECT_GE(arr.capacity(), 3);
}

TEST(DynamicArrayTest, Reserve) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    
    EXPECT_EQ(arr.capacity(), 0);
    arr.reserve(10);
    EXPECT_GE(arr.capacity(), 10);
    EXPECT_EQ(arr.size(), 0);
    
    for (int i = 0; i < 5; ++i) {
        arr.push_back(i);
    }
    EXPECT_EQ(arr.size(), 5);
    EXPECT_GE(arr.capacity(), 10);
}

TEST(DynamicArrayTest, CopyConstructor) {
    per_object_memory_resource mr;
    dynamic_array<int> arr1(&mr);
    arr1.push_back(1);
    arr1.push_back(2);
    arr1.push_back(3);
    
    dynamic_array<int> arr2 = arr1;
    
    EXPECT_EQ(arr2.size(), 3);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
    EXPECT_EQ(arr2[2], 3);
    
    arr1[0] = 100;
    EXPECT_EQ(arr2[0], 1);
}

TEST(DynamicArrayTest, AssignmentOperator) {
    per_object_memory_resource mr;
    dynamic_array<int> arr1(&mr);
    arr1.push_back(10);
    arr1.push_back(20);
    
    dynamic_array<int> arr2(&mr);
    arr2 = arr1;
    
    EXPECT_EQ(arr2.size(), 2);
    EXPECT_EQ(arr2[0], 10);
    EXPECT_EQ(arr2[1], 20);
}

TEST(DynamicArrayComplexTest, PushBackString) {
    per_object_memory_resource mr;
    dynamic_array<std::string> arr(&mr);
    
    arr.push_back("hello");
    arr.push_back("world");
    arr.push_back("test");
    
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], "hello");
    EXPECT_EQ(arr[1], "world");
    EXPECT_EQ(arr[2], "test");
}

TEST(DynamicArrayComplexTest, CustomStruct) {
    per_object_memory_resource mr;
    dynamic_array<Person> arr(&mr);
    
    arr.push_back(Person("Alice", 30, 50000.0));
    arr.push_back(Person("Bob", 25, 45000.0));
    
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0].name, "Alice");
    EXPECT_EQ(arr[0].age, 30);
    EXPECT_EQ(arr[1].name, "Bob");
    EXPECT_EQ(arr[1].age, 25);
}

TEST(DynamicArrayComplexTest, MoveSemantics) {
    per_object_memory_resource mr;
    dynamic_array<std::string> arr(&mr);
    
    std::string large_string = "This is a very long string that should trigger move semantics";
    arr.push_back(std::move(large_string));
    
    EXPECT_EQ(arr[0], "This is a very long string that should trigger move semantics");
    EXPECT_TRUE(large_string.empty());
}

TEST(DynamicArrayIteratorTest, IteratorTraversal) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    
    for (int i = 0; i < 5; ++i) {
        arr.push_back(i * 10);
    }
    
    int expected = 0;
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        EXPECT_EQ(*it, expected);
        expected += 10;
    }
    EXPECT_EQ(expected, 50);
}

TEST(DynamicArrayIteratorTest, RangeBasedFor) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    
    for (int i = 0; i < 5; ++i) {
        arr.push_back(i);
    }
    
    int sum = 0;
    for (const auto& element : arr) {
        sum += element;
    }
    EXPECT_EQ(sum, 0 + 1 + 2 + 3 + 4);
}

TEST(DynamicArrayIteratorTest, ConstIterator) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    
    for (int i = 0; i < 3; ++i) {
        arr.push_back(i * 5);
    }
    
    int count = 0;
    for (auto it = arr.begin(); it != arr.end(); ++it) {
        EXPECT_GE(*it, 0);
        count++;
    }
    EXPECT_EQ(count, 3);
}

TEST(DynamicArrayIteratorTest, IteratorComparison) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    arr.push_back(1);
    arr.push_back(2);
    
    auto it1 = arr.begin();
    auto it2 = arr.begin();
    
    EXPECT_EQ(it1, it2);
    ++it1;
    EXPECT_NE(it1, it2);
}


TEST(MemoryResourceTest, MemoryReuse) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    
    for (int i = 0; i < 5; ++i) {
        arr.push_back(i);  
    }
    
    size_t initial_capacity = arr.capacity();
    
    arr.pop_back();  
    arr.pop_back();  
    
    for (int i = 10; i < 12; ++i) {
        arr.push_back(i);  
    }
    
    EXPECT_EQ(arr.size(), 5);
    EXPECT_EQ(arr.capacity(), initial_capacity);
    
    EXPECT_EQ(arr[0], 0);
    EXPECT_EQ(arr[1], 1);
    EXPECT_EQ(arr[2], 2);
    EXPECT_EQ(arr[3], 10);
    EXPECT_EQ(arr[4], 11);
}

TEST(MemoryResourceTest, DifferentTypesSameResource) {
    per_object_memory_resource mr;
    dynamic_array<int> int_arr(&mr);
    dynamic_array<std::string> str_arr(&mr);
    
    int_arr.push_back(42);
    str_arr.push_back("test");
    
    EXPECT_EQ(int_arr[0], 42);
    EXPECT_EQ(str_arr[0], "test");
}

TEST(MemoryResourceTest, WithoutMemoryResource) {
    dynamic_array<int> arr(nullptr);
    
    for (int i = 0; i < 10; ++i) {
        arr.push_back(i);
    }
    
    EXPECT_EQ(arr.size(), 10);
    for (int i = 0; i < 10; ++i) {
        EXPECT_EQ(arr[i], i);
    }
}

TEST(MemoryResourceTest, LargeNumberOfElements) {
    per_object_memory_resource mr;
    dynamic_array<int> arr(&mr);
    
    const int COUNT = 1000;
    for (int i = 0; i < COUNT; ++i) {
        arr.push_back(i);
    }
    
    EXPECT_EQ(arr.size(), COUNT);
    for (int i = 0; i < COUNT; ++i) {
        EXPECT_EQ(arr[i], i);
    }
}

TEST(DynamicArrayDestructorTest, DestructorsCalled) {
    static int destructor_count = 0;
    
    struct Tracked {
        ~Tracked() { destructor_count++; }
    };
    
    destructor_count = 0;
    {
        per_object_memory_resource mr;
        dynamic_array<Tracked> arr(&mr);
        arr.push_back(Tracked{});
        arr.push_back(Tracked{});
        arr.push_back(Tracked{});
        EXPECT_EQ(arr.size(), 3);
    }
    
    EXPECT_GE(destructor_count, 3);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}