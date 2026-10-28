/* =========================================================================
 * Arquivo: InterfaceGUI.hpp
 * Descrição: Declaração do módulo de interface gráfica. Separa a parte
 *            visual (GTK) das rotinas de simulação das camadas de rede.
 * ========================================================================= */

#ifndef INTERFACEGUI_HPP
#define INTERFACEGUI_HPP

/*
 * Função: iniciarInterfaceGrafica
 * -------------------------------
 * Inicializa a biblioteca GTK, constrói a janela principal do simulador
 * (configuração geral e colunas Tx/Rx da Figura 1) e inicia o laço de eventos.
 *
 * Parâmetros:
 *   - argc: número de argumentos passados na execução do programa.
 *   - argv: vetor de argumentos da linha de comando.
 *   (Ambos são repassados ao gtk_init.)
 */
void iniciarInterfaceGrafica(int argc, char* argv[]);

#endif
