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

    return 0;
}