cmake_minimum_required(VERSION 3.16)
project(panda_dynamic_model_verification)

find_package(FrankaPandaModel REQUIRED)

add_executable(${PROJECT_NAME} src/main.cpp)

target_link_libraries(${CMAKE_PROJECT_NAME}
        dqrobotics
        dqrobotics-interface-coppeliasim-zmq
        FrankaPandaModel)