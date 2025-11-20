cmake_minimum_required(VERSION 3.10)
project(lab5)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)


add_library(
  lab5_lib
  src/demonstration.cpp
  src/per_object_memory_resource.cpp 
)

add_executable(lab5_exe main.cpp)
target_link_libraries(lab5_exe PRIVATE lab5_lib)

enable_testing()

add_executable(tests tests/test.cpp)
target_link_libraries(tests lab5_lib gtest_main)


add_test(NAME MyProjectTests COMMAND tests)