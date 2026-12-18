cmake_minimum_required(VERSION 3.14)
project(SudokuGame VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# 1. nlohmann/json (header-only - יורד ומתקמפל במהירות על כל מערכת)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

# 2. libcurl - שימוש בגרסת המערכת אם קיימת, ונפילה ל-FetchContent רק אם חסר
find_package(CURL QUIET)
if(NOT CURL_FOUND)
    set(BUILD_CURL_EXE OFF CACHE BOOL "" FORCE)
    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    if(APPLE)
        set(CURL_USE_SECTRANSP ON CACHE BOOL "" FORCE)
    endif()
    FetchContent_Declare(
        curl
        GIT_REPOSITORY https://github.com/curl/curl.git
        GIT_TAG curl-8_10_1
    )
    FetchContent_MakeAvailable(curl)
endif()

add_executable(SudokuGame
    src/main.cpp
    src/SudokuBoard.cpp
    src/SudokuGame.cpp
    src/GeminiClient.cpp
)

target_include_directories(SudokuGame PRIVATE include)

target_link_libraries(SudokuGame PRIVATE
    CURL::libcurl
    nlohmann_json::nlohmann_json
)