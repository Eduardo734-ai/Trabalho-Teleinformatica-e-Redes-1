#ifndef CAMADA_FISICA_HPP
#define CAMADA_FISICA_HPP

#include<vector>

std::vector<double> codificarNRZPolar(const std::vector<int> &bits); //bits -> sinal eletrico
std::vector<int> decodificarNRZPolar(const std::vector<double> &sinal); //sinal eletrico -> bits

#endif