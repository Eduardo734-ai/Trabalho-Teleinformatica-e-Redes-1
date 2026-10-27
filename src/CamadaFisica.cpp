/* =========================================================================
 * Arquivo: CamadaFisica.cpp
 * Descrição: Implementação da camada física: modulação digital (banda-base),
 *            modulação por portadora e as rotinas da camada física
 *            transmissora e receptora. Os sinais são representados por
 *            amostras de tensão, em volts.
 * ========================================================================= */

#include "CamadaFisica.hpp"

#include <cmath>
#include <cstdlib>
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

// Bit representado por um nível NRZ-Polar (tensão positiva = 1)
int bitDoNivel(double nivel) {
    return nivel > 0.0 ? 1 : 0;
}

// Nível NRZ-Polar de um bit: 1 -> +1 V, 0 -> -1 V
double nivelDoBit(int bit) {
    return bit == 1 ? 1.0 : -1.0;
}

/*
 * 8PSK: fase (em radianos) associada a cada símbolo de 3 bits.
 * A ordem segue o código Gray: fases vizinhas diferem em apenas 1 bit.
 */
double fase8PSK(int simbolo) {
    static const double fasesGraus[8] = {0.0, 45.0, 225.0, 180.0, 315.0, 90.0, 270.0, 135.0};
    return fasesGraus[simbolo] * PI / 180.0;
}

/*
 * 32-QAM: constelação em cruz, a forma usual da 32-QAM. As componentes em
 * fase (I) e quadratura (Q) assumem os níveis {-5, -3, -1, 1, 3, 5} x 0,2 V,
 * formando uma grade 6 x 6 sem os 4 cantos (36 - 4 = 32 pontos).
 * O símbolo de 5 bits é o índice do ponto, lido linha a linha.
 */
struct PontoConstelacao {
    double I;
    double Q;
};

const std::vector<PontoConstelacao>& constelacao32QAM() {
    static const std::vector<PontoConstelacao> pontos = [] {
        const int niveis[6] = {-5, -3, -1, 1, 3, 5};
        std::vector<PontoConstelacao> lista;
        for (int q = 5; q >= -5; q -= 2) {
            for (int i : niveis) {
                if (std::abs(i) == 5 && std::abs(q) == 5) continue; // cantos removidos
                lista.push_back({0.2 * i, 0.2 * q});
            }
        }
        return lista;
    }();
    return pontos;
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
        I += sinal[inicio + static_cast<std::size_t>(j)] * cos(2.0 * PI * t);
        Q -= sinal[inicio + static_cast<std::size_t>(j)] * sin(2.0 * PI * t);
    }
    I *= 2.0 / AMOSTRAS_POR_SIMBOLO;
    Q *= 2.0 / AMOSTRAS_POR_SIMBOLO;
}

// Acrescenta ao sinal NRZ os níveis dos "quantidade" bits menos significativos de "simbolo"
void anexarSimboloNRZ(std::vector<double>& sinalNRZ, int simbolo, int quantidade) {
    for (int j = quantidade - 1; j >= 0; j--) sinalNRZ.push_back(nivelDoBit((simbolo >> j) & 1));
}

} // namespace

/* =========================================================================
 * MODULAÇÃO DIGITAL (BANDA-BASE)
 * ========================================================================= */

/*
 * Funções de Modulação Banda-Base: NRZ-Polar
 * ------------------------------------------
 * Mapeia o bit 1 para tensão positiva (+1 V) e o bit 0 para tensão negativa (-1 V).
 * O receptor decide pelo sinal da tensão (limiar em 0 V).
 */
std::vector<double> codificarNRZPolar(const std::vector<int>& bits) {
    std::vector<double> sinal;
    for (int bit : bits) sinal.push_back(nivelDoBit(bit));
    return sinal;
}

std::vector<int> decodificarNRZPolar(const std::vector<double>& sinal) {
    std::vector<int> bits;
    for (double valor : sinal) bits.push_back(bitDoNivel(valor));
    return bits;
}

