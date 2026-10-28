/* =========================================================================
 * Arquivo: MeioComunicacao.cpp
 * Descrição: Implementação do meio de comunicação: ruído AWGN e a fila
 *            protegida que entrega o sinal da thread TX para a thread RX.
 * ========================================================================= */

#include "MeioComunicacao.hpp"

#include <stdexcept>
#include <utility>

/*
 * Função: adicionarRuidoAWGN
 * --------------------------
 * Adiciona a cada amostra de tensão um ruído n ~ Normal(media, desvioPadrao).
 * Com desvio-padrão 0, o ruído vale exatamente a média (deslocamento constante).
 */
std::vector<double> adicionarRuidoAWGN(const std::vector<double>& sinal, double media,
                                       double desvioPadrao, std::mt19937& gerador) {
    if (desvioPadrao < 0.0) {
        throw std::invalid_argument("O desvio-padrão do ruído não pode ser negativo");
    }

    std::vector<double> sinalComRuido;
    sinalComRuido.reserve(sinal.size());

    if (desvioPadrao == 0.0) {
        for (double amostra : sinal) sinalComRuido.push_back(amostra + media);
        return sinalComRuido;
    }

    std::normal_distribution<double> distribuicao(media, desvioPadrao);
    for (double amostra : sinal) sinalComRuido.push_back(amostra + distribuicao(gerador));
    return sinalComRuido;
}

MeioComunicacao::MeioComunicacao(double media, double desvio)
    : mediaRuido(media), desvioRuido(desvio), gerador(std::random_device{}()) {
    if (desvio < 0.0) {
        throw std::invalid_argument("O desvio-padrão do ruído não pode ser negativo");
    }
}

/*
 * Método: enviar
 * --------------
 * Chamado pela thread do transmissor. O ruído é somado na passagem pelo meio,
 * e o sinal resultante fica disponível para a thread do receptor.
 */
void MeioComunicacao::enviar(const std::vector<double>& sinal) {
    std::vector<double> sinalComRuido = adicionarRuidoAWGN(sinal, mediaRuido, desvioRuido, gerador);
    {
        std::lock_guard<std::mutex> bloqueio(trava);
        sinaisEmTransito.push(std::move(sinalComRuido));
    }
    sinalDisponivel.notify_one();
}

/*
 * Método: receber
 * ---------------
 * Chamado pela thread do receptor. Espera até que haja um sinal no meio.
 */
std::vector<double> MeioComunicacao::receber() {
    std::unique_lock<std::mutex> bloqueio(trava);
    sinalDisponivel.wait(bloqueio, [this] { return !sinaisEmTransito.empty(); });

    std::vector<double> sinal = std::move(sinaisEmTransito.front());
    sinaisEmTransito.pop();
    return sinal;
}
