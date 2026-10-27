/* =========================================================================
 * Arquivo: Simulador.hpp
 * Descrição: Rotinas principais da simulação. O transmissor (TX) e o
 *            receptor (RX) rodam em threads separadas, como na Figura 1,
 *            e se comunicam apenas pelo meio de comunicação.
 * ========================================================================= */

#ifndef SIMULADOR_HPP
#define SIMULADOR_HPP

#include "CamadaEnlace.hpp"
#include "CamadaFisica.hpp"
#include "Configuracao.hpp"

#include <string>
#include <vector>

// Saídas de cada camada do transmissor, mostradas na coluna "Tx" da interface
struct ResultadoTransmissor {
    std::string mensagem;                  // aplicação: entrada de texto
    std::vector<int> bitsAplicacao;        // aplicação: codificador em bits
    ResultadoEnlaceTransmissor enlace;     // detecção/correção e enquadramento
    ResultadoFisicaTransmissora fisica;    // codificador banda-base e modulador
};

// Saídas de cada camada do receptor, mostradas na coluna "Rx" da interface
struct ResultadoReceptor {
    ResultadoFisicaReceptora fisica;       // demodulador e decodificador banda-base
    ResultadoEnlaceReceptor enlace;        // desenquadramento e detecção/correção
    std::vector<int> bitsAplicacao;        // aplicação: bits recebidos
    std::string mensagem;                  // aplicação: conversor de bits em texto
};

struct ResultadoSimulacao {
    ResultadoTransmissor transmissor;
    ResultadoReceptor receptor;
};

/*
 * Função: executarTransmissor
 * Rotina da thread TX: aplicação -> enlace -> física. Devolve todas as
 * saídas intermediárias; o sinal a enviar está em fisica.sinalTransmitido.
 */
ResultadoTransmissor executarTransmissor(const std::string& mensagem, const Configuracao& configuracao);

/*
 * Função: executarReceptor
 * Rotina da thread RX: física -> enlace -> aplicação, a partir do sinal
 * que chegou do meio de comunicação.
 */
ResultadoReceptor executarReceptor(const std::vector<double>& sinalRecebido, const Configuracao& configuracao);

/*
 * Função: simularComunicacao
 * Cria o meio de comunicação e as threads TX e RX, espera as duas terminarem
 * e devolve as saídas de ambas. Erros de uma das threads são relançados aqui.
 */
ResultadoSimulacao simularComunicacao(const std::string& mensagem, const Configuracao& configuracao);

#endif
