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

void testarMensagem(const std::string& mensagem) {
    std::vector<int> bits = textoParaBits(mensagem);
    std::string mensagemRecebida = bitsParaTexto(bits);

    std::cout << "Original: \"" << mensagem << "\"" << std::endl;

    std::cout << "Bits: ";
    for (int bit : bits) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Recebida: \"" << mensagemRecebida << "\"" << std::endl;

    if (mensagem == mensagemRecebida) {
        std::cout << "Teste: OK" << std::endl;
    } else {
        std::cout << "Teste: ERRO" << std::endl;
    }

    std::cout << std::endl;
}

void testarTransmissaoNRZ(const std::string& mensagem) {
    std::cout << "\nTeste de transmissao NRZ-Polar" << std::endl;

    // Aplicacao transmissora: texto -> bits
    std::vector<int> bitsTransmitidos = textoParaBits(mensagem);

    // Camada fisica transmissora: bits -> sinal NRZ-Polar
    std::vector<double> sinal = codificarNRZPolar(bitsTransmitidos);

    // Camada fisica receptora: sinal NRZ-Polar -> bits
    std::vector<int> bitsRecebidos = decodificarNRZPolar(sinal);

    // Aplicacao receptora: bits -> texto
    std::string mensagemRecebida = bitsParaTexto(bitsRecebidos);

    std::cout << "Mensagem enviada: " << mensagem << std::endl;

    std::cout << "Bits transmitidos: ";
    for (int bit : bitsTransmitidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Sinal NRZ-Polar: ";
    for (double valor : sinal) {
        std::cout << valor << " ";
    }
    std::cout << std::endl;

    std::cout << "Bits recebidos: ";
    for (int bit : bitsRecebidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Mensagem recebida: " << mensagemRecebida << std::endl;

    if (mensagem == mensagemRecebida) {
        std::cout << "Transmissao: OK" << std::endl;
    } else {
        std::cout << "Transmissao: ERRO" << std::endl;
    }
}

void testarTransmissaoManchester(const std::string& mensagem) {
    std::cout << "\nTeste de transmissao Manchester" << std::endl;

    // Aplicacao transmissora: texto -> bits
    std::vector<int> bitsTransmitidos = textoParaBits(mensagem);

    // Camada fisica transmissora: bits -> sinal Manchester
    std::vector<double> sinal = codificarManchester(bitsTransmitidos);

    // Camada fisica receptora: sinal Manchester -> bits
    std::vector<int> bitsRecebidos = decodificarManchester(sinal);

    // Aplicacao receptora: bits -> texto
    std::string mensagemRecebida = bitsParaTexto(bitsRecebidos);

    std::cout << "Mensagem enviada: " << mensagem << std::endl;

    std::cout << "Bits transmitidos: ";
    for (int bit : bitsTransmitidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Sinal Manchester: ";
    for (double valor : sinal) {
        std::cout << valor << " ";
    }
    std::cout << std::endl;

    std::cout << "Bits recebidos: ";
    for (int bit : bitsRecebidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Mensagem recebida: " << mensagemRecebida << std::endl;

    if (mensagem == mensagemRecebida) {
        std::cout << "Transmissao: OK" << std::endl;
    } else {
        std::cout << "Transmissao: ERRO" << std::endl;
    }
}

void testarTransmissaoBipolar(const std::string& mensagem) {
    std::cout << "\nTeste de transmissao Bipolar" << std::endl;

    // Aplicacao transmissora: texto -> bits
    std::vector<int> bitsTransmitidos = textoParaBits(mensagem);

    // Camada fisica transmissora: bits -> sinal Bipolar
    std::vector<double> sinal = codificarBipolar(bitsTransmitidos);

    // Camada fisica receptora: sinal Bipolar -> bits
    std::vector<int> bitsRecebidos = decodificarBipolar(sinal);

    // Aplicacao receptora: bits -> texto
    std::string mensagemRecebida = bitsParaTexto(bitsRecebidos);

    std::cout << "Mensagem enviada: " << mensagem << std::endl;

    std::cout << "Bits transmitidos: ";
    for (int bit : bitsTransmitidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Sinal Bipolar: ";
    for (double valor : sinal) {
        std::cout << valor << " ";
    }
    std::cout << std::endl;

    std::cout << "Bits recebidos: ";
    for (int bit : bitsRecebidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Mensagem recebida: " << mensagemRecebida << std::endl;

    if (mensagem == mensagemRecebida) {
        std::cout << "Transmissao: OK" << std::endl;
    } else {
        std::cout << "Transmissao: ERRO" << std::endl;
    }
}

void testarTransmissaoASK(const std::string& mensagem) {
    std::cout << "\nTeste de transmissao ASK" << std::endl;

    // Aplicacao transmissora: texto -> bits
    std::vector<int> bitsTransmitidos = textoParaBits(mensagem);

    // Camada fisica transmissora: bits -> sinal ASK
    std::vector<double> sinal = modularASK(bitsTransmitidos);

    // Camada fisica receptora: sinal ASK -> bits
    std::vector<int> bitsRecebidos = demodularASK(sinal);

    // Aplicacao receptora: bits -> texto
    std::string mensagemRecebida = bitsParaTexto(bitsRecebidos);

    std::cout << "Mensagem enviada: " << mensagem << std::endl;

    std::cout << "Bits transmitidos: ";
    for (int bit : bitsTransmitidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Quantidade de amostras ASK: "
              << sinal.size() << std::endl;

    std::cout << "Bits recebidos: ";
    for (int bit : bitsRecebidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Mensagem recebida: " << mensagemRecebida << std::endl;

    if (mensagem == mensagemRecebida) {
        std::cout << "Transmissao: OK" << std::endl;
    } else {
        std::cout << "Transmissao: ERRO" << std::endl;
    }
}

void testarTransmissaoFSK(const std::string& mensagem) {
    std::cout << "\nTeste de transmissao FSK" << std::endl;

    // Aplicacao transmissora: texto -> bits
    std::vector<int> bitsTransmitidos = textoParaBits(mensagem);

    // Camada fisica transmissora: bits -> sinal FSK
    std::vector<double> sinal = modularFSK(bitsTransmitidos);

    // Camada fisica receptora: sinal FSK -> bits
    std::vector<int> bitsRecebidos = demodularFSK(sinal);

    // Aplicacao receptora: bits -> texto
    std::string mensagemRecebida = bitsParaTexto(bitsRecebidos);

    std::cout << "Mensagem enviada: " << mensagem << std::endl;

    std::cout << "Bits transmitidos: ";
    for (int bit : bitsTransmitidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Quantidade de amostras FSK: "
              << sinal.size() << std::endl;

    std::cout << "Bits recebidos: ";
    for (int bit : bitsRecebidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Mensagem recebida: " << mensagemRecebida << std::endl;

    if (mensagem == mensagemRecebida) {
        std::cout << "Transmissao: OK" << std::endl;
    } else {
        std::cout << "Transmissao: ERRO" << std::endl;
    }
}

void testarGrupos8PSK(const std::vector<int>& bits) {
    std::cout << "\nTeste de agrupamento 8PSK" << std::endl;

    std::cout << "Bits: ";
    for (int bit : bits) {
        std::cout << bit;
    }

    std::cout << "\nSimbolos: ";

    for (size_t i = 0; i + 2 < bits.size(); i += 3) {
        std::cout << bits[i]
                  << bits[i + 1]
                  << bits[i + 2]
                  << " | ";
    }

    std::cout << std::endl;
}

void testarTransmissao8PSK(const std::string& mensagem) {
    std::cout << "\nTeste de transmissao 8PSK" << std::endl;

    // Converte a mensagem em bits
    std::vector<int> bitsTransmitidos = textoParaBits(mensagem);

    // Guarda a quantidade original de bits
    size_t quantidadeOriginal = bitsTransmitidos.size();

    // Completa o ultimo grupo com zeros, se necessario
    while (bitsTransmitidos.size() % 3 != 0) {
        bitsTransmitidos.push_back(0);
    }

    // Modula e demodula
    std::vector<double> sinal = modular8PSK(bitsTransmitidos);
    std::vector<int> bitsRecebidos = demodular8PSK(sinal);

    // Retira os bits de preenchimento
    bitsRecebidos.resize(quantidadeOriginal);

    // Converte os bits recebidos novamente em texto
    std::string mensagemRecebida = bitsParaTexto(bitsRecebidos);

    std::cout << "Mensagem enviada: " << mensagem << std::endl;

    std::cout << "Bits transmitidos: ";
    for (int bit : bitsTransmitidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Quantidade de amostras: "
              << sinal.size() << std::endl;

    std::cout << "Bits recebidos: ";
    for (int bit : bitsRecebidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Mensagem recebida: "
              << mensagemRecebida << std::endl;

    if (mensagem == mensagemRecebida) {
        std::cout << "Transmissao: OK" << std::endl;
    } else {
        std::cout << "Transmissao: ERRO" << std::endl;
    }
}

void testarGrupos32QAM(const std::vector<int>& bits) {
    std::cout << "\nTeste de agrupamento 32-QAM" << std::endl;

    std::cout << "Bits: ";
    for (int bit : bits) {
        std::cout << bit;
    }

    std::cout << "\nSimbolos: ";

    for (size_t i = 0; i + 4 < bits.size(); i += 5) {
        for (int j = 0; j < 5; j++) {
            std::cout << bits[i + j];
        }

        std::cout << " | ";
    }

    std::cout << std::endl;
}

void testarTransmissao32QAM(const std::string& mensagem) {
    std::cout << "\nTeste de transmissao 32-QAM" << std::endl;

    // Converte a mensagem em bits
    std::vector<int> bitsTransmitidos = textoParaBits(mensagem);

    // Guarda a quantidade original de bits
    size_t quantidadeOriginal = bitsTransmitidos.size();

    // Completa o ultimo grupo com zeros
    while (bitsTransmitidos.size() % 5 != 0) {
        bitsTransmitidos.push_back(0);
    }

    // Modula e demodula
    std::vector<double> sinal = modular32QAM(bitsTransmitidos);
    std::vector<int> bitsRecebidos = demodular32QAM(sinal);

    // Remove os bits adicionais
    bitsRecebidos.resize(quantidadeOriginal);

    // Recupera o texto
    std::string mensagemRecebida = bitsParaTexto(bitsRecebidos);

    std::cout << "Mensagem enviada: " << mensagem << std::endl;

    std::cout << "Bits transmitidos: ";
    for (int bit : bitsTransmitidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Quantidade de amostras: "
              << sinal.size() << std::endl;

    std::cout << "Mensagem recebida: "
              << mensagemRecebida << std::endl;

    if (mensagem == mensagemRecebida) {
        std::cout << "Transmissao: OK" << std::endl;
    } else {
        std::cout << "Transmissao: ERRO" << std::endl;
    }
}

int contarErros(const std::vector<int>& enviados,const std::vector<int>& recebidos) {
    int erros = 0;

    for (size_t i = 0; i < enviados.size(); i++) {
        if (enviados[i] != recebidos[i]) {
            erros++;
        }
    }

    return erros;
}

void testarFSKComDiferentesRuidos() {
    std::vector<int> bits = textoParaBits("OLA");

    std::vector<double> sinalOriginal = modularFSK(bits);

    std::vector<double> desvios = {
        0.0, 0.1, 0.5, 1.0, 2.0
    };

    const int repeticoes = 100;

    std::cout << "\nComparacao FSK com AWGN" << std::endl;

    for (double desvio : desvios) {

        int totalErros = 0;

        for (int teste = 0; teste < repeticoes; teste++) {

            std::vector<double> sinalComRuido =
                adicionarRuidoAWGN(
                    sinalOriginal, 0.0, desvio
                );

            std::vector<int> bitsRecebidos =
                demodularFSK(sinalComRuido);

            totalErros += contarErros(bits, bitsRecebidos);
        }

        int totalBits = bits.size() * repeticoes;

        double taxaErros =
            static_cast<double>(totalErros) / totalBits;

        std::cout << "Desvio: " << desvio
                  << " | Erros: " << totalErros
                  << "/" << totalBits
                  << " | BER: " << taxaErros
                  << std::endl;
    }
}

void testarCasosEspeciaisContagem() {
    std::cout << "\nTestes especiais de contagem"
              << std::endl;

    // TESTE 1: mensagem vazia
    std::vector<int> vazio;

    std::vector<int> quadroVazio =
        enquadrarContagem(vazio);

    std::vector<int> resultadoVazio =
        desenquadrarContagem(quadroVazio);

    if (resultadoVazio.empty() &&
        quadroVazio.size() == 8) {
        std::cout << "Mensagem vazia: OK" << std::endl;
    } else {
        std::cout << "Mensagem vazia: ERRO" << std::endl;
    }

    // TESTE 2: tamanho maximo (254 bytes)
    std::vector<int> dadosMaximos(254 * 8, 1);

    std::vector<int> quadroMaximo =
        enquadrarContagem(dadosMaximos);

    std::vector<int> resultadoMaximo =
        desenquadrarContagem(quadroMaximo);

    if (dadosMaximos == resultadoMaximo &&
        quadroMaximo.size() == 255 * 8) {
        std::cout << "Tamanho maximo: OK" << std::endl;
    } else {
        std::cout << "Tamanho maximo: ERRO" << std::endl;
    }

    // TESTE 3: ultrapassar o tamanho permitido
    try {
        std::vector<int> dadosGrandes(255 * 8, 1);

        enquadrarContagem(dadosGrandes);

        std::cout << "Excesso de tamanho: ERRO"
                  << std::endl;

    } catch (const std::invalid_argument&) {
        std::cout << "Excesso de tamanho: OK"
                  << std::endl;
    }

    // TESTE 4: cabecalho corrompido
    try {
        std::vector<int> dados = textoParaBits("OLA");

        std::vector<int> quadro =
            enquadrarContagem(dados);

        // Altera o tamanho informado no cabecalho
        quadro[7] = 1;

        desenquadrarContagem(quadro);

        std::cout << "Cabecalho corrompido: ERRO"
                  << std::endl;

    } catch (const std::invalid_argument&) {
        std::cout << "Cabecalho corrompido: OK"
                  << std::endl;
    }

    // TESTE 5: quantidade incompleta de bits
    try {
        std::vector<int> dadosIncompletos = {1, 0, 1};

        enquadrarContagem(dadosIncompletos);

        std::cout << "Bits incompletos: ERRO"
                  << std::endl;

    } catch (const std::invalid_argument&) {
        std::cout << "Bits incompletos: OK"
                  << std::endl;
    }
}

void testarCasosEspeciaisInsercaoBytes() {
    const int FLAG = 0x0F;
    const int ESC = 0x1B;

    // Converte bytes em bits para montar os testes
    auto bytesParaBits = [](const std::vector<int>& bytes) {
        std::vector<int> bits;

        for (int byte : bytes) {
            for (int i = 7; i >= 0; i--) {
                bits.push_back((byte >> i) & 1);
            }
        }

        return bits;
    };

    std::cout << "\nTestes especiais de insercao de bytes\n";

    // Teste 1: mensagem vazia
    {
        std::vector<int> dados;
        auto quadro = enquadrarInsercaoBytes(dados);
        auto recuperados = desenquadrarInsercaoBytes(quadro);

        if (quadro.size() == 16 && recuperados.empty()) {
            std::cout << "Mensagem vazia: OK\n";
        } else {
            std::cout << "Mensagem vazia: ERRO\n";
        }
    }

    // Teste 2: ESC sem byte seguinte
    {
        try {
            auto quadro = bytesParaBits({FLAG, ESC, FLAG});
            desenquadrarInsercaoBytes(quadro);

            std::cout << "ESC incompleto: ERRO\n";
        } catch (const std::invalid_argument&) {
            std::cout << "ESC incompleto: OK\n";
        }
    }

    // Teste 3: FLAG inesperada dentro dos dados
    {
        try {
            auto quadro = bytesParaBits({FLAG, 0x41, FLAG, 0x42, FLAG});
            desenquadrarInsercaoBytes(quadro);

            std::cout << "FLAG inesperada: ERRO\n";
        } catch (const std::invalid_argument&) {
            std::cout << "FLAG inesperada: OK\n";
        }
    }

    // Teste 4: sequencia de escape invalida
    {
        try {
            auto quadro = bytesParaBits({FLAG, ESC, 0x41, FLAG});
            desenquadrarInsercaoBytes(quadro);

            std::cout << "Escape invalido: ERRO\n";
        } catch (const std::invalid_argument&) {
            std::cout << "Escape invalido: OK\n";
        }
    }
}

void testarCasosEspeciaisInsercaoBits() {
    std::cout << "\nTestes especiais de insercao de bits\n";

    // Teste 1: mensagem vazia
    {
        std::vector<int> dados;
        auto quadro = enquadrarInsercaoBits(dados);
        auto recuperados = desenquadrarInsercaoBits(quadro);

        if (quadro.size() == 16 && recuperados.empty()) {
            std::cout << "Mensagem vazia: OK\n";
        } else {
            std::cout << "Mensagem vazia: ERRO\n";
        }
    }

    // Teste 2: dez bits 1 consecutivos
    {
        std::vector<int> dados(10, 1);

        auto quadro = enquadrarInsercaoBits(dados);
        auto recuperados = desenquadrarInsercaoBits(quadro);

        // Dez bits 1 exigem dois zeros inseridos
        if (quadro.size() == 28 && recuperados == dados) {
            std::cout << "Dez bits consecutivos: OK\n";
        } else {
            std::cout << "Dez bits consecutivos: ERRO\n";
        }
    }

    // Teste 3: FLAG inicial corrompida
    {
        try {
            std::vector<int> dados = {1, 0, 1, 0};
            auto quadro = enquadrarInsercaoBits(dados);

            quadro[0] = 1;

            desenquadrarInsercaoBits(quadro);

            std::cout << "FLAG corrompida: ERRO\n";
        } catch (const std::invalid_argument&) {
            std::cout << "FLAG corrompida: OK\n";
        }
    }

    // Teste 4: zero inserido incorretamente
    {
        try {
            std::vector<int> dados = {1, 1, 1, 1, 1, 0};
            auto quadro = enquadrarInsercaoBits(dados);

            // Posicao 13: zero inserido apos cinco bits 1
            quadro[13] = 1;

            desenquadrarInsercaoBits(quadro);

            std::cout << "Zero inserido corrompido: ERRO\n";
        } catch (const std::invalid_argument&) {
            std::cout << "Zero inserido corrompido: OK\n";
        }
    }

    // Teste 5: quadro incompleto
    {
        try {
            std::vector<int> quadro = {0, 1, 1, 1, 1};

            desenquadrarInsercaoBits(quadro);

            std::cout << "Quadro incompleto: ERRO\n";
        } catch (const std::invalid_argument&) {
            std::cout << "Quadro incompleto: OK\n";
        }
    }
}

void testarParidadePar() {
    std::vector<int> dados = {
        1, 0, 1, 1, 0, 0, 1
    };

    std::vector<int> transmitidos =
        adicionarParidadePar(dados);

    std::cout << "\nTeste de paridade par\n";

    std::cout << "Dados originais: ";
    for (int bit : dados) {
        std::cout << bit;
    }

    std::cout << "\nDados com paridade: ";
    for (int bit : transmitidos) {
        std::cout << bit;
    }

    bool valido = verificarParidadePar(transmitidos);

    std::cout << "\nParidade: "
              << (valido ? "OK" : "ERRO")
              << std::endl;

    // Simula um erro durante a transmissao
    transmitidos[0] ^= 1;

    bool validoComErro =
        verificarParidadePar(transmitidos);

    std::cout << "Erro de um bit: "
              << (!validoComErro ? "DETECTADO" : "NAO DETECTADO")
              << std::endl;
}

void testarCasosEspeciaisParidade() {
    std::cout << "\nTestes especiais de paridade par\n";

    // TESTE 1: mensagem vazia
    {
        std::vector<int> dados;

        auto transmitidos = adicionarParidadePar(dados);

        bool passou =
            transmitidos.size() == 1 &&
            transmitidos[0] == 0 &&
            verificarParidadePar(transmitidos);

        std::cout << "Mensagem vazia: "
                  << (passou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 2: quantidade impar de bits 1
    {
        std::vector<int> dados = {1, 0, 1, 1};

        auto transmitidos = adicionarParidadePar(dados);

        bool passou =
            transmitidos.back() == 1 &&
            verificarParidadePar(transmitidos);

        std::cout << "Quantidade impar de bits 1: "
                  << (passou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 3: erro no proprio bit de paridade
    {
        std::vector<int> dados = {1, 0, 1, 0};

        auto transmitidos = adicionarParidadePar(dados);

        transmitidos.back() ^= 1;

        bool detectou =
            !verificarParidadePar(transmitidos);

        std::cout << "Erro no bit de paridade: "
                  << (detectou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 4: alteracao de dois bits
    {
        std::vector<int> dados = {1, 0, 1, 0};

        auto transmitidos = adicionarParidadePar(dados);

        transmitidos[0] ^= 1;
        transmitidos[1] ^= 1;

        bool naoDetectou =
            verificarParidadePar(transmitidos);

        std::cout << "Limitacao com dois erros: "
                  << (naoDetectou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 5: sequencia recebida sem bits
    {
        std::vector<int> recebido;

        bool rejeitou =
            !verificarParidadePar(recebido);

        std::cout << "Sequencia sem bit de paridade: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }
}

void testarChecksum() {
    std::cout << "\nTeste de checksum\n";

    std::vector<int> dados = {
        1, 0, 1, 0, 1, 0, 0, 1,
        0, 0, 1, 1, 1, 0, 0, 1
    };

    auto transmitidos = adicionarChecksum(dados);

    std::cout << "Dados originais: ";
    for (int bit : dados) {
        std::cout << bit;
    }

    std::cout << "\nMensagem com checksum: ";
    for (int bit : transmitidos) {
        std::cout << bit;
    }

    bool valido = verificarChecksum(transmitidos);

    std::cout << "\nChecksum: "
              << (valido ? "OK" : "ERRO")
              << std::endl;

    // Simula a alteracao de um bit.
    transmitidos[0] ^= 1;

    bool detectouErro =
        !verificarChecksum(transmitidos);

    std::cout << "Erro de um bit: "
              << (detectouErro ? "DETECTADO" : "NAO DETECTADO")
              << std::endl;
}


void testarCasosEspeciaisChecksum() {
    std::cout << "\nTestes especiais de checksum\n";

    // TESTE 1: mensagem vazia
    {
        std::vector<int> dados;

        auto transmitidos = adicionarChecksum(dados);

        bool passou =
            transmitidos.size() == 8 &&
            verificarChecksum(transmitidos);

        std::cout << "Mensagem vazia: "
                  << (passou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 2: soma com transporte
    {
        // 200 + 100 = 300
        // O transporte deve retornar a soma.
        std::vector<int> dados = {
            1, 1, 0, 0, 1, 0, 0, 0,
            0, 1, 1, 0, 0, 1, 0, 0
        };

        auto transmitidos = adicionarChecksum(dados);

        bool passou =
            verificarChecksum(transmitidos);

        std::cout << "Soma com transporte: "
                  << (passou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 3: checksum corrompido
    {
        std::vector<int> dados = {
            1, 0, 1, 0, 1, 0, 1, 0
        };

        auto transmitidos = adicionarChecksum(dados);

        transmitidos.back() ^= 1;

        bool detectou =
            !verificarChecksum(transmitidos);

        std::cout << "Checksum corrompido: "
                  << (detectou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 4: erros que se compensam
    {
        // Dois bytes originalmente iguais a 1.
        std::vector<int> dados = {
            0, 0, 0, 0, 0, 0, 0, 1,
            0, 0, 0, 0, 0, 0, 0, 1
        };

        auto transmitidos = adicionarChecksum(dados);

        // Primeiro byte: 1 -> 0
        transmitidos[7] ^= 1;

        // Segundo byte: 1 -> 2
        transmitidos[14] ^= 1;
        transmitidos[15] ^= 1;

        // A soma continua igual a 2.
        bool naoDetectou =
            verificarChecksum(transmitidos);

        std::cout << "Limitacao: erros compensados: "
                  << (naoDetectou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 5: quadro incompleto
    {
        std::vector<int> recebido = {1, 0, 1};

        bool rejeitou =
            !verificarChecksum(recebido);

        std::cout << "Quadro incompleto: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }
}

void testarCRC32() {
    std::cout << "\nTeste de CRC-32\n";

    std::vector<int> dados = {
        1, 0, 1, 1, 0, 0, 1, 0,
        0, 1, 0, 1, 1, 0, 1, 0
    };

    auto transmitidos = adicionarCRC32(dados);

    bool valido = verificarCRC32(transmitidos);

    std::cout << "Dados originais: ";
    for (int bit : dados) {
        std::cout << bit;
    }

    std::cout << "\nCRC calculado: ";
    for (size_t i = dados.size();
         i < transmitidos.size();
         i++) {
        std::cout << transmitidos[i];
    }

    std::cout << "\nVerificacao: "
              << (valido ? "OK" : "ERRO")
              << std::endl;

    // Simula um erro durante a transmissao.
    transmitidos[0] ^= 1;

    bool detectouErro =
        !verificarCRC32(transmitidos);

    std::cout << "Erro de um bit: "
              << (detectouErro ? "DETECTADO"
                               : "NAO DETECTADO")
              << std::endl;
}

void testarCasosEspeciaisCRC32() {
    std::cout << "\nTestes especiais de CRC-32\n";

    // TESTE 1: mensagem vazia
    {
        std::vector<int> dados;

        auto transmitidos = adicionarCRC32(dados);

        bool passou =
            transmitidos.size() == 32 &&
            verificarCRC32(transmitidos);

        std::cout << "Mensagem vazia: "
                  << (passou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 2: erro no proprio CRC
    {
        std::vector<int> dados = {
            1, 0, 1, 1, 0, 0, 1, 0
        };

        auto transmitidos = adicionarCRC32(dados);

        transmitidos.back() ^= 1;

        bool detectou =
            !verificarCRC32(transmitidos);

        std::cout << "Erro no CRC: "
                  << (detectou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 3: erros em dois bits
    {
        std::vector<int> dados = {
            1, 0, 1, 1, 0, 0, 1, 0
        };

        auto transmitidos = adicionarCRC32(dados);

        transmitidos[0] ^= 1;
        transmitidos[3] ^= 1;

        bool detectou =
            !verificarCRC32(transmitidos);

        std::cout << "Erro em dois bits: "
                  << (detectou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 4: quadro incompleto
    {
        std::vector<int> quadro = {1, 0, 1};

        bool rejeitou = !verificarCRC32(quadro);

        std::cout << "Quadro incompleto: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 5: valores invalidos
    {
        std::vector<int> quadro(32, 0);
        quadro[5] = 2;

        bool rejeitou = !verificarCRC32(quadro);

        std::cout << "Valores invalidos: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }
}

void testarReferenciaCRC32() {
    std::string texto = "123456789";

    std::vector<int> dados;

    for (unsigned char caractere : texto) {
        for (int i = 7; i >= 0; i--) {
            dados.push_back((caractere >> i) & 1);
        }
    }

    auto transmitidos = adicionarCRC32(dados);

    unsigned int crc = 0;

    for (size_t i = dados.size();
         i < transmitidos.size();
         i++) {
        crc = (crc << 1) |
              static_cast<unsigned int>(transmitidos[i]);
    }

    bool referenciaCorreta = (crc == 0xCBF43926u);
    bool verificacaoCorreta =
        verificarCRC32(transmitidos);

    std::cout << "\nReferencia CRC-32 IEEE 802\n";

    std::cout << "CRC calculado: 0x"
              << std::hex << std::uppercase
              << crc << std::dec << std::nouppercase
              << std::endl;

    std::cout << "Referencia: "
              << (referenciaCorreta ? "OK" : "ERRO")
              << std::endl;

    std::cout << "Verificacao: "
              << (verificacaoCorreta ? "OK" : "ERRO")
              << std::endl;
}

void testarHamming74() {
    std::cout << "\nTeste de Hamming(7,4)\n";

    std::vector<int> dados = {1, 0, 1, 1};

    auto codigo = codificarHamming74(dados);

    std::cout << "Dados originais: ";
    for (int bit : dados) {
        std::cout << bit;
    }

    std::cout << "\nCodigo Hamming: ";
    for (int bit : codigo) {
        std::cout << bit;
    }

    // Simula erro no terceiro bit.
    codigo[2] ^= 1;

    std::cout << "\nCodigo com erro: ";
    for (int bit : codigo) {
        std::cout << bit;
    }

    auto recuperados = decodificarHamming74(codigo);

    std::cout << "\nDados recuperados: ";
    for (int bit : recuperados) {
        std::cout << bit;
    }

    std::cout << "\nCorrecao: "
              << (recuperados == dados ? "OK" : "ERRO")
              << std::endl;
}

void testarCasosEspeciaisHamming74() {
    std::cout << "\nTestes especiais de Hamming(7,4)\n";

    std::vector<int> dados = {1, 0, 1, 1};

    // TESTE 1: mensagem sem erros
    {
        auto codigo = codificarHamming74(dados);
        auto recuperados = decodificarHamming74(codigo);

        std::cout << "Mensagem sem erros: "
                  << (recuperados == dados ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 2: erro em cada uma das sete posicoes
    {
        bool todosCorrigidos = true;

        for (int posicao = 0; posicao < 7; posicao++) {
            auto codigo = codificarHamming74(dados);

            // Altera exatamente um bit.
            codigo[posicao] ^= 1;

            auto recuperados = decodificarHamming74(codigo);

            if (recuperados != dados) {
                todosCorrigidos = false;
            }

            std::cout << "Erro na posicao "
                      << posicao + 1 << ": "
                      << (recuperados == dados ? "OK" : "ERRO")
                      << std::endl;
        }

        std::cout << "Todas as posicoes: "
                  << (todosCorrigidos ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 3: quantidade incorreta de bits
    {
        bool rejeitou = false;

        try {
            std::vector<int> dadosInvalidos = {1, 0, 1};
            codificarHamming74(dadosInvalidos);
        } catch (const std::invalid_argument&) {
            rejeitou = true;
        }

        std::cout << "Tamanho invalido: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 4: valores diferentes de zero e um
    {
        bool rejeitou = false;

        try {
            std::vector<int> dadosInvalidos = {1, 0, 2, 1};
            codificarHamming74(dadosInvalidos);
        } catch (const std::invalid_argument&) {
            rejeitou = true;
        }

        std::cout << "Bit invalido: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 5: palavra recebida incompleta
    {
        bool rejeitou = false;

        try {
            std::vector<int> codigoIncompleto = {1, 0, 1, 1};
            decodificarHamming74(codigoIncompleto);
        } catch (const std::invalid_argument&) {
            rejeitou = true;
        }

        std::cout << "Codigo incompleto: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }
}

void testarMensagemCompletaHamming() {
    std::cout << "\nTeste de mensagem completa com Hamming\n";

    std::string mensagem = "OLA";

    auto bits = textoParaBits(mensagem);
    auto codificado = adicionarHamming(bits);

    std::cout << "Mensagem original: " << mensagem << "\n";
    std::cout << "Bits originais: " << bits.size() << "\n";
    std::cout << "Bits codificados: " << codificado.size() << "\n";

    // Simula um erro em cada bloco de 7 bits.
    for (size_t i = 0; i < codificado.size(); i += 7) {
        codificado[i] ^= 1;
    }

    auto recuperados = removerHamming(codificado);
    auto textoRecuperado = bitsParaTexto(recuperados);

    std::cout << "Mensagem recuperada: "
              << textoRecuperado << "\n";

    std::cout << "Correcao: "
              << (textoRecuperado == mensagem ? "OK" : "ERRO")
              << std::endl;
}

void testarCasosEspeciaisHamming() {
    std::cout << "\nTestes especiais de Hamming completo\n";

    // TESTE 1: mensagem vazia
    {
        std::vector<int> dados;

        auto codificado = adicionarHamming(dados);
        auto recuperados = removerHamming(codificado);

        bool passou = codificado.empty() && recuperados.empty();

        std::cout << "Mensagem vazia: "
                  << (passou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 2: mensagem sem erros
    {
        auto dados = textoParaBits("OLA");

        auto codificado = adicionarHamming(dados);
        auto recuperados = removerHamming(codificado);

        std::cout << "Mensagem sem erros: "
                  << (recuperados == dados ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 3: um erro em cada bloco, em posicoes diferentes
    {
        auto dados = textoParaBits("OLA");
        auto codificado = adicionarHamming(dados);

        size_t quantidadeBlocos = codificado.size() / 7;

        for (size_t bloco = 0; bloco < quantidadeBlocos; bloco++) {
            size_t posicaoErro = bloco % 7;

            codificado[bloco * 7 + posicaoErro] ^= 1;
        }

        auto recuperados = removerHamming(codificado);

        std::cout << "Erros em blocos diferentes: "
                  << (recuperados == dados ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 4: quantidade de bits nao multipla de 4
    {
        bool rejeitou = false;

        try {
            std::vector<int> dados = {1, 0, 1};
            adicionarHamming(dados);
        } catch (const std::invalid_argument&) {
            rejeitou = true;
        }

        std::cout << "Tamanho invalido dos dados: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 5: codigo recebido nao multiplo de 7
    {
        bool rejeitou = false;

        try {
            std::vector<int> codigo = {1, 0, 1, 0, 1, 0};
            removerHamming(codigo);
        } catch (const std::invalid_argument&) {
            rejeitou = true;
        }

        std::cout << "Codigo incompleto: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 6: bit invalido nos dados
    {
        bool rejeitou = false;

        try {
            std::vector<int> dados = {1, 0, 2, 1};
            adicionarHamming(dados);
        } catch (const std::invalid_argument&) {
            rejeitou = true;
        }

        std::cout << "Bit invalido nos dados: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 7: bit invalido no codigo recebido
    {
        bool rejeitou = false;

        try {
            std::vector<int> codigo = {1, 0, 1, 0, 2, 0, 1};
            removerHamming(codigo);
        } catch (const std::invalid_argument&) {
            rejeitou = true;
        }

        std::cout << "Bit invalido no codigo: "
                  << (rejeitou ? "OK" : "ERRO")
                  << std::endl;
    }
}

void testarParidadeColunas() {
    std::cout << "\nTeste de paridade por colunas\n";

    auto dados = textoParaBits("OLA");

    auto quadro = adicionarParidadeColunas(dados);

    std::cout << "Bits originais: "
              << dados.size() << "\n";

    std::cout << "Bits transmitidos: "
              << quadro.size() << "\n";

    std::cout << "Sem erro: "
              << (verificarParidadeColunas(quadro)
                      ? "OK" : "ERRO")
              << "\n";

    // Simula a alteracao de um bit.
    quadro[3] ^= 1;

    std::cout << "Erro detectado: "
              << (!verificarParidadeColunas(quadro)
                      ? "OK" : "ERRO")
              << std::endl;
}

void testarCasosEspeciaisParidadeColunas() {
    std::cout << "\nTestes especiais de paridade por colunas\n";

    // TESTE 1: mensagem vazia
    {
        std::vector<int> dados;

        auto quadro = adicionarParidadeColunas(dados);

        bool passou = quadro.size() == 8 &&
                      verificarParidadeColunas(quadro);

        std::cout << "Mensagem vazia: "
                  << (passou ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 2: erro em um bit dos dados
    {
        auto dados = textoParaBits("OLA");
        auto quadro = adicionarParidadeColunas(dados);

        quadro[5] ^= 1;

        std::cout << "Erro nos dados: "
                  << (!verificarParidadeColunas(quadro)
                      ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 3: erro em um bit da paridade
    {
        auto dados = textoParaBits("OLA");
        auto quadro = adicionarParidadeColunas(dados);

        quadro[quadro.size() - 1] ^= 1;

        std::cout << "Erro na paridade: "
                  << (!verificarParidadeColunas(quadro)
                      ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 4: dois erros em colunas diferentes
    {
        auto dados = textoParaBits("OLA");
        auto quadro = adicionarParidadeColunas(dados);

        quadro[0] ^= 1;
        quadro[1] ^= 1;

        std::cout << "Erros em colunas diferentes: "
                  << (!verificarParidadeColunas(quadro)
                      ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 5: dois erros na mesma coluna
    {
        auto dados = textoParaBits("OLA");
        auto quadro = adicionarParidadeColunas(dados);

        quadro[0] ^= 1;
        quadro[8] ^= 1;

        std::cout << "Limitacao: dois erros na mesma coluna: "
                  << (verificarParidadeColunas(quadro)
                      ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 6: quadro incompleto
    {
        std::vector<int> quadro = {1, 0, 1, 0};

        std::cout << "Quadro incompleto: "
                  << (!verificarParidadeColunas(quadro)
                      ? "OK" : "ERRO")
                  << std::endl;
    }

    // TESTE 7: valor de bit invalido
    {
        auto dados = textoParaBits("OLA");
        auto quadro = adicionarParidadeColunas(dados);

        quadro[3] = 2;

        std::cout << "Bit invalido: "
                  << (!verificarParidadeColunas(quadro)
                      ? "OK" : "ERRO")
                  << std::endl;
    }
}

void testarTransmissaoIntegrada() {
    std::cout << "\n=== TRANSMISSAO INTEGRADA ===\n";

    // 1. Aplicacao transmissora
    std::string mensagem = "OLA";

    std::cout << "Mensagem enviada: "
              << mensagem << "\n";

    // 2. Conversao de texto para bits
    auto bits = textoParaBits(mensagem);

    std::cout << "Bits da mensagem: "
              << bits.size() << "\n";

    // 3. Camada de enlace: enquadramento
    auto quadro = enquadrarContagem(bits);

    std::cout << "Bits do quadro: "
              << quadro.size() << "\n";

    // 4. Camada fisica: modulacao NRZ-Polar
    auto sinal = codificarNRZPolar(quadro);

    // 5. Canal sem ruido
    auto sinalRecebido = adicionarRuidoAWGN(
        sinal,
        0.0,
        0.0
    );

    // 6. Camada fisica: demodulacao
    auto quadroRecebido = decodificarNRZPolar(
    sinalRecebido
    );

    // 7. Camada de enlace: desenquadramento
    auto bitsRecebidos = desenquadrarContagem(
        quadroRecebido
    );

    // 8. Aplicacao receptora
    auto mensagemRecebida = bitsParaTexto(
        bitsRecebidos
    );

    std::cout << "Mensagem recebida: "
              << mensagemRecebida << "\n";

    std::cout << "Transmissao: "
              << (mensagemRecebida == mensagem
                      ? "OK" : "ERRO")
              << std::endl;
}

void testarTransmissaoIntegradaCRC32() {
    std::cout << "\n=== TRANSMISSAO COM CRC-32 ===\n";

    std::string mensagem = "OLA";

    // TRANSMISSOR

    auto bits = textoParaBits(mensagem);

    // Acrescenta os 32 bits de verificacao.
    auto dadosComCRC = adicionarCRC32(bits);

    // Acrescenta o cabecalho de enquadramento.
    auto quadro = enquadrarContagem(dadosComCRC);

    // Converte os bits em sinal eletrico.
    auto sinal = codificarNRZPolar(quadro);

    // Canal sem ruido.
    auto sinalRecebido = adicionarRuidoAWGN(
        sinal, 0.0, 0.0
    );

    // Simula um erro no primeiro bit dos dados.
    // Os oito primeiros bits pertencem ao cabecalho.
    //sinalRecebido[8] *= -1;

    // RECEPTOR

    auto quadroRecebido = decodificarNRZPolar(
        sinalRecebido
    );

    auto dadosRecebidos = desenquadrarContagem(
        quadroRecebido
    );

    // Verifica a integridade dos dados.
    bool crcValido = verificarCRC32(dadosRecebidos);

    std::cout << "CRC valido: "
              << (crcValido ? "SIM" : "NAO")
              << "\n";

    if (crcValido) {
        // Retira os ultimos 32 bits, que sao o CRC.
        std::vector<int> bitsRecebidos(
            dadosRecebidos.begin(),
            dadosRecebidos.end() - 32
        );

        auto mensagemRecebida = bitsParaTexto(
            bitsRecebidos
        );

        std::cout << "Mensagem recebida: "
                  << mensagemRecebida << "\n";

        std::cout << "Transmissao: "
                  << (mensagemRecebida == mensagem
                          ? "OK" : "ERRO")
                  << std::endl;
    } else {
        std::cout << "Quadro rejeitado: erro detectado\n";
    }
}

void testarTransmissaoIntegradaHamming() {
    std::cout << "\n=== TRANSMISSAO COM HAMMING ===\n";

    std::string mensagem = "OLA";

    // TRANSMISSOR

    auto bits = textoParaBits(mensagem);

    // Aplica Hamming(7,4) em todos os blocos.
    auto dadosCodificados = adicionarHamming(bits);

    // Enquadramento por contagem exige bytes completos.
    // Por isso, usamos insercao de bits nesta transmissao.
    auto quadro = enquadrarInsercaoBits(dadosCodificados);

    // Camada fisica.
    auto sinal = codificarNRZPolar(quadro);

    // Canal sem ruido.
    auto sinalRecebido = adicionarRuidoAWGN(
        sinal, 0.0, 0.0
    );

    // Simula um erro no primeiro bloco Hamming.
    // Os primeiros oito bits sao a FLAG inicial.
    sinalRecebido[10] *= -1;

    // RECEPTOR

    auto quadroRecebido = decodificarNRZPolar(
        sinalRecebido
    );

    auto dadosRecebidos = desenquadrarInsercaoBits(
        quadroRecebido
    );

    // Corrige um erro por bloco.
    auto bitsRecuperados = removerHamming(
        dadosRecebidos
    );

    auto mensagemRecebida = bitsParaTexto(
        bitsRecuperados
    );

    std::cout << "Mensagem enviada: "
              << mensagem << "\n";

    std::cout << "Mensagem recebida: "
              << mensagemRecebida << "\n";

    std::cout << "Correcao: "
              << (mensagemRecebida == mensagem
                      ? "OK" : "ERRO")
              << std::endl;
}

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
    testarMensagem("OLA");
    testarMensagem("ABC");
    testarMensagem("123");
    testarMensagem("");

    std::vector<int> bitsNRZ = {0, 1, 0, 1, 0, 0, 1, 1};

    std::vector<double> sinalNRZ = codificarNRZPolar(bitsNRZ);

    std::cout << "Teste NRZ-Polar" << std::endl;

    std::cout << "Bits: ";
    for (int bit : bitsNRZ) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Sinal: ";
    for (double valor : sinalNRZ) {
        std::cout << valor << " ";
    }
    std::cout << std::endl;

    std::vector<int> bitsRecebidos = decodificarNRZPolar(sinalNRZ);

    std::cout << "Bits recebidos: ";
    for (int bit : bitsRecebidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    testarTransmissaoNRZ("OLA");

    std::vector<int> bitsManchester = {0, 1, 0, 1, 0, 0, 1, 1};

    std::vector<double> sinalManchester =
        codificarManchester(bitsManchester);

    std::cout << "\nTeste Manchester" << std::endl;

    std::cout << "Bits: ";
    for (int bit : bitsManchester) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Sinal: ";
    for (double valor : sinalManchester) {
        std::cout << valor << " ";
    }
    std::cout << std::endl;

    std::vector<int> bitsManchesterRecebidos = decodificarManchester(sinalManchester);

    std::cout << "Bits recebidos: ";
    for (int bit : bitsManchesterRecebidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    testarTransmissaoManchester("OLA");

    std::vector<int> bitsBipolar = {0, 1, 0, 1, 0, 0, 1, 1};

    std::vector<double> sinalBipolar =
        codificarBipolar(bitsBipolar);

    std::cout << "\nTeste Bipolar" << std::endl;

    std::cout << "Bits: ";
    for (int bit : bitsBipolar) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Sinal: ";
    for (double valor : sinalBipolar) {
        std::cout << valor << " ";
    }
    std::cout << std::endl;

    std::vector<int> bitsBipolarRecebidos =
        decodificarBipolar(sinalBipolar);

    std::cout << "Bits recebidos: ";
    for (int bit : bitsBipolarRecebidos) {
        std::cout << bit;
    }
    std::cout << std::endl;

    testarTransmissaoBipolar("OLA");

    std::vector<int> bitsASK = {1, 0, 1};

    std::vector<double> sinalASK = modularASK(bitsASK);

    std::cout << "\nTeste ASK" << std::endl;

    std::cout << "Bits: ";
    for (int bit : bitsASK) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Sinal ASK:" << std::endl;

    for (size_t i = 0; i < sinalASK.size(); i++) {
        std::cout << sinalASK[i] << " ";

        if ((i + 1) % 20 == 0) {
            std::cout << std::endl;
        }
    }

    std::vector<int> bitsASKRecebidos = demodularASK(sinalASK);

    std::cout << "Bits recebidos: ";

    for (int bit : bitsASKRecebidos) {
        std::cout << bit;
    }

    std::cout << std::endl;

    testarTransmissaoASK("OLA");

    std::vector<int> bitsFSK = {0, 1, 0};

    std::vector<double> sinalFSK = modularFSK(bitsFSK);

    std::cout << "\nTeste FSK" << std::endl;

    std::cout << "Bits: ";
    for (int bit : bitsFSK) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Sinal FSK:" << std::endl;

    for (size_t i = 0; i < sinalFSK.size(); i++) {
        std::cout << sinalFSK[i] << " ";

        if ((i + 1) % 20 == 0) {
            std::cout << std::endl;
        }
    }

    std::vector<int> bitsFSKRecebidos = demodularFSK(sinalFSK);

    std::cout << "Bits recebidos: ";

    for (int bit : bitsFSKRecebidos) {
        std::cout << bit;
    }

    std::cout << std::endl;

    testarTransmissaoFSK("OLA");

    testarGrupos8PSK({0, 1, 0, 0, 1, 1, 1, 1, 0, 1, 0, 0});

    std::vector<int> bits8PSK = {
    0, 0, 0,
    0, 0, 1,
    1, 0, 1
    };

    std::vector<double> sinal8PSK = modular8PSK(bits8PSK);

    std::cout << "\nTeste 8PSK" << std::endl;

    std::cout << "Quantidade de amostras: "
            << sinal8PSK.size() << std::endl;

    std::cout << "Primeira amostra de cada simbolo:" << std::endl;

    for (size_t i = 0; i < sinal8PSK.size(); i += 20) {
        std::cout << sinal8PSK[i] << std::endl;
    }


    std::vector<int> bitsTeste8PSK = {
        0, 0, 0,
        0, 0, 1,
        0, 1, 0,
        0, 1, 1,
        1, 0, 0,
        1, 0, 1,
        1, 1, 0,
        1, 1, 1
    };

    std::vector<double> sinalTeste8PSK =
        modular8PSK(bitsTeste8PSK);

    std::vector<int> bitsRecebidos8PSK =
        demodular8PSK(sinalTeste8PSK);

    std::cout << "\nTeste completo 8PSK" << std::endl;

    std::cout << "Bits enviados: ";
    for (int bit : bitsTeste8PSK) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Bits recebidos: ";
    for (int bit : bitsRecebidos8PSK) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Quantidade de amostras: "
            << sinalTeste8PSK.size() << std::endl;

    if (bitsTeste8PSK == bitsRecebidos8PSK) {
        std::cout << "Teste 8PSK: OK" << std::endl;
    } else {
        std::cout << "Teste 8PSK: ERRO" << std::endl;
    }

    testarTransmissao8PSK("OLA");
    testarTransmissao8PSK("A");
    testarTransmissao8PSK("");

    testarGrupos32QAM({
    0,1,0,0,1,
    1,1,1,0,1,
    0,0,1,1,0
    });

    std::vector<int> bits32QAM = {
    0,0,0,0,0,
    0,0,1,0,0,
    1,0,0,0,0
    };

    std::vector<double> sinal32QAM =
        modular32QAM(bits32QAM);

    std::cout << "\nTeste 32-QAM" << std::endl;

    std::cout << "Quantidade de amostras: "
            << sinal32QAM.size() << std::endl;

    std::cout << "Primeira amostra de cada simbolo:"
            << std::endl;

    for (size_t i = 0; i < sinal32QAM.size(); i += 20) {
        std::cout << sinal32QAM[i] << std::endl;
    }

    
    std::vector<int> bitsTeste32QAM;

    // Gera todos os simbolos de 00000 ate 11111
    for (int simbolo = 0; simbolo < 32; simbolo++) {

        for (int j = 4; j >= 0; j--) {
            bitsTeste32QAM.push_back((simbolo >> j) & 1);
        }
    }

    std::vector<double> sinalTeste32QAM =
        modular32QAM(bitsTeste32QAM);

    std::vector<int> bitsRecebidos32QAM =
        demodular32QAM(sinalTeste32QAM);

    std::cout << "\nTeste completo 32-QAM" << std::endl;

    std::cout << "Quantidade de simbolos: "
            << bitsTeste32QAM.size() / 5 << std::endl;

    std::cout << "Quantidade de amostras: "
            << sinalTeste32QAM.size() << std::endl;

    if (bitsTeste32QAM == bitsRecebidos32QAM) {
        std::cout << "Teste 32-QAM: OK" << std::endl;
    } else {
        std::cout << "Teste 32-QAM: ERRO" << std::endl;
    }

    testarTransmissao32QAM("OLA");
    testarTransmissao32QAM("A");
    testarTransmissao32QAM("");

    std::vector<double> sinalOriginal = {
    1.0, -1.0, 0.0, 1.0, -1.0
    };

    std::vector<double> sinalComRuido =
        adicionarRuidoAWGN(sinalOriginal, 0.0, 0.0);

    std::cout << "\nTeste AWGN sem ruido" << std::endl;

    for (double amostra : sinalComRuido) {
        std::cout << amostra << " ";
    }

    std::cout << std::endl;

    if (sinalOriginal == sinalComRuido) {
        std::cout << "Teste AWGN: OK" << std::endl;
    } else {
        std::cout << "Teste AWGN: ERRO" << std::endl;
    }

    std::vector<double> sinalTeste = {1.0, -1.0, 0.0};

    std::vector<double> resultado =
        adicionarRuidoAWGN(sinalTeste, 0.2, 0.0);

    std::cout << "\nTeste AWGN com media 0.2:" << std::endl;

    for (double valor : resultado) {
        std::cout << valor << " ";
    }

    std::cout << std::endl;

    std::string mensagemAWGN = "OLA";

    std::vector<int> bitsAWGN =
        textoParaBits(mensagemAWGN);

    std::vector<double> sinalFSKOriginalAWGN =
        modularFSK(bitsAWGN);

    std::vector<double> sinalFSKComRuido =
        adicionarRuidoAWGN(sinalFSKOriginalAWGN, 0.0, 0.1);

    std::vector<int> bitsFSKRecebidosAWGN =
        demodularFSK(sinalFSKComRuido);

    std::string mensagemFSKRecebida =
        bitsParaTexto(bitsFSKRecebidosAWGN);

    std::cout << "\nTeste FSK com AWGN" << std::endl;

    std::cout << "Mensagem enviada: "
            << mensagemAWGN << std::endl;

    std::cout << "Mensagem recebida: "
            << mensagemFSKRecebida << std::endl;

    std::cout << "Amostras originais: "
            << sinalFSKOriginalAWGN.size() << std::endl;

    std::cout << "Amostras com ruido: "
            << sinalFSKComRuido.size() << std::endl;

    if (bitsAWGN == bitsFSKRecebidosAWGN) {
        std::cout << "Transmissao: OK" << std::endl;
    } else {
        std::cout << "Transmissao: ERRO" << std::endl;
    }

    testarFSKComDiferentesRuidos();


    std::vector<int> dadosContagem = textoParaBits("OLA");

    std::vector<int> quadroContagem =
        enquadrarContagem(dadosContagem);

    std::vector<int> dadosRecuperados =
        desenquadrarContagem(quadroContagem);

    std::cout << "\nTeste de contagem de caracteres"
            << std::endl;

    std::cout << "Quadro: ";
    for (int bit : quadroContagem) {
        std::cout << bit;
    }
    std::cout << std::endl;

    std::cout << "Mensagem recuperada: "
            << bitsParaTexto(dadosRecuperados)
            << std::endl;

    if (dadosContagem == dadosRecuperados) {
        std::cout << "Teste de enquadramento: OK"
                << std::endl;
    } else {
        std::cout << "Teste de enquadramento: ERRO"
                << std::endl;
    }

    testarCasosEspeciaisContagem();


    std::vector<int> dadosStuffing = {
        // Letra A
        0,1,0,0,0,0,0,1,

        // FLAG (00001111)
        0,0,0,0,1,1,1,1,

        // ESC (00011011)
        0,0,0,1,1,0,1,1,

        // Letra B
        0,1,0,0,0,0,1,0
    };

    std::vector<int> quadroStuffing =
        enquadrarInsercaoBytes(dadosStuffing);

    std::vector<int> dadosRecuperadosStuffing =
        desenquadrarInsercaoBytes(quadroStuffing);

    std::cout << "\nTeste de insercao de bytes" << std::endl;

    std::cout << "Bytes originais: "
            << dadosStuffing.size() / 8 << std::endl;

    std::cout << "Bytes transmitidos: "
            << quadroStuffing.size() / 8 << std::endl;

    if (dadosStuffing == dadosRecuperadosStuffing) {
        std::cout << "Teste de insercao de bytes: OK"
                << std::endl;
    } else {
        std::cout << "Teste de insercao de bytes: ERRO"
                << std::endl;
    }

    testarCasosEspeciaisInsercaoBytes();


    std::vector<int> dadosBitStuffing = {
        0, 1, 1, 1, 1, 1, 1, 0
    };

    std::vector<int> quadroBitStuffing =
        enquadrarInsercaoBits(dadosBitStuffing);

    std::vector<int> recuperadosBitStuffing =
        desenquadrarInsercaoBits(quadroBitStuffing);

    std::cout << "\nTeste de insercao de bits\n";

    std::cout << "Dados originais: ";
    for (int bit : dadosBitStuffing) {
        std::cout << bit;
    }

    std::cout << "\nQuadro transmitido: ";
    for (int bit : quadroBitStuffing) {
        std::cout << bit;
    }

    std::cout << "\nDados recuperados: ";
    for (int bit : recuperadosBitStuffing) {
        std::cout << bit;
    }

    std::cout << "\nTeste: "
            << (dadosBitStuffing == recuperadosBitStuffing
                ? "OK" : "ERRO")
            << std::endl;

    testarCasosEspeciaisInsercaoBits();

    testarParidadePar();

    testarCasosEspeciaisParidade();

    testarChecksum();

    testarCasosEspeciaisChecksum();

    testarCRC32();

    testarCasosEspeciaisCRC32();

    testarReferenciaCRC32();

    testarHamming74();

    testarCasosEspeciaisHamming74();

    testarMensagemCompletaHamming();

    testarCasosEspeciaisHamming();

    testarParidadeColunas();

    testarCasosEspeciaisParidadeColunas();

    testarTransmissaoIntegrada();

    testarTransmissaoIntegradaCRC32();

    testarTransmissaoIntegradaHamming();

    testarTransmissaoConfiguravel();

    return 0;
}
