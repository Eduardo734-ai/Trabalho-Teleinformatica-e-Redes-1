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