/*
 * Funções de Modulação Banda-Base: Manchester
 * -------------------------------------------
 * Garante uma transição no meio do tempo de bit para sincronização.
 * Bit 0: transição de -1 V para +1 V.
 * Bit 1: transição de +1 V para -1 V.
 * O receptor compara as duas metades de cada bit.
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
    for (std::size_t i = 0; i + 1 < sinal.size(); i += 2) {
        bits.push_back(sinal[i] < sinal[i + 1] ? 0 : 1);
    }
    return bits;
}

/*
 * Funções de Modulação Banda-Base: Bipolar (AMI)
 * ----------------------------------------------
 * Bit 0 é representado por 0 V. Bit 1 alterna a sua polaridade a cada ocorrência.
 * O receptor considera bit 1 qualquer amostra com |tensão| >= 0,5 V.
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

/* =========================================================================
 * MODULAÇÃO POR PORTADORA
 * ========================================================================= */

/*
 * Funções de Modulação por Portadora: ASK (Amplitude Shift Keying)
 * ----------------------------------------------------------------
 * Bit 1: portadora com amplitude de 1 V; bit 0: ausência de portadora (0 V).
 * O demodulador estima a amplitude por correlação com a portadora e compara
 * com o limiar de 0,5 V.
 */
std::vector<double> modularASK(const std::vector<double>& sinalNRZ) {
    std::vector<double> sinal;
    const double amplitude = 1.0;

    for (double nivel : sinalNRZ) {
        const int bit = bitDoNivel(nivel);
        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            sinal.push_back(bit == 1 ? amplitude * sin(2.0 * PI * instante(j)) : 0.0);
        }
    }
    return sinal;
}

std::vector<double> demodularASK(const std::vector<double>& sinal) {
    std::vector<double> sinalNRZ;
    const double limiar = 0.5;

    for (std::size_t i = 0; i + AMOSTRAS_POR_SIMBOLO <= sinal.size(); i += AMOSTRAS_POR_SIMBOLO) {
        double correlacao = 0.0;
        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            correlacao += sinal[i + static_cast<std::size_t>(j)] * sin(2.0 * PI * instante(j));
        }
        correlacao *= 2.0 / AMOSTRAS_POR_SIMBOLO;
        sinalNRZ.push_back(nivelDoBit(correlacao > limiar ? 1 : 0));
    }
    return sinalNRZ;
}

/*
 * Funções de Modulação por Portadora: FSK (Frequency Shift Keying)
 * ----------------------------------------------------------------
 * Bit 0: 1 ciclo da portadora por bit; bit 1: 2 ciclos por bit.
 * O demodulador correlaciona com as duas frequências e escolhe a maior.
 */
std::vector<double> modularFSK(const std::vector<double>& sinalNRZ) {
    std::vector<double> sinal;
    const double amplitude = 1.0;

    for (double nivel : sinalNRZ) {
        const double frequencia = bitDoNivel(nivel) == 0 ? FREQUENCIA_BIT0 : FREQUENCIA_BIT1;
        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            sinal.push_back(amplitude * sin(2.0 * PI * frequencia * instante(j)));
        }
    }
    return sinal;
}

std::vector<double> demodularFSK(const std::vector<double>& sinal) {
    std::vector<double> sinalNRZ;

    for (std::size_t i = 0; i + AMOSTRAS_POR_SIMBOLO <= sinal.size(); i += AMOSTRAS_POR_SIMBOLO) {
        double correlacao0 = 0.0;
        double correlacao1 = 0.0;

        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            const double amostra = sinal[i + static_cast<std::size_t>(j)];
            correlacao0 += amostra * sin(2.0 * PI * FREQUENCIA_BIT0 * instante(j));
            correlacao1 += amostra * sin(2.0 * PI * FREQUENCIA_BIT1 * instante(j));
        }
        sinalNRZ.push_back(nivelDoBit(correlacao0 > correlacao1 ? 0 : 1));
    }
    return sinalNRZ;
}

