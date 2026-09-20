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

std::vector<double> codificarManchester(const std::vector<int> &bits){
    std::vector<double> sinal;

    for(int bit:bits){
        if(bit == 0){
            sinal.push_back(-1.0);
            sinal.push_back(1.0);
        }else{
            sinal.push_back(1.0);
            sinal.push_back(-1.0);
        }
    }
    return sinal;
}

std::vector<int> decodificarManchester(const std::vector<double> &sinal){
    std::vector<int> bits;

    for(size_t i=0;i+1<sinal.size();i+=2){
        if(sinal[i]<0.0 && sinal[i+1] > 0.0){
            bits.push_back(0);
        }else if(sinal[i] > 0.0 && sinal[i+1] < 0.0){
            bits.push_back(1);
        }
    }
    return bits;
}

std::vector<double> codificarBipolar(const std::vector<int> &bits){
    std::vector<double> sinal;

    double polaridade = 1.0;

    for(int bit : bits){
        if(bit == 0){
            sinal.push_back(0.0);
        }else{
            sinal.push_back(polaridade);
            polaridade = -polaridade;
        }
    }
    return sinal;
}

std::vector<int> decodificarBipolar(const std::vector<double> &sinal){
    std::vector<int> bits;

    for(double valor : sinal){
        if(valor == 0.0){
            bits.push_back(0);
        }else{
            bits.push_back(1);
        }
    }
    return bits;
}