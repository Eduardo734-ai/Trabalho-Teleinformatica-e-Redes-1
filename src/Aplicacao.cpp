/* =========================================================================
 * Arquivo: Aplicacao.cpp
 * Descrição: Implementação da camada de aplicação (chat). Responsável por
 *            fazer a tradução entre a mensagem em texto (caracteres ASCII)
 *            e o fluxo de bits (0s e 1s) exigido pelas camadas inferiores.
 * ========================================================================= */

#include "Aplicacao.hpp"

/*
 * Função: textoParaBits
 * ---------------------
 * [Transmissor] Converte uma string (mensagem do usuário) num vetor de inteiros
 * representando bits. Cada caractere ASCII é decomposto em 8 bits, lidos do
 * mais significativo (MSB) para o menos significativo (LSB).
 */
std::vector<int> textoParaBits(const std::string& texto) {
    std::vector<int> bits;

    for (unsigned char caractere : texto) {
        for (int i = 7; i >= 0; i--) {
            bits.push_back((caractere >> i) & 1);
        }
    }
    return bits;
}

/*
 * Função: bitsParaTexto
 * ---------------------
 * [Receptor] Realiza a operação inversa. Agrupa o fluxo de bits validado pelas
 * camadas física e de enlace de 8 em 8, reconstruindo os caracteres ASCII
 * originais para exibir a mensagem na interface.
 */
std::string bitsParaTexto(const std::vector<int>& bits) {
    std::string texto;

    for (size_t i = 0; i + 7 < bits.size(); i += 8) {
        unsigned char caractere = 0;
        for (int j = 0; j < 8; j++) {
            caractere = static_cast<unsigned char>((caractere << 1) | bits[i + j]);
        }
        texto += static_cast<char>(caractere);
    }
    return texto;
}