/*
 * Funções de Modulação por Portadora: 8PSK (Phase Shift Keying)
 * -------------------------------------------------------------
 * Agrupa os bits de 3 em 3 para formar 8 símbolos diferentes, alterando
 * apenas a fase da portadora (amplitude constante de 1 V).
 */
std::vector<double> modular8PSK(const std::vector<double>& sinalNRZ) {
    std::vector<double> sinal;
    const double amplitude = 1.0;

    for (std::size_t i = 0; i + 2 < sinalNRZ.size(); i += 3) {
        const int simbolo = bitDoNivel(sinalNRZ[i]) * 4 + bitDoNivel(sinalNRZ[i + 1]) * 2 +
                            bitDoNivel(sinalNRZ[i + 2]);
        const double fase = fase8PSK(simbolo);

        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            sinal.push_back(amplitude * cos(2.0 * PI * instante(j) + fase));
        }
    }
    return sinal;
}

std::vector<double> demodular8PSK(const std::vector<double>& sinal) {
    std::vector<double> sinalNRZ;

    for (std::size_t i = 0; i + AMOSTRAS_POR_SIMBOLO <= sinal.size(); i += AMOSTRAS_POR_SIMBOLO) {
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
        anexarSimboloNRZ(sinalNRZ, simboloRecebido, 3);
    }
    return sinalNRZ;
}

/*
 * Funções de Modulação por Portadora: 32-QAM
 * ------------------------------------------
 * Agrupa os bits de 5 em 5. Cada símbolo define as amplitudes das componentes
 * em fase (I, cosseno) e em quadratura (Q, seno) da portadora.
 * O demodulador recupera I e Q e escolhe o ponto mais próximo da constelação.
 */
std::vector<double> modular32QAM(const std::vector<double>& sinalNRZ) {
    std::vector<double> sinal;
    const std::vector<PontoConstelacao>& constelacao = constelacao32QAM();

    for (std::size_t i = 0; i + 4 < sinalNRZ.size(); i += 5) {
        int simbolo = 0;
        for (std::size_t j = 0; j < 5; j++) simbolo = (simbolo << 1) | bitDoNivel(sinalNRZ[i + j]);

        const PontoConstelacao& ponto = constelacao[static_cast<std::size_t>(simbolo)];
        for (int j = 0; j < AMOSTRAS_POR_SIMBOLO; j++) {
            const double t = instante(j);
            sinal.push_back(ponto.I * cos(2.0 * PI * t) - ponto.Q * sin(2.0 * PI * t));
        }
    }
    return sinal;
}

std::vector<double> demodular32QAM(const std::vector<double>& sinal) {
    std::vector<double> sinalNRZ;
    const std::vector<PontoConstelacao>& constelacao = constelacao32QAM();

    for (std::size_t i = 0; i + AMOSTRAS_POR_SIMBOLO <= sinal.size(); i += AMOSTRAS_POR_SIMBOLO) {
        double componenteI = 0.0, componenteQ = 0.0;
        componentesIQ(sinal, i, componenteI, componenteQ);

        // Decisão pelo ponto da constelação mais próximo (menor distância euclidiana)
        double menorDistancia = 1e100;
        int simboloRecebido = 0;

        for (std::size_t simbolo = 0; simbolo < constelacao.size(); simbolo++) {
            const double dI = componenteI - constelacao[simbolo].I;
            const double dQ = componenteQ - constelacao[simbolo].Q;
            const double distancia = dI * dI + dQ * dQ;
            if (distancia < menorDistancia) {
                menorDistancia = distancia;
                simboloRecebido = static_cast<int>(simbolo);
            }
        }
        anexarSimboloNRZ(sinalNRZ, simboloRecebido, 5);
    }
    return sinalNRZ;
}

/* =========================================================================
 * CAMADA FÍSICA TRANSMISSORA E RECEPTORA
 * ========================================================================= */

/*
 * Função: camadaFisicaTransmissora
 * --------------------------------
 * [Transmissor] Converte o fluxo de quadros em sinal elétrico.
 *   - Sem portadora: o codificador banda-base escolhido gera o sinal do meio.
 *   - Com portadora: o codificador entrega o sinal NRZ-Polar ao modulador
 *     (Figura 1), e o sinal modulado é o que vai para o meio. O 8PSK e o
 *     32-QAM recebem bits 0 extras para completar o último símbolo; o
 *     receptor os ignora, porque eles ficam depois do último quadro.
 */
