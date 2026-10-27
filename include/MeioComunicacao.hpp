/* =========================================================================
 * Arquivo: MeioComunicacao.hpp
 * Descrição: Meio de comunicação que liga a thread do transmissor à thread
 *            do receptor (Figura 1). O sinal é transportado como valores de
 *            tensão (V) e recebe ruído gaussiano aditivo (AWGN) n(x, σ).
 * ========================================================================= */

#ifndef MEIO_COMUNICACAO_HPP
#define MEIO_COMUNICACAO_HPP

#include <condition_variable>
#include <mutex>
#include <queue>
#include <random>
#include <vector>

/*
 * Função: adicionarRuidoAWGN
 * Simula a degradação do canal somando a cada amostra (em volts) um valor
 * sorteado de uma distribuição normal com a média e o desvio-padrão dados.
 */
std::vector<double> adicionarRuidoAWGN(const std::vector<double>& sinal, double media,
                                       double desvioPadrao, std::mt19937& gerador);

/*
 * Classe: MeioComunicacao
 * -----------------------
 * Canal entre as threads TX e RX. O transmissor chama enviar(); o receptor
 * chama receber(), que espera até que um sinal tenha chegado ao meio.
 * O acesso à fila é protegido por mutex, porque as duas threads a usam.
 */
class MeioComunicacao {
public:
    MeioComunicacao(double mediaRuido, double desvioRuido);

    // [Transmissor] Coloca o sinal no meio, já com o ruído AWGN somado
    void enviar(const std::vector<double>& sinal);

    // [Receptor] Retira o próximo sinal do meio (bloqueia até haver um)
    std::vector<double> receber();

private:
    double mediaRuido;
    double desvioRuido;
    std::mt19937 gerador;

    std::mutex trava;
    std::condition_variable sinalDisponivel;
    std::queue<std::vector<double>> sinaisEmTransito;
};

#endif
