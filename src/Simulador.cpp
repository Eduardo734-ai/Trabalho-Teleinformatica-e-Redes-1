/* =========================================================================
 * Ficheiro: Simulador.cpp
 * Descrição: Ficheiro principal do simulador de redes. Contém a rotina
 *            de entrada (main), que inicializa a interface gráfica. A partir
 *            dela, cada clique em "Transmitir" percorre as camadas de
 *            aplicação, enlace e física do transmissor, o meio de
 *            comunicação e as camadas do receptor (ver Transmissao.cpp).
 * ========================================================================= */

#include "InterfaceGUI.hpp"

/*
 * Função: main
 * ------------
 * Ponto de entrada do simulador: inicializa a interface gráfica (GTK).
 */
int main(int argc, char* argv[]) {
    iniciarInterfaceGrafica(argc, argv);
    return 0;
}
