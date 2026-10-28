/* =========================================================================
 * Arquivo: Configuracao.hpp
 * Descrição: "Configuração geral" da Figura 1 do enunciado. Reúne os tipos
 *            de protocolo e os parâmetros escolhidos na interface gráfica.
 *            A mesma configuração é conhecida pelo transmissor e pelo
 *            receptor, como em um enlace real em que os dois lados
 *            combinam previamente os protocolos que vão usar.
 * ========================================================================= */

#ifndef CONFIGURACAO_HPP
#define CONFIGURACAO_HPP

// Tipo de enquadramento (camada de enlace)
enum class TipoEnquadramento {
    CONTAGEM,          // Contagem de caracteres
    INSERCAO_BYTES,    // Flags com inserção de bytes (byte stuffing)
    INSERCAO_BITS,     // Flags com inserção de bits (bit stuffing)
    ENTRELACAMENTO     // Entrelaçamento de bits
};

// Tipo de detecção ou correção de erros (camada de enlace)
enum class TipoControleErros {
    NENHUM,
    PARIDADE,          // Bit de paridade par
    CHECKSUM,          // Soma em complemento de um (tamanho configurável)
    CRC32,             // CRC-32 do padrão IEEE 802
    HAMMING,           // Código de Hamming (correção de 1 bit por quadro)
    PARIDADE_COLUNAS   // Paridade por colunas (extra)
};

// Tipo de modulação digital, ou codificação banda-base (camada física)
enum class TipoCodificacao {
    NRZ_POLAR,
    MANCHESTER,
    BIPOLAR
};

// Tipo de modulação analógica, ou modulação por portadora (camada física)
enum class TipoModulacao {
    NENHUMA,           // Sem portadora: o sinal banda-base vai direto ao meio
    ASK,
    FSK,
    PSK8,
    QAM32
};

// Limite do campo "Tamanho máximo de quadro". Com ele, qualquer quadro
// (dados + EDC + cabeçalho) cabe no byte de contagem, que vai até 255.
const int LIMITE_TAMANHO_QUADRO = 250;

struct Configuracao {
    // Quantidade máxima de bytes de dados (carga útil) em cada quadro.
    // Mensagens maiores são divididas em vários quadros.
    int tamanhoMaximoQuadro = 8;

    // Tamanho do EDC, em bits, usado pelo checksum (8, 16 ou 32).
    // Os demais métodos têm tamanho fixo (paridade: 1 bit; CRC-32: 32 bits;
    // paridade por colunas: 8 bits) ou calculado (Hamming).
    int tamanhoEDC = 16;

    TipoEnquadramento enquadramento = TipoEnquadramento::CONTAGEM;
    TipoControleErros controleErros = TipoControleErros::NENHUM;
    TipoCodificacao codificacao = TipoCodificacao::NRZ_POLAR;
    TipoModulacao modulacao = TipoModulacao::NENHUMA;

    // Ruído AWGN n(x, σ) do meio de comunicação, em volts
    double mediaRuido = 0.0;
    double desvioRuido = 0.0;
};

#endif
