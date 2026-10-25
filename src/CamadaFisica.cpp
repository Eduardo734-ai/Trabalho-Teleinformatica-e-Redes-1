/* =========================================================================
 * Ficheiro: CamadaFisica.cpp
 * Descrição: Implementação da camada física. Contém as técnicas de modulação
 *            digital (banda-base) e por portadora, bem como a simulação do 
 *            meio de comunicação com adição de Ruído Branco Gaussiano (AWGN).
 * ========================================================================= */

#include "CamadaFisica.hpp"
#include <cmath>
#include <random>
#include <stdexcept>

/* 
 * Funções de Modulação Banda-Base: NRZ-Polar
 * ------------------------------------------
 * Mapeia o bit 1 para tensão positiva (+1.0V) e o bit 0 para tensão negativa (-1.0V).
 */
std::vector<double> codificarNRZPolar(const std::vector<int>& bits) {
    std::vector<double> sinal;
    for (int bit : bits) {
        sinal.push_back(bit == 1 ? 1.0 : -1.0);
    }
    return sinal;
}

std::vector<int> decodificarNRZPolar(const std::vector<double>& sinal) {
    std::vector<int> bits;
    for (double valor : sinal) {
        bits.push_back(valor > 0.0 ? 1 : 0);
    }
    return bits;
}

/* 
 * Funções de Modulação Banda-Base: Manchester
 * -------------------------------------------
 * Garante uma transição no meio do tempo de bit para sincronização.
 * Bit 0: transição de -1.0V para +1.0V.
 * Bit 1: transição de +1.0V para -1.0V.
 */
std::vector<double> codificarManchester(const std::vector<int>& bits) {
    std::vector<double> sinal;
    for (int bit : bits) {
        if (bit == 0) {
            sinal.push_back(-1.0);
            sinal.push_back(1.0);
        } else {
            sinal.push_back(1.0);
            sinal.push_back(-1.0);
        }
    }
    return sinal;
}

std::vector<int> decodificarManchester(const std::vector<double>& sinal) {
    std::vector<int> bits;
    for (size_t i = 0; i + 1 < sinal.size(); i += 2) {
        bits.push_back(sinal[i] < sinal[i + 1] ? 0 : 1);
    }
    return bits;
}

/* 
 * Funções de Modulação Banda-Base: Bipolar (AMI)
 * ----------------------------------------------
 * Bit 0 é representado por 0V. Bit 1 alterna a sua polaridade a cada ocorrência.
 */
std::vector<double> codificarBipolar(const std::vector<int>& bits) {
    std::vector<double> sinal;
    double polaridade = 1.0;

    for (int bit : bits) {
        if (bit == 0) {
            sinal.push_back(0.0);
        } else {
            sinal.push_back(polaridade);
            polaridade = -polaridade;
        }
    }
    return sinal;
}

std::vector<int> decodificarBipolar(const std::vector<double>& sinal) {
    std::vector<int> bits;
    const double limiar = 0.5;

    for (double amostra : sinal) {
        bits.push_back((amostra > -limiar && amostra < limiar) ? 0 : 1);
    }
    return bits;
}

/* 
 * Funções de Modulação por Portadora: ASK (Amplitude Shift Keying)
 * ----------------------------------------------------------------
 * Varia a amplitude de uma onda sinusoidal. Bit 1 tem amplitude máxima, bit 0 anula o sinal.
 */
std::vector<double> modularASK(const std::vector<int>& bits) {
    std::vector<double> sinal;
    const double amplitude = 1.0;
    const int amostraPorBit = 20;
    const double pi = 3.141592653589793;

    for (int bit : bits) {
        for (int i = 0; i < amostraPorBit; i++) {
            double t = static_cast<double>(i) / amostraPorBit;
            sinal.push_back(bit == 1 ? amplitude * sin(2.0 * pi * t) : 0.0);
        }
    }
    return sinal;
}

std::vector<int> demodularASK(const std::vector<double>& sinal) {
    std::vector<int> bits;
    const int amostrasPorBit = 20;
    const double pi = 3.141592653589793;
    const double limiar = 0.5;

    for (std::size_t i = 0; i + amostrasPorBit <= sinal.size(); i += amostrasPorBit) {
        double correlacao = 0.0;
        for (int j = 0; j < amostrasPorBit; j++) {
            double t = static_cast<double>(j) / amostrasPorBit;
            correlacao += sinal[i + j] * sin(2.0 * pi * t);
        }
        correlacao *= 2.0 / amostrasPorBit;
        bits.push_back(correlacao > limiar ? 1 : 0);
    }
    return bits;
}

