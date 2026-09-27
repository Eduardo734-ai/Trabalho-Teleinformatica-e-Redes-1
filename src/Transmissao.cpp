
#include "Transmissao.hpp"

#include "Aplicacao.hpp"
#include "CamadaFisica.hpp"
#include "CamadaEnlace.hpp"

#include <stdexcept>
#include <vector>
#include <utility>
#include <string>

ResultadoTransmissao transmitirComDetalhes(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
) {
    // 1. APLICACAO TRANSMISSORA

    std::vector<int> bits = textoParaBits(mensagem);


    // 2. CONTROLE DE ERROS

    if (controle == TipoControleErros::CRC32) {
        bits = adicionarCRC32(bits);
    }
    else if (controle == TipoControleErros::CHECKSUM) {
        bits = adicionarChecksum(bits);
    }
    else if (controle == TipoControleErros::PARIDADE_COLUNAS) {
        bits = adicionarParidadeColunas(bits);
    }


    // 3. ENQUADRAMENTO

    if (enquadramento == TipoEnquadramento::CONTAGEM) {
        bits = enquadrarContagem(bits);
    }
    else if (enquadramento == TipoEnquadramento::INSERCAO_BYTES) {
        bits = enquadrarInsercaoBytes(bits);
    }
    else if (enquadramento == TipoEnquadramento::INSERCAO_BITS) {
        bits = enquadrarInsercaoBits(bits);
    }
    else if (enquadramento == TipoEnquadramento::ENTRELACAMENTO) {
        bits = enquadrarEntrelacamento(bits);
    }

    // Aplica paridade ou Hamming ao quadro ja enquadrado.
    if (controle == TipoControleErros::PARIDADE) {
        bits = adicionarParidadePar(bits);
    }
    else if (controle == TipoControleErros::HAMMING) {
        bits = adicionarHamming(bits);
    }

    // 4. GUARDA O TAMANHO ORIGINAL DO QUADRO

    // Necessario para retirar os zeros acrescentados
    // pela 8PSK e pela 32-QAM.

    const std::size_t tamanhoQuadro = bits.size();


    // 5. PREENCHIMENTO DOS ULTIMOS SIMBOLOS

    if (modulacao == TipoModulacao::PSK8) {
        while (bits.size() % 3 != 0) {
            bits.push_back(0);
        }
    }
    else if (modulacao == TipoModulacao::QAM32) {
        while (bits.size() % 5 != 0) {
            bits.push_back(0);
        }
    }


    // 6. CODIFICACAO OU MODULACAO

    std::vector<double> sinal;

    switch (modulacao) {
        case TipoModulacao::NRZ_POLAR:
            sinal = codificarNRZPolar(bits);
            break;

        case TipoModulacao::MANCHESTER:
            sinal = codificarManchester(bits);
            break;

        case TipoModulacao::BIPOLAR:
            sinal = codificarBipolar(bits);
            break;

        case TipoModulacao::ASK:
            sinal = modularASK(bits);
            break;

        case TipoModulacao::FSK:
            sinal = modularFSK(bits);
            break;

        case TipoModulacao::PSK8:
            sinal = modular8PSK(bits);
            break;

        case TipoModulacao::QAM32:
            sinal = modular32QAM(bits);
            break;
    }


    // 7. CANAL DE COMUNICACAO

    std::vector<double> sinalRecebido =
        adicionarRuidoAWGN(
            sinal,
            mediaRuido,
            desvioRuido
        );


    // A partir daqui, qualquer erro na recepcao
    // deve preservar os sinais desta transmissao.

    try {

        // 8. DECODIFICACAO OU DEMODULACAO

        std::vector<int> bitsRecebidos;

        switch (modulacao) {
            case TipoModulacao::NRZ_POLAR:
                bitsRecebidos =
                    decodificarNRZPolar(sinalRecebido);
                break;

            case TipoModulacao::MANCHESTER:
                bitsRecebidos =
                    decodificarManchester(sinalRecebido);
                break;

            case TipoModulacao::BIPOLAR:
                bitsRecebidos =
                    decodificarBipolar(sinalRecebido);
                break;

            case TipoModulacao::ASK:
                bitsRecebidos =
                    demodularASK(sinalRecebido);
                break;

            case TipoModulacao::FSK:
                bitsRecebidos =
                    demodularFSK(sinalRecebido);
                break;

            case TipoModulacao::PSK8:
                bitsRecebidos =
                    demodular8PSK(sinalRecebido);
                break;

            case TipoModulacao::QAM32:
                bitsRecebidos =
                    demodular32QAM(sinalRecebido);
                break;
        }


        // 9. VERIFICA O TAMANHO RECEBIDO

        if (bitsRecebidos.size() < tamanhoQuadro) {
            throw std::runtime_error(
                "Quadro incompleto: enviados " +
                std::to_string(tamanhoQuadro) +
                " bits, recebidos " +
                std::to_string(bitsRecebidos.size()) +
                " bits, sinal com " +
                std::to_string(sinal.size()) +
                " amostras"
            );
        }

        // Retira os zeros de preenchimento da
        // 8PSK e da 32-QAM.

        bitsRecebidos.resize(tamanhoQuadro);

        // Verifica ou corrige o quadro antes do desenquadramento.
        if (controle == TipoControleErros::PARIDADE) {
            if (!verificarParidadePar(bitsRecebidos)) {
                throw std::runtime_error(
                    "Paridade par detectou erro na transmissao"
                );
            }

            bitsRecebidos.pop_back();
        }
        else if (controle == TipoControleErros::HAMMING) {
            bitsRecebidos = removerHamming(bitsRecebidos);
        }


        // 10. DESENQUADRAMENTO

        if (enquadramento == TipoEnquadramento::CONTAGEM) {
            bitsRecebidos =
                desenquadrarContagem(bitsRecebidos);
        }
        else if (enquadramento == TipoEnquadramento::INSERCAO_BYTES) {
            bitsRecebidos =
                desenquadrarInsercaoBytes(bitsRecebidos);
        }
        else if (enquadramento == TipoEnquadramento::INSERCAO_BITS) {
            bitsRecebidos =
                desenquadrarInsercaoBits(bitsRecebidos);
        }
        else if (enquadramento == TipoEnquadramento::ENTRELACAMENTO) {
            bitsRecebidos =
                desenquadrarEntrelacamento(bitsRecebidos);
        }


        // 11. VERIFICACAO OU CORRECAO DE ERROS

        if (controle == TipoControleErros::CRC32) {
            if (!verificarCRC32(bitsRecebidos)) {
                throw std::runtime_error(
                    "CRC-32 detectou erro na transmissao"
                );
            }

            // Remove os 32 bits do CRC.
            bitsRecebidos.resize(
                bitsRecebidos.size() - 32
            );
        }
        else if (controle == TipoControleErros::CHECKSUM) {
            if (!verificarChecksum(bitsRecebidos)) {
                throw std::runtime_error(
                    "Checksum detectou erro na transmissao"
                );
            }

            // Remove os oito bits do checksum.
            bitsRecebidos.resize(
                bitsRecebidos.size() - 8
            );
        }
        else if (controle == TipoControleErros::PARIDADE_COLUNAS) {
            if (!verificarParidadeColunas(bitsRecebidos)) {
                throw std::runtime_error(
                    "Paridade por colunas detectou erro na transmissao"
                );
            }

            // Remove os oito bits de paridade.
            bitsRecebidos.resize(
                bitsRecebidos.size() - 8
            );
        }


        // 12. APLICACAO RECEPTORA

        ResultadoTransmissao resultado;

        resultado.mensagemRecebida =
            bitsParaTexto(bitsRecebidos);

        resultado.sinalOriginal =
            std::move(sinal);

        resultado.sinalRecebido =
            std::move(sinalRecebido);

        return resultado;

    }
    catch (const std::exception& erro) {

        // Preserva os sinais da tentativa atual
        // mesmo quando a recepcao falha.

        throw ErroTransmissao(
            erro.what(),
            sinal,
            sinalRecebido
        );
    }
}


std::string transmitirMensagem(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
) {
    ResultadoTransmissao resultado =
        transmitirComDetalhes(
            mensagem,
            enquadramento,
            controle,
            modulacao,
            mediaRuido,
            desvioRuido
        );

    return resultado.mensagemRecebida;
}