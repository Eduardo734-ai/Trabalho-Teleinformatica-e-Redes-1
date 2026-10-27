cmake_minimum_required(VERSION 3.16)

project(SimuladorTR1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

set(FONTES
    src/Aplicacao.cpp
    src/CamadaEnlace.cpp
    src/CamadaFisica.cpp
    src/MeioComunicacao.cpp
    src/InterfaceGUI.cpp
    src/Simulador.cpp
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

# O transmissor e o receptor rodam em threads separadas (std::thread)
find_package(Threads REQUIRED)

add_executable(simulador ${FONTES})

target_include_directories(simulador PRIVATE
    ${GTK3_INCLUDE_DIRS}
)

target_link_libraries(simulador PRIVATE
    ${GTK3_LIBRARIES}
    Threads::Threads
)

target_compile_options(simulador PRIVATE
    ${GTK3_CFLAGS_OTHER}
)
