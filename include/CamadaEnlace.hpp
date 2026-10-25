/* =========================================================================
 * Ficheiro: CamadaEnlace.hpp
 * Descrição: Declarações das funções da camada de enlace. Inclui os protocolos
 *            de enquadramento (formatação dos dados em blocos) e os mecanismos 
 *            de controlo de erros (deteção e correção - FEC).
 * ========================================================================= */

#ifndef CAMADA_ENLACE_HPP
#define CAMADA_ENLACE_HPP

#include <vector>

/* 
 * =========================================================================
 * ENQUADRAMENTO
 * Prepara o payload da aplicação organizando-o estruturalmente em quadros.
 * ========================================================================= 
 */

// Contagem de caracteres: O primeiro byte indica o tamanho total do quadro
std::vector<int> enquadrarContagem(const std::vector<int>& bits);
std::vector<int> desenquadrarContagem(const std::vector<int>& quadro);

// Inserção de Bytes (Byte Stuffing): Usa flags (0x0F) e escape (0x1B)
std::vector<int> enquadrarInsercaoBytes(const std::vector<int>& bits);
std::vector<int> desenquadrarInsercaoBytes(const std::vector<int>& quadro);

// Inserção de Bits (Bit Stuffing): Usa a flag 01111110 e quebra sequências de '1's
std::vector<int> enquadrarInsercaoBits(const std::vector<int>& bits);
std::vector<int> desenquadrarInsercaoBits(const std::vector<int>& quadro);

// Entrelaçamento: Organiza os dados numa matriz para mitigar erros em rajada
std::vector<int> enquadrarEntrelacamento(const std::vector<int>& bits);
std::vector<int> desenquadrarEntrelacamento(const std::vector<int>& quadro);


/* 
 * =========================================================================
 * CONTROLO DE ERROS
 * Adiciona redundância para garantir a integridade dos dados no canal.
 * ========================================================================= 
 */

// Bit de Paridade Par: Garante que o número total de bits '1' é par
std::vector<int> adicionarParidadePar(const std::vector<int>& bits);
bool verificarParidadePar(const std::vector<int>& bits);

// Paridade por Colunas (Bidimensional)
std::vector<int> adicionarParidadeColunas(const std::vector<int>& bits);
bool verificarParidadeColunas(const std::vector<int>& quadro);

// Checksum: Soma matemática de bytes com tratamento de overflow (vai um)
std::vector<int> adicionarChecksum(const std::vector<int>& bits);
bool verificarChecksum(const std::vector<int>& bits);

// CRC-32 (IEEE 802): Verificação polinomial robusta para blocos maiores
std::vector<int> adicionarCRC32(const std::vector<int>& bits);
bool verificarCRC32(const std::vector<int>& quadro);

// Código de Hamming (FEC): Adiciona paridades cruzadas para correção de falhas simples
std::vector<int> codificarHamming(const std::vector<int>& bits);
std::vector<int> decodificarHamming(const std::vector<int>& codigo);
std::vector<int> adicionarHamming(const std::vector<int>& bits);
std::vector<int> removerHamming(const std::vector<int>& codigo);

#endif