ResultadoFisicaTransmissora camadaFisicaTransmissora(const std::vector<int>& bits,
                                                     const Configuracao& configuracao) {
    ResultadoFisicaTransmissora resultado;
    resultado.bits = bits;

    if (configuracao.modulacao == TipoModulacao::NENHUMA) {
        switch (configuracao.codificacao) {
            case TipoCodificacao::NRZ_POLAR: resultado.sinalBandaBase = codificarNRZPolar(bits); break;
            case TipoCodificacao::MANCHESTER: resultado.sinalBandaBase = codificarManchester(bits); break;
            case TipoCodificacao::BIPOLAR: resultado.sinalBandaBase = codificarBipolar(bits); break;
        }
        resultado.sinalTransmitido = resultado.sinalBandaBase;
        return resultado;
    }

    std::size_t bitsPorSimbolo = 1;
    if (configuracao.modulacao == TipoModulacao::PSK8) bitsPorSimbolo = 3;
    if (configuracao.modulacao == TipoModulacao::QAM32) bitsPorSimbolo = 5;

    while (resultado.bits.size() % bitsPorSimbolo != 0) {
        resultado.bits.push_back(0);
        resultado.bitsPreenchimento++;
    }

    resultado.sinalBandaBase = codificarNRZPolar(resultado.bits);
    switch (configuracao.modulacao) {
        case TipoModulacao::ASK: resultado.sinalModulado = modularASK(resultado.sinalBandaBase); break;
        case TipoModulacao::FSK: resultado.sinalModulado = modularFSK(resultado.sinalBandaBase); break;
        case TipoModulacao::PSK8: resultado.sinalModulado = modular8PSK(resultado.sinalBandaBase); break;
        case TipoModulacao::QAM32: resultado.sinalModulado = modular32QAM(resultado.sinalBandaBase); break;
        case TipoModulacao::NENHUMA: break;
    }
    resultado.sinalTransmitido = resultado.sinalModulado;
    return resultado;
}

/*
 * Função: camadaFisicaReceptora
 * -----------------------------
 * [Receptor] Recupera os bits a partir do sinal recebido do meio.
 *   - Sem portadora: decodificador banda-base escolhido.
 *   - Com portadora: o demodulador recupera o sinal NRZ-Polar e o
 *     decodificador NRZ o converte em bits.
 */
ResultadoFisicaReceptora camadaFisicaReceptora(const std::vector<double>& sinalRecebido,
                                               const Configuracao& configuracao) {
    ResultadoFisicaReceptora resultado;
    resultado.sinalRecebido = sinalRecebido;

    if (configuracao.modulacao == TipoModulacao::NENHUMA) {
        resultado.sinalBandaBase = sinalRecebido;
        switch (configuracao.codificacao) {
            case TipoCodificacao::NRZ_POLAR: resultado.bits = decodificarNRZPolar(sinalRecebido); break;
            case TipoCodificacao::MANCHESTER: resultado.bits = decodificarManchester(sinalRecebido); break;
            case TipoCodificacao::BIPOLAR: resultado.bits = decodificarBipolar(sinalRecebido); break;
        }
        return resultado;
    }

    switch (configuracao.modulacao) {
        case TipoModulacao::ASK: resultado.sinalBandaBase = demodularASK(sinalRecebido); break;
        case TipoModulacao::FSK: resultado.sinalBandaBase = demodularFSK(sinalRecebido); break;
        case TipoModulacao::PSK8: resultado.sinalBandaBase = demodular8PSK(sinalRecebido); break;
        case TipoModulacao::QAM32: resultado.sinalBandaBase = demodular32QAM(sinalRecebido); break;
        case TipoModulacao::NENHUMA: break;
    }
    resultado.bits = decodificarNRZPolar(resultado.sinalBandaBase);
    return resultado;
}
