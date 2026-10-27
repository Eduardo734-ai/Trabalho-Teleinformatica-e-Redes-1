/* =========================================================================
 * Arquivo: CamadaEnlace.hpp
 * Descrição: Declarações da camada de enlace. Inclui os protocolos de
 *            enquadramento, os mecanismos de controle de erros (detecção e
 *            correção - FEC) e as rotinas da camada de enlace transmissora
 *            e receptora, que dividem a mensagem em quadros e os recuperam.
 * ========================================================================= */

#ifndef CAMADA_ENLACE_HPP
#define CAMADA_ENLACE_HPP

#include "Configuracao.hpp"

#include <cstddef>
#include <string>
#include <vector>

/*
 * =========================================================================
 * ENQUADRAMENTO
 * Cada função "enquadrar" monta um quadro a partir do seu conteúdo
 * (dados + EDC); cada "desenquadrar" faz o inverso para um quadro isolado.
 * =========================================================================
 */

// Contagem de caracteres: o primeiro byte indica o tamanho total do quadro
std::vector<int> enquadrarContagem(const std::vector<int>& bits);
std::vector<int> desenquadrarContagem(const std::vector<int>& quadro);

// Inserção de bytes (byte stuffing): usa flags (0x0F) e escape (0x1B)
std::vector<int> enquadrarInsercaoBytes(const std::vector<int>& bits);
std::vector<int> desenquadrarInsercaoBytes(const std::vector<int>& quadro);

// Inserção de bits (bit stuffing): usa a flag 01111110 e quebra sequências de '1's
std::vector<int> enquadrarInsercaoBits(const std::vector<int>& bits);
std::vector<int> desenquadrarInsercaoBits(const std::vector<int>& quadro);

// Entrelaçamento: organiza os dados numa matriz para espalhar erros em rajada
std::vector<int> enquadrarEntrelacamento(const std::vector<int>& bits);
std::vector<int> desenquadrarEntrelacamento(const std::vector<int>& quadro);


/*
 * =========================================================================
 * CONTROLE DE ERROS
 * Adiciona redundância (EDC) para verificar a integridade dos dados.
 * =========================================================================
 */

// Bit de paridade par: garante que o número total de bits '1' é par
std::vector<int> adicionarParidadePar(const std::vector<int>& bits);
bool verificarParidadePar(const std::vector<int>& bits);

// Paridade por colunas: um bit de paridade para cada posição de bit dos bytes (8 colunas)
std::vector<int> adicionarParidadeColunas(const std::vector<int>& bits);
bool verificarParidadeColunas(const std::vector<int>& quadro);

// Checksum: soma em complemento de um, em palavras de 8, 16 ou 32 bits
std::vector<int> adicionarChecksum(const std::vector<int>& bits, int tamanhoBits);
bool verificarChecksum(const std::vector<int>& quadro, int tamanhoBits);

// CRC-32 (IEEE 802): divisão polinomial pelo gerador 0x04C11DB7
std::vector<int> adicionarCRC32(const std::vector<int>& bits);
bool verificarCRC32(const std::vector<int>& quadro);

// Código de Hamming (FEC): paridades nas posições potência de 2; corrige 1 bit.
// decodificarHamming informa em posicaoCorrigida o bit invertido (0 = nenhum).
std::vector<int> codificarHamming(const std::vector<int>& bits);
std::vector<int> decodificarHamming(const std::vector<int>& codigo, std::size_t& posicaoCorrigida);


/*
 * =========================================================================
 * CAMADA DE ENLACE TRANSMISSORA E RECEPTORA
 * =========================================================================
 */

// Um quadro montado pelo transmissor, guardado em cada etapa para a interface
struct QuadroTransmitido {
    std::vector<int> dados;          // carga útil vinda da aplicação
    std::vector<int> comControle;    // dados + EDC (saída da detecção/correção)
    std::vector<int> enquadrado;     // quadro completo (saída do enquadramento)
};

struct ResultadoEnlaceTransmissor {
    std::vector<QuadroTransmitido> quadros;
    std::vector<int> fluxo;          // quadros em sequência, entregues à camada física
};

// Como o receptor tratou cada quadro
enum class SituacaoQuadro {
    ACEITO,       // EDC conferiu
    CORRIGIDO,    // Hamming corrigiu um bit
    DESCARTADO    // erro detectado (ou quadro malformado): dados descartados
};

// Um quadro separado pelo receptor, guardado em cada etapa para a interface
struct QuadroRecebido {
    std::vector<int> enquadrado;     // bits do quadro como chegaram do meio
    std::vector<int> comControle;    // após o desenquadramento (dados + EDC)
    std::vector<int> dados;          // após a verificação (vazio se descartado)
    SituacaoQuadro situacao = SituacaoQuadro::DESCARTADO;
    std::string detalhe;             // explicação mostrada na interface
};

struct ResultadoEnlaceReceptor {
    std::vector<QuadroRecebido> quadros;
    std::vector<int> dados;          // cargas dos quadros aceitos, na ordem
    std::string aviso;               // problema ao separar os quadros do fluxo
};

// Tamanho, em bytes, do conteúdo de um quadro (dados + EDC) com essa quantidade de dados
std::size_t bytesComControle(std::size_t bytesDados, const Configuracao& configuracao);

// Descrição do EDC usado, para a interface (ex.: "CRC-32: 32 bits por quadro")
std::string descricaoEDC(const Configuracao& configuracao);

// Transmissor: divide os bits em quadros, adiciona o EDC e enquadra cada um
ResultadoEnlaceTransmissor camadaEnlaceTransmissora(const std::vector<int>& bits,
                                                    const Configuracao& configuracao);

// Receptor: separa os quadros do fluxo, verifica/corrige o EDC e junta os dados válidos
ResultadoEnlaceReceptor camadaEnlaceReceptora(const std::vector<int>& fluxo,
                                              const Configuracao& configuracao);

#endif
