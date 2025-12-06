cmake_minimum_required(VERSION 3.10)
project(lr6 LANGUAGES CXX)

add_compile_options(-Wall)  
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)  

add_library(lr6_lib src/factory.cpp src/npc.cpp src/observer.cpp src/visitor.cpp src/dungeon.cpp)
target_include_directories(lr6_lib PUBLIC include)
add_executable(l6_exe main.cpp)
target_link_libraries(l6_exe PRIVATE lr6_lib)

#для тестов
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.15.0
  TLS_VERIFY false
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(my-tests tests6.cpp) 
target_link_libraries(my-tests ${CMAKE_PROJECT_NAME}_lib gtest_main)
add_test(NAME GTests COMMAND my-tests)