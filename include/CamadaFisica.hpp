/* =========================================================================
 * Arquivo: CamadaFisica.hpp
 * Descrição: Declarações da camada física. Inclui a modulação digital
 *            (codificação banda-base), a modulação por portadora e as
 *            rotinas da camada física transmissora e receptora.
 *
 *            Cadeia da Figura 1 do enunciado:
 *              Transmissor: bits -> codificador banda-base -> (NRZ) -> modulador -> meio
 *              Receptor:    meio -> demodulador -> (NRZ) -> decodificador banda-base -> bits
 *            Sem portadora (modulação analógica "Nenhuma"), o sinal do
 *            codificador banda-base vai direto ao meio de comunicação.
 *            Todos os sinais são valores de tensão, em volts.
 * ========================================================================= */

#ifndef CAMADA_FISICA_HPP
#define CAMADA_FISICA_HPP

#include "Configuracao.hpp"

#include <cstddef>
#include <vector>

/*
 * =========================================================================
 * MODULAÇÃO DIGITAL (BANDA-BASE)
 * Converte diretamente o fluxo de bits em sinais elétricos e vice-versa.
 * =========================================================================
 */

// NRZ-Polar: '1' -> +1 V, '0' -> -1 V (1 amostra por bit)
std::vector<double> codificarNRZPolar(const std::vector<int>& bits);
std::vector<int> decodificarNRZPolar(const std::vector<double>& sinal);

// Manchester: transição no meio do tempo de bit (2 amostras por bit)
std::vector<double> codificarManchester(const std::vector<int>& bits);
std::vector<int> decodificarManchester(const std::vector<double>& sinal);

// Bipolar (AMI): '0' -> 0 V, '1' -> alterna entre +1 V e -1 V (1 amostra por bit)
std::vector<double> codificarBipolar(const std::vector<int>& bits);
std::vector<int> decodificarBipolar(const std::vector<double>& sinal);


/*
 * =========================================================================
 * MODULAÇÃO POR PORTADORA
 * O modulador recebe o sinal NRZ-Polar (um nível por bit: > 0 V é bit 1) e
 * varia a amplitude, a frequência ou a fase da portadora. O demodulador faz
 * o caminho inverso e devolve o sinal NRZ-Polar recuperado (±1 V por bit).
 * Cada bit (ASK/FSK) ou símbolo (8PSK/32-QAM) usa 20 amostras.
 * =========================================================================
 */

// Amplitude Shift Keying (ASK)
std::vector<double> modularASK(const std::vector<double>& sinalNRZ);
std::vector<double> demodularASK(const std::vector<double>& sinal);

// Frequency Shift Keying (FSK)
std::vector<double> modularFSK(const std::vector<double>& sinalNRZ);
std::vector<double> demodularFSK(const std::vector<double>& sinal);

// Phase Shift Keying (8PSK) - agrupa de 3 em 3 bits
std::vector<double> modular8PSK(const std::vector<double>& sinalNRZ);
std::vector<double> demodular8PSK(const std::vector<double>& sinal);

// Quadrature Amplitude Modulation (32-QAM) - agrupa de 5 em 5 bits
std::vector<double> modular32QAM(const std::vector<double>& sinalNRZ);
std::vector<double> demodular32QAM(const std::vector<double>& sinal);


/*
 * =========================================================================
 * CAMADA FÍSICA TRANSMISSORA E RECEPTORA
 * Os sinais intermediários são guardados para os amostradores de sinal
 * da interface gráfica.
 * =========================================================================
 */

struct ResultadoFisicaTransmissora {
    std::vector<int> bits;                 // bits do enlace (+ preenchimento do último símbolo)
    std::size_t bitsPreenchimento = 0;     // bits 0 acrescentados para o 8PSK/32-QAM
    std::vector<double> sinalBandaBase;    // saída do codificador banda-base
    std::vector<double> sinalModulado;     // saída do modulador (vazio sem portadora)
    std::vector<double> sinalTransmitido;  // sinal entregue ao meio de comunicação
};

struct ResultadoFisicaReceptora {
    std::vector<double> sinalRecebido;     // sinal que chegou do meio (com ruído)
    std::vector<double> sinalBandaBase;    // entrada do decodificador banda-base
    std::vector<int> bits;                 // bits entregues à camada de enlace
};

ResultadoFisicaTransmissora camadaFisicaTransmissora(const std::vector<int>& bits,
                                                     const Configuracao& configuracao);

ResultadoFisicaReceptora camadaFisicaReceptora(const std::vector<double>& sinalRecebido,
                                               const Configuracao& configuracao);

#endif
