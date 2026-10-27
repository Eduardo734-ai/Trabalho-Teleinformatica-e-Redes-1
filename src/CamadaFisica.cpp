/* =========================================================================
 * Ficheiro: CamadaFisica.cpp
 * Descrição: Implementação da camada física. Contém as técnicas de modulação
 *            digital (banda-base) e por portadora, bem como a simulação do
 *            meio de comunicação com a adição de Ruído Branco Gaussiano (AWGN).
 * ========================================================================= */

#include "CamadaFisica.hpp"
#include <cmath>
#include <random>
#include <stdexcept>

/*
 * Constantes e funções auxiliares compartilhadas pelas modulações por portadora.
 * Ficam num namespace anônimo porque só são usadas dentro deste arquivo.
 */
namespace {

const double PI = 3.141592653589793;

// Cada bit (ASK/FSK) ou símbolo (8PSK/32-QAM) é representado por 20 amostras,
// correspondentes a um período completo da portadora.
const int AMOSTRAS_POR_SIMBOLO = 20;

// FSK: ciclos da portadora por bit para representar 0 e 1
const double FREQUENCIA_BIT0 = 1.0;
const double FREQUENCIA_BIT1 = 2.0;

// Instante normalizado (0 <= t < 1) da amostra j dentro do símbolo
double instante(int j) {
    return static_cast<double>(j) / AMOSTRAS_POR_SIMBOLO;
}

/*
 * 8PSK: fase (em graus) associada a cada símbolo de 3 bits.
 * A ordem segue o código Gray: fases vizinhas diferem em apenas 1 bit.
 */
double fase8PSK(int simbolo) {
    static const double fases[8] = {0.0, 45.0, 225.0, 180.0, 315.0, 90.0, 270.0, 135.0};
    return fases[simbolo] * PI / 180.0;
}

/*
 * 32-QAM: componentes em fase (I) e quadratura (Q) de cada símbolo de 5 bits.
 * Constelação própria com 32 pontos em três anéis:
 *   - símbolos 0 a 3: quatro pontos internos (±0,25; ±0,25);
 *   - símbolos 4 a 15: doze pontos no anel intermediário (raio 0,65);
 *   - símbolos 16 a 31: dezesseis pontos no anel externo (raio 1,0).
 */
void ponto32QAM(int simbolo, double& I, double& Q) {
    if (simbolo < 4) {
        I = (simbolo & 1) ? 0.25 : -0.25;
        Q = (simbolo & 2) ? 0.25 : -0.25;
    } else if (simbolo < 16) {
        const double angulo = 2.0 * PI * (simbolo - 4) / 12.0;
        I = 0.65 * cos(angulo);
        Q = 0.65 * sin(angulo);
    } else {
        const double angulo = 2.0 * PI * (simbolo - 16) / 16.0;
        I = cos(angulo);
        Q = sin(angulo);
    }
}

/*
 * Demodulação coerente: correlaciona as amostras de um símbolo com as
 * portadoras de referência cos(2πt) e -sin(2πt), obtendo as componentes I e Q.
 * O fator 2/N normaliza o resultado para a amplitude original.
 */
void componentesIQ(const std::vector<double>& sinal, std::size_t inicio, double& I, double& Q) {
    I = 0.0;
    Q = 0.0;
    for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
        const double t = instante(j);
        I += sinal[inicio + j] * cos(2.0 * PI * t);
        Q -= sinal[inicio + j] * sin(2.0 * PI * t);
    }
    I *= 2.0 / AMOSTRAS_POR_SIMBOLO;
    Q *= 2.0 / AMOSTRAS_POR_SIMBOLO;
}

} // namespace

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

    for (int bit : bits) {
        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            sinal.push_back(bit == 1 ? amplitude * sin(2.0 * PI * instante(j)) : 0.0);
        }
    }
    return sinal;
}

