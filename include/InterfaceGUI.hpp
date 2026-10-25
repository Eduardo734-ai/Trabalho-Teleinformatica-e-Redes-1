/* =========================================================================
 * Ficheiro: InterfaceGUI.hpp
 * Descrição: Declaração do módulo de interface gráfica. Separa a lógica 
 *            visual (GTK) das rotinas de simulação de redes.
 * ========================================================================= */

#ifndef INTERFACEGUI_HPP
#define INTERFACEGUI_HPP

/* 
 * Função: iniciarInterfaceGrafica
 * -------------------------------
 * Inicializa o ambiente da biblioteca GTK, constrói a janela principal 
 * do simulador, configura os campos interativos e inicia o loop de eventos.
 * 
 * Parâmetros:
 *   - argc: Número de argumentos passados na execução do programa.
 *   - argv: Vetor de argumentos da linha de comandos.
 *   (Ambos os parâmetros são repassados e exigidos pelo gtk_init).
 */
void iniciarInterfaceGrafica(int argc, char* argv[]);

#endif