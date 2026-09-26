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
std::string transmitirMensagem(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    double mediaRuido,
    double desvioRuido
) {
    // TRANSMISSOR

    auto bits = textoParaBits(mensagem);

    // Aplica o controle de erros.
    if (controle == TipoControleErros::CRC32) {
        bits = adicionarCRC32(bits);
    }
    else if (controle == TipoControleErros::HAMMING) {
        bits = adicionarHamming(bits);
    }

    // Aplica o enquadramento escolhido.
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

    // CAMADA FISICA E CANAL

    auto sinal = codificarNRZPolar(bits);

    auto sinalRecebido = adicionarRuidoAWGN(
        sinal,
        mediaRuido,
        desvioRuido
    );

    auto bitsRecebidos = decodificarNRZPolar(
        sinalRecebido
    );

    // RECEPTOR

    // Retira o enquadramento.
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

    // Verifica ou corrige os erros.
    if (controle == TipoControleErros::CRC32) {
        if (!verificarCRC32(bitsRecebidos)) {
            throw std::runtime_error(
                "CRC-32 detectou erro na transmissao"
            );
        }

        // Remove os 32 bits de verificacao.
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

    // TESTE 1: contagem, sem controle de erros
    {
        auto recebida = transmitirMensagem(
            "OLA",
            TipoEnquadramento::CONTAGEM,
            TipoControleErros::NENHUM,
            0.0,
            0.0
        );

        std::cout << "Contagem sem controle: "
                  << (recebida == "OLA" ? "OK" : "ERRO")
                  << "\n";
    }

    // TESTE 2: insercao de bytes com CRC-32
    {
        auto recebida = transmitirMensagem(
            "OLA",
            TipoEnquadramento::INSERCAO_BYTES,
            TipoControleErros::CRC32,
            0.0,
            0.0
        );

        std::cout << "Insercao de bytes com CRC: "
                  << (recebida == "OLA" ? "OK" : "ERRO")
                  << "\n";
    }

    // TESTE 3: insercao de bits com Hamming
    {
        auto recebida = transmitirMensagem(
            "OLA",
            TipoEnquadramento::INSERCAO_BITS,
            TipoControleErros::HAMMING,
            0.0,
            0.0
        );

        std::cout << "Insercao de bits com Hamming: "
                  << (recebida == "OLA" ? "OK" : "ERRO")
                  << "\n";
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
