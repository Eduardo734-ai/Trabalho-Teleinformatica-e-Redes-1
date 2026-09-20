#include "CamadaFisica.hpp"

std::vector<double> codificarNRZPolar(const std::vector<int> &bits){
    std::vector<double> sinal;

    for(int bit:bits){
        if(bit == 1){
            sinal.push_back(1.0);
        }else{
            sinal.push_back(-1.0);
        }
    }
    return sinal;
}

std::vector<int> decodificarNRZPolar(const std::vector<double> &sinal){
    std::vector<int> bits;

    for(double valor : sinal){
        if(valor > 0.0){
            bits.push_back(1);
        }else{
            bits.push_back(0);
        }
    }
    return bits;
}