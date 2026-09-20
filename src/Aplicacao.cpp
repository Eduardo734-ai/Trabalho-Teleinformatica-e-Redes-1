#include"Aplicacao.hpp"

std::vector<int> textoParaBits(const std::string &texto){
    std::vector<int> bits;

    for(unsigned char caractere : texto){
        for(int i=7;i>=0;i--){
            bits.push_back((caractere >> i) & 1);
        }
    }
    return bits;
}

std::string bitsParaTexto(const std::vector<int> &bits){
    std::string texto;

    for(size_t i=0;i+7<bits.size();i+=8){
        unsigned char caractere = 0;
        for(int j=0;j<8;j++){
            caractere = (caractere << 1) | bits[i+j];
        }
        texto+=caractere;
    }
    return texto;
}