/* 
 * Funções de Modulação por Portadora: FSK (Frequency Shift Keying)
 * ----------------------------------------------------------------
 * Utiliza frequências distintas para representar os bits 0 e 1.
 */
std::vector<double> modularFSK(const std::vector<int>& bits) {
    std::vector<double> sinal;
    const double amplitude = 1.0;
    const int amostrasPorBit = 20;
    const double pi = 3.141592653589793;
    const double frequencia0 = 1.0;
    const double frequencia1 = 2.0;

    for (int bit : bits) {
        for (int i = 0; i < amostrasPorBit; i++) {
            double t = static_cast<double>(i) / amostrasPorBit;
            double frequenciaAtiva = (bit == 0) ? frequencia0 : frequencia1;
            sinal.push_back(amplitude * sin(2.0 * pi * frequenciaAtiva * t));
        }
    }
    return sinal;
}

std::vector<int> demodularFSK(const std::vector<double>& sinal) {
    std::vector<int> bits;
    const int amostrasPorBit = 20;
    const double pi = 3.141592653589793;
    const double frequencia0 = 1.0;
    const double frequencia1 = 2.0;

    for (size_t i = 0; i + amostrasPorBit <= sinal.size(); i += amostrasPorBit) {
        double correlacao0 = 0.0;
        double correlacao1 = 0.0;

        for (int j = 0; j < amostrasPorBit; j++) {
            double t = static_cast<double>(j) / amostrasPorBit;
            correlacao0 += sinal[i + j] * sin(2.0 * pi * frequencia0 * t);
            correlacao1 += sinal[i + j] * sin(2.0 * pi * frequencia1 * t);
        }
        bits.push_back(correlacao0 > correlacao1 ? 0 : 1);
    }
    return bits;
}

/* 
 * Funções de Modulação por Portadora: 8PSK (Phase Shift Keying)
 * -------------------------------------------------------------
 * Agrupa os bits de 3 em 3 para formar 8 símbolos diferentes, alterando
 * apenas a fase da portadora de acordo com o símbolo.
 */
std::vector<double> modular8PSK(const std::vector<int>& bits) {
    std::vector<double> sinal;
    const double amplitude = 1.0;
    const int amostraPorSimbolo = 20;
    const double pi = 3.141592653589793;
    const double fases[8] = {0.0, 45.0, 225.0, 180.0, 315.0, 90.0, 270.0, 135.0};

    for (size_t i = 0; i + 2 < bits.size(); i += 3) {
        int simbolo = bits[i] * 4 + bits[i + 1] * 2 + bits[i + 2];
        double fase = fases[simbolo] * pi / 180.0;

        for (int j = 0; j < amostraPorSimbolo; j++) {
            double t = static_cast<double>(j) / amostraPorSimbolo;
            sinal.push_back(amplitude * cos(2.0 * pi * t + fase));
        }
    }
    return sinal;
}

std::vector<int> demodular8PSK(const std::vector<double>& sinal) {
    std::vector<int> bits;
    const int amostrasPorSimbolo = 20;
    const double pi = 3.141592653589793;
    const double fases[8] = {0.0, 45.0, 225.0, 180.0, 315.0, 90.0, 270.0, 135.0};

    for (size_t i = 0; i + amostrasPorSimbolo <= sinal.size(); i += amostrasPorSimbolo) {
        double componenteI = 0.0;
        double componenteQ = 0.0;

        for (int j = 0; j < amostrasPorSimbolo; j++) {
            double t = static_cast<double>(j) / amostrasPorSimbolo;
            componenteI += sinal[i + j] * cos(2.0 * pi * t);
            componenteQ -= sinal[i + j] * sin(2.0 * pi * t);
        }

        double maiorCorrelacao = -1e100;
        int simboloRecebido = 0;

        for (int simbolo = 0; simbolo < 8; simbolo++) {
            double fase = fases[simbolo] * pi / 180.0;
            double correlacao = componenteI * cos(fase) + componenteQ * sin(fase);

            if (correlacao > maiorCorrelacao) {
                maiorCorrelacao = correlacao;
                simboloRecebido = simbolo;
            }
        }
        bits.push_back((simboloRecebido >> 2) & 1);
        bits.push_back((simboloRecebido >> 1) & 1);
        bits.push_back(simboloRecebido & 1);
    }
    return bits;
}

