/* =========================================================================
 * Ficheiro: Transmissao.cpp
 * Descrição: Implementa o fluxo de integração vertical da simulação.
 *            Orquestra a passagem dos dados desde a camada de aplicação,
 *            passando pelo enlace (enquadramento e controlo de erros),
 *            camada física (modulação), meio com ruído, e processo inverso.
 * ========================================================================= */

#include "Transmissao.hpp"
#include "Aplicacao.hpp"
#include "CamadaFisica.hpp"
#include "CamadaEnlace.hpp"

#include <stdexcept>
#include <vector>
#include <utility>
#include <string>

/* 
 * Função: transmitirComDetalhes
 * -----------------------------
 * Simula a transmissão completa de uma mensagem, guardando o estado dos sinais
 * originais e recebidos para que a Interface Gráfica (GTK) os possa desenhar.
 * Orquestra as camadas na ordem: Aplicação -> Enlace -> Física -> Canal -> 
 * Física -> Enlace -> Aplicação.
 */
ResultadoTransmissao transmitirComDetalhes(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
) {
    // [TRANSMISSOR]: Camada de Aplicação
    std::vector<int> bits = textoParaBits(mensagem);

    // [TRANSMISSOR]: Camada de Enlace - Controlo de Erros (Inserção)
    if (controle == TipoControleErros::CRC32) bits = adicionarCRC32(bits);
    else if (controle == TipoControleErros::CHECKSUM) bits = adicionarChecksum(bits);
    else if (controle == TipoControleErros::PARIDADE_COLUNAS) bits = adicionarParidadeColunas(bits);

    // [TRANSMISSOR]: Camada de Enlace - Enquadramento
    if (enquadramento == TipoEnquadramento::CONTAGEM) bits = enquadrarContagem(bits);
    else if (enquadramento == TipoEnquadramento::INSERCAO_BYTES) bits = enquadrarInsercaoBytes(bits);
    else if (enquadramento == TipoEnquadramento::INSERCAO_BITS) bits = enquadrarInsercaoBits(bits);
    else if (enquadramento == TipoEnquadramento::ENTRELACAMENTO) bits = enquadrarEntrelacamento(bits);

    // [TRANSMISSOR]: Camada de Enlace - Controlo de Erros (Bloco/FEC)
    if (controle == TipoControleErros::PARIDADE) bits = adicionarParidadePar(bits);
    else if (controle == TipoControleErros::HAMMING) bits = adicionarHamming(bits);

    const std::size_t tamanhoQuadro = bits.size();

    // Preenchimento de bits para símbolos completos (8PSK e 32-QAM)
    if (modulacao == TipoModulacao::PSK8) {
        while (bits.size() % 3 != 0) bits.push_back(0);
    } else if (modulacao == TipoModulacao::QAM32) {
        while (bits.size() % 5 != 0) bits.push_back(0);
    }

    // [TRANSMISSOR]: Camada Física - Modulação
    std::vector<double> sinal;
    switch (modulacao) {
        case TipoModulacao::NRZ_POLAR: sinal = codificarNRZPolar(bits); break;
        case TipoModulacao::MANCHESTER: sinal = codificarManchester(bits); break;
        case TipoModulacao::BIPOLAR: sinal = codificarBipolar(bits); break;
        case TipoModulacao::ASK: sinal = modularASK(bits); break;
        case TipoModulacao::FSK: sinal = modularFSK(bits); break;
        case TipoModulacao::PSK8: sinal = modular8PSK(bits); break;
        case TipoModulacao::QAM32: sinal = modular32QAM(bits); break;
    }

    // [MEIO DE COMUNICAÇÃO]: Adição de Ruído AWGN
    std::vector<double> sinalRecebido = adicionarRuidoAWGN(sinal, mediaRuido, desvioRuido);

    try {
        // [RECETOR]: Camada Física - Demodulação
        std::vector<int> bitsRecebidos;
        switch (modulacao) {
            case TipoModulacao::NRZ_POLAR: bitsRecebidos = decodificarNRZPolar(sinalRecebido); break;
            case TipoModulacao::MANCHESTER: bitsRecebidos = decodificarManchester(sinalRecebido); break;
            case TipoModulacao::BIPOLAR: bitsRecebidos = decodificarBipolar(sinalRecebido); break;
            case TipoModulacao::ASK: bitsRecebidos = demodularASK(sinalRecebido); break;
            case TipoModulacao::FSK: bitsRecebidos = demodularFSK(sinalRecebido); break;
            case TipoModulacao::PSK8: bitsRecebidos = demodular8PSK(sinalRecebido); break;
            case TipoModulacao::QAM32: bitsRecebidos = demodular32QAM(sinalRecebido); break;
        }

        if (bitsRecebidos.size() < tamanhoQuadro) {
            throw std::runtime_error("Quadro incompleto: enviados " + std::to_string(tamanhoQuadro) +
                                     " bits, recebidos " + std::to_string(bitsRecebidos.size()) +
                                     " bits, sinal com " + std::to_string(sinal.size()) + " amostras");
        }

        // Descarta bits de preenchimento inseridos na modulação
        bitsRecebidos.resize(tamanhoQuadro);

        // [RECETOR]: Camada de Enlace - Verificação/Correção de Erros (Bloco/FEC)
        if (controle == TipoControleErros::PARIDADE) {
            if (!verificarParidadePar(bitsRecebidos)) throw std::runtime_error("Paridade par detectou erro na transmissao");
            bitsRecebidos.pop_back();
        } else if (controle == TipoControleErros::HAMMING) {
            bitsRecebidos = removerHamming(bitsRecebidos);
        }

        // [RECETOR]: Camada de Enlace - Desenquadramento
        if (enquadramento == TipoEnquadramento::CONTAGEM) bitsRecebidos = desenquadrarContagem(bitsRecebidos);
        else if (enquadramento == TipoEnquadramento::INSERCAO_BYTES) bitsRecebidos = desenquadrarInsercaoBytes(bitsRecebidos);
        else if (enquadramento == TipoEnquadramento::INSERCAO_BITS) bitsRecebidos = desenquadrarInsercaoBits(bitsRecebidos);
        else if (enquadramento == TipoEnquadramento::ENTRELACAMENTO) bitsRecebidos = desenquadrarEntrelacamento(bitsRecebidos);

        // [RECETOR]: Camada de Enlace - Verificação de Erros (Interna)
        if (controle == TipoControleErros::CRC32) {
            if (!verificarCRC32(bitsRecebidos)) throw std::runtime_error("CRC-32 detectou erro na transmissao");
            bitsRecebidos.resize(bitsRecebidos.size() - 32);
        } else if (controle == TipoControleErros::CHECKSUM) {
            if (!verificarChecksum(bitsRecebidos)) throw std::runtime_error("Checksum detectou erro na transmissao");
            bitsRecebidos.resize(bitsRecebidos.size() - 8);
        } else if (controle == TipoControleErros::PARIDADE_COLUNAS) {
            if (!verificarParidadeColunas(bitsRecebidos)) throw std::runtime_error("Paridade por colunas detectou erro na transmissao");
            bitsRecebidos.resize(bitsRecebidos.size() - 8);
        }

        // [RECETOR]: Camada de Aplicação
        ResultadoTransmissao resultado;
        resultado.mensagemRecebida = bitsParaTexto(bitsRecebidos);
        resultado.sinalOriginal = std::move(sinal);
        resultado.sinalRecebido = std::move(sinalRecebido);

        return resultado;

    } catch (const std::exception& erro) {
        throw ErroTransmissao(erro.what(), sinal, sinalRecebido);
    }
}

/* 
 * Função: transmitirMensagem
 * --------------------------
 * Função de conveniência utilizada maioritariamente pelas rotinas de teste (Simulador.cpp).
 * Executa a transmissão completa e retorna apenas a string final decodificada,
 * ignorando os vetores de sinal elétrico.
 */
std::string transmitirMensagem(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
) {
    ResultadoTransmissao resultado = transmitirComDetalhes(
        mensagem, enquadramento, controle, modulacao, mediaRuido, desvioRuido
    );
    return resultado.mensagemRecebida;
}