std::vector<int> demodularASK(const std::vector<double>& sinal) {
    std::vector<int> bits;
    const double limiar = 0.5;

    for (std::size_t i = 0; i + AMOSTRAS_POR_SIMBOLO <= sinal.size(); i += AMOSTRAS_POR_SIMBOLO) {
        // Correlação com a portadora: estima a amplitude recebida no intervalo do bit
        double correlacao = 0.0;
        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            correlacao += sinal[i + j] * sin(2.0 * PI * instante(j));
        }
        correlacao *= 2.0 / AMOSTRAS_POR_SIMBOLO;
        bits.push_back(correlacao > limiar ? 1 : 0);
    }
    return bits;
}

/*
 * Funções de Modulação por Portadora: FSK (Frequency Shift Keying)
 * ----------------------------------------------------------------
 * Utiliza frequências distintas para representar os bits 0 e 1
 * (1 e 2 ciclos da portadora por bit).
 */
std::vector<double> modularFSK(const std::vector<int>& bits) {
    std::vector<double> sinal;
    const double amplitude = 1.0;

    for (int bit : bits) {
        const double frequencia = (bit == 0) ? FREQUENCIA_BIT0 : FREQUENCIA_BIT1;
        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            sinal.push_back(amplitude * sin(2.0 * PI * frequencia * instante(j)));
        }
    }
    return sinal;
}

std::vector<int> demodularFSK(const std::vector<double>& sinal) {
    std::vector<int> bits;

    for (size_t i = 0; i + AMOSTRAS_POR_SIMBOLO <= sinal.size(); i += AMOSTRAS_POR_SIMBOLO) {
        // Correlação com as duas frequências: vence a de maior energia
        double correlacao0 = 0.0;
        double correlacao1 = 0.0;

        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            correlacao0 += sinal[i + j] * sin(2.0 * PI * FREQUENCIA_BIT0 * instante(j));
            correlacao1 += sinal[i + j] * sin(2.0 * PI * FREQUENCIA_BIT1 * instante(j));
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

    for (size_t i = 0; i + 2 < bits.size(); i += 3) {
        const int simbolo = bits[i] * 4 + bits[i + 1] * 2 + bits[i + 2];
        const double fase = fase8PSK(simbolo);

        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            sinal.push_back(amplitude * cos(2.0 * PI * instante(j) + fase));
        }
    }
    return sinal;
}

std::vector<int> demodular8PSK(const std::vector<double>& sinal) {
    std::vector<int> bits;

    for (size_t i = 0; i + AMOSTRAS_POR_SIMBOLO <= sinal.size(); i += AMOSTRAS_POR_SIMBOLO) {
        double componenteI = 0.0;
        double componenteQ = 0.0;
        componentesIQ(sinal, i, componenteI, componenteQ);

        // Escolhe a fase de referência com maior correlação com (I, Q)
        double maiorCorrelacao = -1e100;
        int simboloRecebido = 0;

        for (int simbolo = 0; simbolo < 8; simbolo++) {
            const double fase = fase8PSK(simbolo);
            const double correlacao = componenteI * cos(fase) + componenteQ * sin(fase);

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

    for (size_t i = 0; i + 4 < bits.size(); i += 5) {
        int simbolo = 0;
        for (int j = 0; j < 5; j++) simbolo = (simbolo << 1) | bits[i + j];

        double I = 0.0, Q = 0.0;
        ponto32QAM(simbolo, I, Q);

        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            const double t = instante(j);
            sinal.push_back(I * cos(2.0 * PI * t) - Q * sin(2.0 * PI * t));
        }
    }
    return sinal;
}

std::vector<int> demodular32QAM(const std::vector<double>& sinal) {
    std::vector<int> bits;

    for (size_t i = 0; i + AMOSTRAS_POR_SIMBOLO <= sinal.size(); i += AMOSTRAS_POR_SIMBOLO) {
        double componenteI = 0.0, componenteQ = 0.0;
        componentesIQ(sinal, i, componenteI, componenteQ);

        // Decisão pelo ponto da constelação mais próximo (menor distância euclidiana)
        double menorDistancia = 1e100;
        int simboloRecebido = 0;

        for (int simbolo = 0; simbolo < 32; simbolo++) {
            double I = 0.0, Q = 0.0;
            ponto32QAM(simbolo, I, Q);

            const double distancia = (componenteI - I) * (componenteI - I) +
                                     (componenteQ - Q) * (componenteQ - Q);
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