/* 
 * Funções de Modulação por Portadora: 32-QAM
 * ------------------------------------------
 * Agrupa os bits de 5 em 5. Modula os dados variando de forma combinada
 * a amplitude e a fase das componentes Em-Fase (I) e Quadratura (Q).
 */
std::vector<double> modular32QAM(const std::vector<int>& bits) {
    std::vector<double> sinal;
    const int amostraPorSimbolo = 20;
    const double pi = 3.141592653589793;

    for (size_t i = 0; i + 4 < bits.size(); i += 5) {
        int simbolo = 0;
        for (int j = 0; j < 5; j++) simbolo = (simbolo << 1) | bits[i + j];
        
        double I = 0.0, Q = 0.0;
        if (simbolo < 4) {
            I = (simbolo & 1) ? 0.25 : -0.25;
            Q = (simbolo & 2) ? 0.25 : -0.25;
        } else if (simbolo < 16) {
            int posicao = simbolo - 4;
            double angulo = 2.0 * pi * posicao / 12.0;
            I = 0.65 * cos(angulo);
            Q = 0.65 * sin(angulo);
        } else {
            int posicao = simbolo - 16;
            double angulo = 2.0 * pi * posicao / 16.0;
            I = cos(angulo);
            Q = sin(angulo);
        }

        for (int j = 0; j < amostraPorSimbolo; j++) {
            double t = static_cast<double>(j) / amostraPorSimbolo;
            sinal.push_back(I * cos(2.0 * pi * t) - Q * sin(2.0 * pi * t));
        }
    }
    return sinal;
}

std::vector<int> demodular32QAM(const std::vector<double>& sinal) {
    std::vector<int> bits;
    const int amostrasPorSimbolo = 20;
    const double pi = 3.141592653589793;

    for (size_t i = 0; i + amostrasPorSimbolo <= sinal.size(); i += amostrasPorSimbolo) {
        double componenteI = 0.0, componenteQ = 0.0;
        
        for (int j = 0; j < amostrasPorSimbolo; j++) {
            double t = static_cast<double>(j) / amostrasPorSimbolo;
            componenteI += sinal[i + j] * cos(2.0 * pi * t);
            componenteQ -= sinal[i + j] * sin(2.0 * pi * t);
        }
        componenteI *= 2.0 / amostrasPorSimbolo;
        componenteQ *= 2.0 / amostrasPorSimbolo;
        
        double menorDistancia = 1e100;
        int simboloRecebido = 0;

        for (int simbolo = 0; simbolo < 32; simbolo++) {
            double I = 0.0, Q = 0.0;

            if (simbolo < 4) {
                I = (simbolo & 1) ? 0.25 : -0.25;
                Q = (simbolo & 2) ? 0.25 : -0.25;
            } else if (simbolo < 16) {
                int posicao = simbolo - 4;
                double angulo = 2.0 * pi * posicao / 12.0;
                I = 0.65 * cos(angulo);
                Q = 0.65 * sin(angulo);
            } else {
                int posicao = simbolo - 16;
                double angulo = 2.0 * pi * posicao / 16.0;
                I = cos(angulo);
                Q = sin(angulo);
            }

            double distancia = (componenteI - I) * (componenteI - I) + (componenteQ - Q) * (componenteQ - Q);
            if (distancia < menorDistancia) {
                menorDistancia = distancia;
                simboloRecebido = simbolo;
            }
        }
        for (int j = 4; j >= 0; j--) bits.push_back((simboloRecebido >> j) & 1);
    }
    return bits;
}

/* 
 * Função: adicionarRuidoAWGN
 * --------------------------
 * Emulação do meio de comunicação. Adiciona interferência gerada a partir
 * de uma variável aleatória com distribuição normal (Gaussiana) aos
 * valores elétricos (V/W) originais do sinal transmitido.
 */
std::vector<double> adicionarRuidoAWGN(const std::vector<double>& sinal, double media, double desvioPadrao) {
    if (desvioPadrao < 0.0) {
        throw std::invalid_argument("O desvio-padrao nao pode ser negativo");
    }

    std::vector<double> sinalComRuido;
    std::random_device dispositivo;
    std::mt19937 gerador(dispositivo());
    std::normal_distribution<double> distribuicao(media, desvioPadrao == 0.0 ? 1.0 : desvioPadrao);

    for (double amostra : sinal) {
        double ruido = (desvioPadrao == 0.0) ? media : distribuicao(gerador);
        sinalComRuido.push_back(amostra + ruido);
    }
    return sinalComRuido;
}