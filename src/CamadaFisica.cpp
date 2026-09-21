#include "CamadaFisica.hpp"
#include <cmath>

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

std::vector<double> modularASK(const std::vector<int> &bits){
    std::vector<double> sinal;

    const double amplitude = 1.0;
    const int amostraPorBit = 20;
    const double pi = 3.141592653589793;

    for(int bit : bits){
        for(int i=0;i<amostraPorBit;i++){
            double t = static_cast<double>(i) / amostraPorBit;
            if(bit == 1){
                double valor = amplitude*sin(2.0*pi*t);
                sinal.push_back(valor);
            }else{
                sinal.push_back(0.0);
            }
        }
    }
    return sinal;
}

std::vector<int> demodularASK(const std::vector<double> &sinal){
    std::vector<int> bits;

    const int amostrasPorBit = 20;
    const double limiar = 0.5;

    for(size_t i = 0;i+amostrasPorBit<=sinal.size();i+=amostrasPorBit){
        double maiorAmplitude = 0.0;

        for(int j=0;j<amostrasPorBit;j++){
            double amplitude = std::abs(sinal[i+j]);

            if(amplitude > maiorAmplitude){
                maiorAmplitude = amplitude;
            }
        }
        if(maiorAmplitude > limiar){
            bits.push_back(1);
        }else{
            bits.push_back(0);
        }
    }
    return bits;
}

std::vector<double> modularFSK(const std::vector<int> &bits){
    std::vector<double> sinal;

    const double amplitude = 1.0;
    const int amostrasPorBit = 20;
    const double pi = 3.141592653589793;

    const double frequencia0 = 1.0;
    const double frequencia1 = 2.0;

    for(int bit : bits){
        for(int i=0; i<amostrasPorBit;i++){
            double t = static_cast<double>(i)/amostrasPorBit;
            if(bit == 0){
                double valor = amplitude * sin(2.0*pi*frequencia0*t);
                sinal.push_back(valor);
            }else{
                double valor = amplitude * sin(2.0 * pi * frequencia1 * t);
                sinal.push_back(valor);
            }
        }
    }
    return sinal;
}

std::vector<int> demodularFSK(const std::vector<double> &sinal){
    std::vector<int> bits;

    const int amostrasPorBit = 20;
    const double pi = 3.141592653589793;

    const double frequencia0 = 1.0;
    const double frequencia1 = 2.0;

    for(size_t i = 0;i+amostrasPorBit <= sinal.size();i+=amostrasPorBit){
        double correlacao0 = 0.0;
        double correlacao1 = 0.0;

        for(int j=0;j<amostrasPorBit;j++){
            double t = static_cast<double>(j)/amostrasPorBit;

            double referencia0 = sin(2.0*pi*frequencia0*t);
            double referencia1 = sin(2.0*pi*frequencia1*t);

            correlacao0 += sinal[i+j] * referencia0;
            correlacao1 += sinal[i+j] * referencia1;
        }
        if(correlacao0 > correlacao1){
            bits.push_back(0);
        }else{
            bits.push_back(1);
        }
    }
    return bits;
}