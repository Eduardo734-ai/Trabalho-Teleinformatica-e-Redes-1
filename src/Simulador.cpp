#include <iostream>
#include <string>
#include <vector>

#include "Aplicacao.hpp"
#include "CamadaFisica.hpp"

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

    return 0;
}