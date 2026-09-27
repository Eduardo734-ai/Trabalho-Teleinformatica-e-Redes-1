cmake_minimum_required(VERSION 3.16)

project(SimuladorTR1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# Arquivos compartilhados pelos dois executaveis
set(FONTES_COMUNS
    src/Aplicacao.cpp
    src/CamadaFisica.cpp
    src/CamadaEnlace.cpp
    src/InterfaceGUI.cpp
    src/Transmissao.cpp
)

# Programa principal
add_executable(simulador
    src/Simulador.cpp
    ${FONTES_COMUNS}
)

# Programa de testes
add_executable(testes
    tests/Testes.cpp
    ${FONTES_COMUNS}
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK3 REQUIRED gtk+-3.0)

target_include_directories(simulador PRIVATE
    ${GTK3_INCLUDE_DIRS}
)

target_link_libraries(simulador PRIVATE
    ${GTK3_LIBRARIES}
)

target_compile_options(simulador PRIVATE
    ${GTK3_CFLAGS_OTHER}
)

target_include_directories(testes PRIVATE
    ${GTK3_INCLUDE_DIRS}
)

target_link_libraries(testes PRIVATE
    ${GTK3_LIBRARIES}
)

target_compile_options(testes PRIVATE
    ${GTK3_CFLAGS_OTHER}
)