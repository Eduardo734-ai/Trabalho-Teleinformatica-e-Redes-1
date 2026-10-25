/* =========================================================================
 * Ficheiro: CamadaFisica.hpp
 * Descrição: Declarações das funções da camada física. Inclui as técnicas
 *            de codificação/modulação e a simulação do meio de comunicação
 *            com a adição de ruído AWGN.
 * ========================================================================= */

#ifndef CAMADA_FISICA_HPP
#define CAMADA_FISICA_HPP

#include <vector>

/* 
 * =========================================================================
 * MODULAÇÃO DIGITAL (BANDA-BASE)
 * Converte diretamente o fluxo de bits em sinais elétricos e vice-versa.
 * ========================================================================= 
 */

// NRZ-Polar: '1' -> Tensão positiva, '0' -> Tensão negativa
std::vector<double> codificarNRZPolar(const std::vector<int>& bits);
std::vector<int> decodificarNRZPolar(const std::vector<double>& sinal);

// Manchester: Transição no meio do tempo de bit
std::vector<double> codificarManchester(const std::vector<int>& bits);
std::vector<int> decodificarManchester(const std::vector<double>& sinal);

// Bipolar (AMI): '0' -> zero, '1' -> alterna polaridade
std::vector<double> codificarBipolar(const std::vector<int>& bits);
std::vector<int> decodificarBipolar(const std::vector<double>& sinal);


/* 
 * =========================================================================
 * MODULAÇÃO POR PORTADORA
 * Modula os dados variando as propriedades (amplitude, frequência ou fase)
 * de uma onda portadora contínua.
 * ========================================================================= 
 */

// Amplitude Shift Keying (ASK)
std::vector<double> modularASK(const std::vector<int>& bits);
std::vector<int> demodularASK(const std::vector<double>& sinal);

// Frequency Shift Keying (FSK)
std::vector<double> modularFSK(const std::vector<int>& bits);
std::vector<int> demodularFSK(const std::vector<double>& sinal);

// Phase Shift Keying (8PSK) - Agrupa de 3 em 3 bits
std::vector<double> modular8PSK(const std::vector<int>& bits);
std::vector<int> demodular8PSK(const std::vector<double>& sinal);

// Quadrature Amplitude Modulation (32-QAM) - Agrupa de 5 em 5 bits
std::vector<double> modular32QAM(const std::vector<int>& bits);
std::vector<int> demodular32QAM(const std::vector<double>& sinal);


/* 
 * =========================================================================
 * MEIO DE COMUNICAÇÃO
 * ========================================================================= 
 */

/* 
 * Função: adicionarRuidoAWGN
 * Simula a degradação do canal adicionando ruído gaussiano (normal) ao sinal.
 * 
 * Parâmetros:
 *   - sinal: Vetor de double com o sinal modulado (V/W).
 *   - media: Média da distribuição normal.
 *   - desvioPadrao: Desvio-padrão (intensidade do ruído).
 */
std::vector<double> adicionarRuidoAWGN(const std::vector<double>& sinal, double media, double desvioPadrao);

#endif