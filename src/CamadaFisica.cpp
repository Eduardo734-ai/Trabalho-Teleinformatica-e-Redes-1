#include "CamadaFisica.hpp"
#include <cmath>
#include<random>
#include<stdexcept>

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

    const double limiar = 0.5;

    for(double amostra : sinal){
        if(amostra > -limiar && amostra < limiar){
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
    const double pi = 3.141592653589793;
    const double limiar = 0.5;

    for(std::size_t i = 0;i+amostrasPorBit <= sinal.size();i+=amostrasPorBit){
        double correlacao = 0.0;

        for(int j=0;j<amostrasPorBit;j++){
            double t = static_cast<double>(j) / amostrasPorBit;
            double portadora = sin(2.0 * pi * t);
            correlacao += sinal[i+j] * portadora;
        }
        correlacao *= 2.0 / amostrasPorBit;
        if(correlacao > limiar){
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

std::vector<double> modular8PSK(const std::vector<int> &bits){
    std::vector<double> sinal;

    const double amplitude = 1.0;
    const int amostraPorSimbolo = 20;
    const double pi = 3.141592653589793;

    const double fases[8] = {0.0,45.0,225.0,180.0,315.0,90.0,270.0,135.0};

    for(size_t i=0;i+2<bits.size();i+=3){
        int simbolo = bits[i]*4+bits[i+1]*2+bits[i+2];

        double fase=fases[simbolo]*pi/180.0;
        for(int j=0;j<amostraPorSimbolo;j++){
            double t = static_cast<double>(j)/amostraPorSimbolo;

            double valor = amplitude*cos(2.0*pi*t+fase);
            sinal.push_back(valor);
        }
    }
    return sinal;
}

std::vector<int> demodular8PSK(const std::vector<double> &sinal){
    std::vector<int> bits;

    const int amostrasPorSimbolo = 20;
    const double pi = 3.141592653589793;

    const double fases[8] = {0.0,45.0,225.0,180.0,315.0,90.0,270.0,135.0};

    for(size_t i=0;i+amostrasPorSimbolo <= sinal.size();i+=amostrasPorSimbolo){
        double componenteI = 0.0;
        double componenteQ = 0.0;

        for(int j=0;j<amostrasPorSimbolo;j++){
            double t = static_cast<double>(j)/amostrasPorSimbolo;
            componenteI += sinal[i+j] *cos(2.0*pi*t);
            componenteQ -= sinal[i+j] *sin(2.0*pi*t);
        }
        double maiorCorrelacao = -1e100;
        int simboloRecebido = 0;

        for(int simbolo = 0;simbolo<8;simbolo++){
            double fase = fases[simbolo] * pi/180.0;

            double correlacao = componenteI*cos(fase)+componenteQ*sin(fase);

            if(correlacao > maiorCorrelacao){
                maiorCorrelacao = correlacao;
                simboloRecebido = simbolo;
            }
        }
        bits.push_back((simboloRecebido >> 2) & 1);
        bits.push_back((simboloRecebido >> 1) & 1);
        bits.push_back(simboloRecebido & 1);
    }
    return bits;
}

std::vector<double> modular32QAM(const std::vector<int> &bits){
    std::vector<double> sinal;
    
    const int amostraPorSimbolo = 20;
    const double pi = 3.141592653589793;

    for(size_t i = 0;i+4 < bits.size();i+=5){
        int simbolo = 0;
        for(int j=0;j<5;j++){
            simbolo = (simbolo<<1) | bits[i + j];
        }
        double I = 0.0;
        double Q = 0.0;

        if(simbolo < 4){
            I = (simbolo & 1) ? 0.25 : -0.25;
            Q = (simbolo & 2) ? 0.25 : -0.25;
        }else if(simbolo < 16){
            int posicao = simbolo - 4;
            double angulo = 2.0*pi*posicao / 12.0;

            I = 0.65 * cos(angulo);
            Q = 0.65 * sin(angulo);
        }else{
            int posicao = simbolo - 16;
            double angulo = 2.0 * pi * posicao / 16.0;

            I = cos(angulo);
            Q = sin(angulo);
        }
        for(int j=0;j<amostraPorSimbolo;j++){
            double t = static_cast<double>(j)/amostraPorSimbolo;

            double valor = I * cos(2.0*pi*t) - Q*sin(2.0*pi*t);

            sinal.push_back(valor);
        }
    }
    return sinal;
}

std::vector<int> demodular32QAM(const std::vector<double> &sinal){
    std::vector<int> bits;

    const int amostrasPorSimbolo = 20;
    const double pi = 3.141592653589793;

    for(size_t i = 0;i+amostrasPorSimbolo<= sinal.size();i+=amostrasPorSimbolo){
        double componenteI = 0.0;
        double componenteQ = 0.0;
        
        for(int j = 0;j< amostrasPorSimbolo;j++){
            double t = static_cast<double>(j)/amostrasPorSimbolo;

            componenteI +=sinal[i+j]*cos(2.0*pi*t);
            componenteQ -=sinal[i+j]*sin(2.0*pi*t);
        }
        componenteI *= 2.0/amostrasPorSimbolo;
        componenteQ *=2.0/amostrasPorSimbolo;
        
        double menorDistancia = 1e100;
        int simboloRecebido = 0;

        for(int simbolo = 0;simbolo < 32;simbolo++){
            double I = 0.0;
            double Q = 0.0;

            if(simbolo < 4){
                I = (simbolo & 1) ? 0.25 : -0.25;
                Q = (simbolo & 2) ? 0.25 : -0.25;
            }else if(simbolo < 16){
                int posicao = simbolo - 4;
                double angulo = 2.0*pi*posicao/12.0;

                I = 0.65*cos(angulo);
                Q = 0.65*sin(angulo);
            }else{
                int posicao = simbolo - 16;
                double angulo = 2.0*pi*posicao/16;

                I = cos(angulo);
                Q = sin(angulo);
            }
            double distancia = (componenteI - I) * (componenteI - I) + (componenteQ - Q) * (componenteQ - Q);

            if(distancia < menorDistancia){
                menorDistancia = distancia;
                simboloRecebido = simbolo;
            }
        }
        for(int j = 4;j>=0;j--){
            bits.push_back((simboloRecebido >> j) & 1);
        }
    }
    return bits;
}

std::vector<double> adicionarRuidoAWGN(const std::vector<double> &sinal,double media,double desvioPadrao){
    if(desvioPadrao < 0.0){
        throw std::invalid_argument("O devio-padrao nao pode ser negativo");
    }

    std::vector<double> sinalComRuido;

    std::random_device dispositivo;
    std::mt19937 gerador(dispositivo());

    std::normal_distribution<double> distribuicao(media,desvioPadrao == 0.0?1.0:desvioPadrao);

    for(double amostra : sinal){
        double ruido = 0.0;

        if(desvioPadrao == 0.0){
            ruido = media;
        }else{
            ruido = distribuicao(gerador);
        }
        sinalComRuido.push_back(amostra+ruido);
    }
    return sinalComRuido;
}