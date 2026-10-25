/* =========================================================================
 * Ficheiro: Aplicacao.hpp
 * Descrição: Declarações da camada de aplicação. Contém as funções 
 *            responsáveis pela conversão da mensagem de texto (chat) 
 *            para o fluxo de bits e vice-versa.
 * ========================================================================= */

#ifndef APLICACAO_HPP
#define APLICACAO_HPP

#include <string>
#include <vector>

/* 
 * Função: textoParaBits
 * ---------------------
 * Converte a string digitada pelo utilizador num vetor de bits, 
 * mapeando cada caractere para o seu valor binário de 8 bits (ASCII).
 */
std::vector<int> textoParaBits(const std::string& texto);

/* 
 * Função: bitsParaTexto
 * ---------------------
 * Converte o fluxo de bits recebido de volta para uma string legível,
 * agrupando os bits de 8 em 8 e traduzindo-os para caracteres ASCII.
 */
std::string bitsParaTexto(const std::vector<int>& bits);

#endif