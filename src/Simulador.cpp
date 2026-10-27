/* =========================================================================
 * Arquivo: Simulador.cpp
 * Descrição: Rotina principal do simulador. Contém o main(), que abre a
 *            interface gráfica, e as rotinas que chamam as camadas de rede
 *            do transmissor e do receptor, cada um em sua própria thread:
 *
 *              Thread TX: aplicação -> enlace -> física --.
 *                                                         | meio de comunicação (AWGN)
 *              Thread RX: aplicação <- enlace <- física <-'
 * ========================================================================= */

#include "Simulador.hpp"
#include "Aplicacao.hpp"
#include "InterfaceGUI.hpp"
#include "MeioComunicacao.hpp"

#include <exception>
#include <thread>

/*
 * Função: executarTransmissor
 * ---------------------------
 * [Transmissor] Converte o texto em bits, monta os quadros e gera o sinal.
 */
ResultadoTransmissor executarTransmissor(const std::string& mensagem, const Configuracao& configuracao) {
    ResultadoTransmissor tx;
    tx.mensagem = mensagem;
    tx.bitsAplicacao = textoParaBits(mensagem);                              // aplicação
    tx.enlace = camadaEnlaceTransmissora(tx.bitsAplicacao, configuracao);    // enlace
    tx.fisica = camadaFisicaTransmissora(tx.enlace.fluxo, configuracao);     // física
    return tx;
}

/*
 * Função: executarReceptor
 * ------------------------
 * [Receptor] Recupera os bits do sinal, valida os quadros e reconstrói o texto.
 */
ResultadoReceptor executarReceptor(const std::vector<double>& sinalRecebido, const Configuracao& configuracao) {
    ResultadoReceptor rx;
    rx.fisica = camadaFisicaReceptora(sinalRecebido, configuracao);          // física
    rx.enlace = camadaEnlaceReceptora(rx.fisica.bits, configuracao);         // enlace
    rx.bitsAplicacao = rx.enlace.dados;                                      // aplicação
    rx.mensagem = bitsParaTexto(rx.bitsAplicacao);
    return rx;
}

/*
 * Função: simularComunicacao
 * --------------------------
 * Liga as duas threads pelo meio de comunicação. O receptor só conhece o
 * sinal que sai do meio e a configuração geral; nada do transmissor é
 * passado a ele diretamente.
 */
ResultadoSimulacao simularComunicacao(const std::string& mensagem, const Configuracao& configuracao) {
    MeioComunicacao meio(configuracao.mediaRuido, configuracao.desvioRuido);
    ResultadoSimulacao resultado;
    std::exception_ptr erroTransmissor;
    std::exception_ptr erroReceptor;

    std::thread threadTransmissor([&] {
        try {
            resultado.transmissor = executarTransmissor(mensagem, configuracao);
            meio.enviar(resultado.transmissor.fisica.sinalTransmitido);
        } catch (...) {
            erroTransmissor = std::current_exception();
            meio.enviar({}); // libera o receptor, que está esperando um sinal
        }
    });

    std::thread threadReceptor([&] {
        try {
            const std::vector<double> sinalRecebido = meio.receber();
            resultado.receptor = executarReceptor(sinalRecebido, configuracao);
        } catch (...) {
            erroReceptor = std::current_exception();
        }
    });

    threadTransmissor.join();
    threadReceptor.join();

    if (erroTransmissor) std::rethrow_exception(erroTransmissor);
    if (erroReceptor) std::rethrow_exception(erroReceptor);
    return resultado;
}

/*
 * Função: main
 * ------------
 * Ponto de entrada do simulador: abre a interface gráfica (GTK). Cada clique
 * em "Transmitir" chama simularComunicacao() com a configuração da tela.
 */
int main(int argc, char* argv[]) {
    iniciarInterfaceGrafica(argc, argv);
    return 0;
}
