#ifndef CAMADA_FISICA_HPP
#define CAMADA_FISICA_HPP

#include<vector>

std::vector<double> codificarNRZPolar(const std::vector<int> &bits); //bits -> sinal eletrico
std::vector<int> decodificarNRZPolar(const std::vector<double> &sinal); //sinal eletrico -> bits

std::vector<double> codificarManchester(const std::vector<int> &bits);
std::vector<int> decodificarManchester(const std::vector<double> &sinal);

std::vector<double> codificarBipolar(const std::vector<int> &bits);
std::vector<int> decodificarBipolar(const std::vector<double> &sinal);

std::vector<double> modularASK(const std::vector<int> &bits);
std::vector<int> demodularASK(const std::vector<double> &sinal);

std::vector<double> modularFSK(const std::vector<int> &bits);
std::vector<int> demodularFSK(const std::vector<double> &sinal);

std::vector<double> modular8PSK(const std::vector<int> &bits);
std::vector<int> demodular8PSK(const std::vector<double> &sinal);

std::vector<double> modular32QAM(const std::vector<int> &bits);
std::vector<int> demodular32QAM(const std::vector<double> &sinal);

std::vector<double> adicionarRuidoAWGN(const std::vector<double> &sinal,double media,double desvioPadrao);

#endif