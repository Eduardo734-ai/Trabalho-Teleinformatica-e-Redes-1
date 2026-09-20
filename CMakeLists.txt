cmake_minimum_required(VERSION 3.16)

project(SimuladorTR1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(simulador
    src/Simulador.cpp
    src/Aplicacao.cpp
    src/CamadaFisica.cpp
    src/CamadaEnlace.cpp
    src/InterfaceGUI.cpp
)