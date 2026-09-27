
#ifndef TRANSMISSAO_HPP
#define TRANSMISSAO_HPP

#include <string>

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
    FSK,
    PSK8,
    QAM32
};

std::string transmitirMensagem(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
);

#endif