#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

#include "Aplicacao.hpp"
#include "CamadaFisica.hpp"
#include "CamadaEnlace.hpp"

enum class TipoEnquadramento {
    CONTAGEM,
    INSERCAO_BYTES,
    INSERCAO_BITS
};

enum class TipoControleErros {
    NENHUM,
    CRC32,
    HAMMING
};

enum class TipoModulacao {
    NRZ_POLAR,
    MANCHESTER,
    BIPOLAR,
    ASK,
    FSK
};


std::string transmitirMensagem(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
) {
    // TRANSMISSOR

    auto bits = textoParaBits(mensagem);

    if (controle == TipoControleErros::CRC32) {
        bits = adicionarCRC32(bits);
    }
    else if (controle == TipoControleErros::HAMMING) {
        bits = adicionarHamming(bits);
    }

    if (enquadramento == TipoEnquadramento::CONTAGEM) {
        bits = enquadrarContagem(bits);
    }
    else if (enquadramento ==
             TipoEnquadramento::INSERCAO_BYTES) {
        bits = enquadrarInsercaoBytes(bits);
    }
    else {
        bits = enquadrarInsercaoBits(bits);
    }

    // CAMADA FISICA: CODIFICACAO

    std::vector<double> sinal;

    if (modulacao == TipoModulacao::NRZ_POLAR) {
        sinal = codificarNRZPolar(bits);
    }
    else if (modulacao == TipoModulacao::MANCHESTER) {
        sinal = codificarManchester(bits);
    }
    else if (modulacao == TipoModulacao::BIPOLAR) {
        sinal = codificarBipolar(bits);
    }
    else if (modulacao == TipoModulacao::ASK) {
        sinal = modularASK(bits);
    }
    else if (modulacao == TipoModulacao::FSK) {
        sinal = modularFSK(bits);
    }

    // CANAL DE COMUNICACAO

    auto sinalRecebido = adicionarRuidoAWGN(
        sinal,
        mediaRuido,
        desvioRuido
    );

    // CAMADA FISICA: DECODIFICACAO

    std::vector<int> bitsRecebidos;

    if (modulacao == TipoModulacao::NRZ_POLAR) {
        bitsRecebidos = decodificarNRZPolar(sinalRecebido);
    }
    else if (modulacao == TipoModulacao::MANCHESTER) {
        bitsRecebidos = decodificarManchester(sinalRecebido);
    }
    else if (modulacao == TipoModulacao::BIPOLAR) {
        bitsRecebidos = decodificarBipolar(sinalRecebido);
    }
    else if (modulacao == TipoModulacao::ASK) {
        bitsRecebidos = demodularASK(sinalRecebido);
    }
    else if (modulacao == TipoModulacao::FSK) {
        bitsRecebidos = demodularFSK(sinalRecebido);
    }

    // RECEPTOR: DESENQUADRAMENTO

    if (enquadramento == TipoEnquadramento::CONTAGEM) {
        bitsRecebidos = desenquadrarContagem(
            bitsRecebidos
        );
    }
    else if (enquadramento ==
             TipoEnquadramento::INSERCAO_BYTES) {
        bitsRecebidos = desenquadrarInsercaoBytes(
            bitsRecebidos
        );
    }
    else {
        bitsRecebidos = desenquadrarInsercaoBits(
            bitsRecebidos
        );
    }

    // RECEPTOR: CONTROLE DE ERROS

    if (controle == TipoControleErros::CRC32) {
        if (!verificarCRC32(bitsRecebidos)) {
            throw std::runtime_error(
                "CRC-32 detectou erro na transmissao"
            );
        }

        bitsRecebidos.resize(
            bitsRecebidos.size() - 32
        );
    }
    else if (controle == TipoControleErros::HAMMING) {
        bitsRecebidos = removerHamming(
            bitsRecebidos
        );
    }

    return bitsParaTexto(bitsRecebidos);
}



void testarTransmissaoConfiguravel() {
    std::cout << "\n=== TRANSMISSAO CONFIGURAVEL ===\n";

    const TipoModulacao modulacoes[] = {
    TipoModulacao::NRZ_POLAR,
    TipoModulacao::MANCHESTER,
    TipoModulacao::BIPOLAR,
    TipoModulacao::ASK,
    TipoModulacao::FSK
    };

    const char* nomes[] = {
        "NRZ-Polar",
        "Manchester",
        "Bipolar",
        "ASK",
        "FSK"
    };

    for (int i = 0; i < 5; i++) {
        std::cout << "\nModulacao: "
                  << nomes[i] << "\n";

        // Contagem sem controle de erros
        {
            auto recebida = transmitirMensagem(
                "OLA",
                TipoEnquadramento::CONTAGEM,
                TipoControleErros::NENHUM,
                modulacoes[i],
                0.0,
                0.0
            );

            std::cout << "Contagem: "
                      << (recebida == "OLA"
                              ? "OK" : "ERRO")
                      << "\n";
        }

        // Insercao de bytes com CRC-32
        {
            auto recebida = transmitirMensagem(
                "OLA",
                TipoEnquadramento::INSERCAO_BYTES,
                TipoControleErros::CRC32,
                modulacoes[i],
                0.0,
                0.0
            );

            std::cout << "CRC-32: "
                      << (recebida == "OLA"
                              ? "OK" : "ERRO")
                      << "\n";
        }

        // Insercao de bits com Hamming
        {
            auto recebida = transmitirMensagem(
                "OLA",
                TipoEnquadramento::INSERCAO_BITS,
                TipoControleErros::HAMMING,
                modulacoes[i],
                0.0,
                0.0
            );

            std::cout << "Hamming: "
                      << (recebida == "OLA"
                              ? "OK" : "ERRO")
                      << "\n";
        }
    }
}


int main() {
    try {
        testarTransmissaoConfiguravel();
    }
    catch (const std::exception& erro) {
        std::cerr << "Erro: " << erro.what() << '\n';
        return 1;
    }

    return 0;
}
