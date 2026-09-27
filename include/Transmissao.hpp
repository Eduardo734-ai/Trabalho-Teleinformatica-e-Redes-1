
#ifndef TRANSMISSAO_HPP
#define TRANSMISSAO_HPP

#include <string>
#include <vector>
#include <stdexcept>

enum class TipoEnquadramento {
    CONTAGEM,
    INSERCAO_BYTES,
    INSERCAO_BITS,
    ENTRELACAMENTO
};

enum class TipoControleErros {
    NENHUM,
    CRC32,
    HAMMING,
    PARIDADE,
    CHECKSUM,
    PARIDADE_COLUNAS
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

// Informacoes produzidas por uma transmissao.
struct ResultadoTransmissao {
    std::string mensagemRecebida;

    // Sinal produzido pela modulacao.
    std::vector<double> sinalOriginal;

    // Mesmo sinal depois da aplicacao do AWGN.
    std::vector<double> sinalRecebido;
};

class ErroTransmissao : public std::runtime_error {
public:
    std::vector<double> sinalOriginal;
    std::vector<double> sinalRecebido;

    ErroTransmissao(
        const std::string& mensagem,
        const std::vector<double>& original,
        const std::vector<double>& recebido
    )
        : std::runtime_error(mensagem),
          sinalOriginal(original),
          sinalRecebido(recebido) {}
};

// Nova funcao: devolve a mensagem e os dois sinais.
ResultadoTransmissao transmitirComDetalhes(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
);

// Funcao antiga: preservada para os testes existentes.
std::string transmitirMensagem(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
);

#endif