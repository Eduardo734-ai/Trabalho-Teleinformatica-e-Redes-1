#include <iostream>
#include <string>
#include <vector>

#include "Aplicacao.hpp"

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

int main() {
    testarMensagem("OLA");
    testarMensagem("ABC");
    testarMensagem("123");
    testarMensagem("");

    return 0;
}