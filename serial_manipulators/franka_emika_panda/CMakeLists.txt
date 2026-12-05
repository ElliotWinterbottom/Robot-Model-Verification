cmake_minimum_required(VERSION 3.16)
project(panda_dynamic_model_verification)

find_package(FrankaPandaModel REQUIRED)

add_executable(${PROJECT_NAME} src/main.cpp
        include/ButterworthFilter.h
        src/ButterworthFilter.cpp)

target_include_directories(${CMAKE_PROJECT_NAME}
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src)

target_link_libraries(${CMAKE_PROJECT_NAME}
        dqrobotics
        dqrobotics-interface-coppeliasim-zmq
        FrankaPandaModel)