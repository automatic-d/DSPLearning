cmake_minimum_required(VERSION 3.15)
project(AudioProject VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(audio_app
    lowPassFilter.cpp
    main.cpp
)

# target_include_directories(
# )
