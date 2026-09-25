#include "CamadaEnlace.hpp"

#include<stdexcept>

std::vector<int> enquadrarContagem(const std::vector<int> &bits){
    if(bits.size() % 8 != 0){
        throw std::invalid_argument("Os dados devem conter bytes completos");
    }

    size_t quantidadeBytes = bits.size()/8;

    if(quantidadeBytes > 254){
        throw std::invalid_argument("Quadro excede o tamanho permitido");
    }

    int tamanhoQuadro = static_cast<int>(quantidadeBytes) + 1;

    std::vector<int> quadro;

    for(int i=7;i>=0;i--){
        quadro.push_back((tamanhoQuadro >> i) & 1);
    }

    quadro.insert(quadro.end(),bits.begin(),bits.end());

    return quadro;

}

std::vector<int> desenquadrarContagem(const std::vector<int> &quadro){
    if(quadro.size() < 8 || quadro.size() % 8 != 0){
        throw std::invalid_argument("Quadro incompleto ou invalido");
    }

    int tamanhoQuadro = 0;

    for(int i=0;i<8;i++){
        tamanhoQuadro = (tamanhoQuadro << 1) | quadro[i];
    }

    if(tamanhoQuadro == 0 || static_cast<size_t>(tamanhoQuadro) != quadro.size() / 8){
        throw std::invalid_argument("Tamanho do quadro incorreto");
    }

    return std::vector<int>(quadro.begin()+8,quadro.end());
}