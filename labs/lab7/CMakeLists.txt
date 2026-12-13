cmake_minimum_required(VERSION 3.14...3.28)
project(laba7 C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    sqlite3
    URL https://www.sqlite.org/2024/sqlite-amalgamation-3460100.zip
)
FetchContent_Declare(
    sqlite_orm
    URL https://github.com/fnc12/sqlite_orm/archive/refs/tags/v1.9.1.zip
    SOURCE_SUBDIR include
)
FetchContent_MakeAvailable(sqlite3 sqlite_orm)

find_package(Threads REQUIRED)

add_library(sqlite3 STATIC ${sqlite3_SOURCE_DIR}/sqlite3.c)
target_include_directories(sqlite3 PUBLIC ${sqlite3_SOURCE_DIR})
target_link_libraries(sqlite3 PUBLIC Threads::Threads ${CMAKE_DL_LIBS})

add_executable(laba7 main.cpp)
target_include_directories(laba7 PRIVATE ${sqlite_orm_SOURCE_DIR}/include)
target_link_libraries(laba7 sqlite3)
