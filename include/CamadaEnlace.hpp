#ifndef CAMADA_ENLACE_HPP
#define CAMADA_ENLACE_HPP

#include<vector>

std::vector<int> enquadrarContagem(const std::vector<int> &bits);
std::vector<int> desenquadrarContagem(const std::vector<int> &quadro);

std::vector<int> enquadrarInsercaoBytes(const std::vector<int> &bits);
std::vector<int> desenquadrarInsercaoBytes(const std::vector<int> &quadro);

std::vector<int> enquadrarInsercaoBits(const std::vector<int> &bits);
std::vector<int> desenquadrarInsercaoBits(const std::vector<int> &quadro);

std::vector<int> adicionarParidadePar(const std::vector<int> &bits);
bool verificarParidadePar(const std::vector<int> &bits);

std::vector<int> adicionarChecksum(const std::vector<int> &bits);
bool verificarChecksum(const std::vector<int> &bits);

std::vector<int> adicionarCRC32(const std::vector<int> &bits);
bool verificarCRC32(const std::vector<int> &quadro);

std::vector<int> codificarHamming74(const std::vector<int> &bits);
std::vector<int> decodificarHamming74(const std::vector<int> &codigo);

std::vector<int> adicionarHamming(const std::vector<int> &bits);
std::vector<int> removerHamming(const std::vector<int> &codigo);

std::vector<int> adicionarParidadeColunas(const std::vector<int> &bits);
bool verificarParidadeColunas(const std::vector<int> &quadro);

std::vector<int> enquadrarEntrelacamento(const std::vector<int> &bits);
std::vector<int> desenquadrarEntrelacamento(const std::vector<int> &quadro);

#endif