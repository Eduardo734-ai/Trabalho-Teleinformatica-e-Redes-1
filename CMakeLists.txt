
cmake_minimum_required(VERSION 3.16)

project(SimuladorTR1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(FONTES
    src/Aplicacao.cpp
    src/CamadaFisica.cpp
    src/CamadaEnlace.cpp
    src/InterfaceGUI.cpp
    src/Transmissao.cpp
    src/Simulador.cpp
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

add_executable(simulador ${FONTES})

target_include_directories(simulador PRIVATE
    ${GTK3_INCLUDE_DIRS}
)

target_link_libraries(simulador PRIVATE
    ${GTK3_LIBRARIES}
)

target_compile_options(simulador PRIVATE
    ${GTK3_CFLAGS_OTHER}
)