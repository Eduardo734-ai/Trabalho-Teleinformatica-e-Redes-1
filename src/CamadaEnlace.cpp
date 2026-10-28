/* =========================================================================
 * Arquivo: CamadaEnlace.cpp
 * Descrição: Implementação da camada de enlace: protocolos de enquadramento,
 *            controle de erros (detecção e correção) e as rotinas da camada
 *            de enlace transmissora e receptora.
 *
 *            Organização de cada quadro (ordem da Figura 1 do enunciado):
 *              Transmissor: dados -> detecção/correção (EDC) -> enquadramento
 *              Receptor:    desenquadramento -> verificação/correção -> dados
 *            O enquadramento fica por fora, delimitando dados + EDC, para que
 *            o receptor consiga separar os quadros de um fluxo contínuo.
 * ========================================================================= */

#include "CamadaEnlace.hpp"

#include <algorithm>
#include <stdexcept>

/*
 * Funções auxiliares usadas apenas neste arquivo.
 */
namespace {

const int FLAG_BYTE = 0x0F;                               // flag da inserção de bytes
const int ESC_BYTE = 0x1B;                                // escape da inserção de bytes
const std::vector<int> FLAG_BITS = {0, 1, 1, 1, 1, 1, 1, 0}; // flag da inserção de bits

// Lê 8 bits a partir de "posicao" (do mais para o menos significativo)
int lerByte(const std::vector<int>& bits, std::size_t posicao) {
    int byte = 0;
    for (int j = 0; j < 8; j++) byte = (byte << 1) | bits[posicao + j];
    return byte;
}

// Acrescenta "quantidadeBits" bits de "valor" ao final do vetor (MSB primeiro)
void anexarValor(std::vector<int>& bits, unsigned long valor, int quantidadeBits) {
    for (int i = quantidadeBits - 1; i >= 0; i--) bits.push_back(static_cast<int>((valor >> i) & 1ul));
}

// Completa com zeros até fechar um número inteiro de bytes
std::vector<int> completarByte(std::vector<int> bits) {
    while (bits.size() % 8 != 0) bits.push_back(0);
    return bits;
}

// Recorte [inicio, fim) de um vetor de bits
std::vector<int> recorte(const std::vector<int>& bits, std::size_t inicio, std::size_t fim) {
    return std::vector<int>(bits.begin() + static_cast<long>(inicio), bits.begin() + static_cast<long>(fim));
}

// Garante que o vetor só contém 0 e 1
void validarBits(const std::vector<int>& bits) {
    for (int bit : bits) {
        if (bit != 0 && bit != 1) throw std::invalid_argument("Os dados devem conter apenas bits 0 ou 1");
    }
}

// Hamming: menor quantidade r de bits de paridade tal que 2^r >= m + r + 1
std::size_t bitsParidadeHamming(std::size_t m) {
    std::size_t r = 0;
    while ((static_cast<std::size_t>(1) << r) < (m + r + 1)) ++r;
    return r;
}

// Checksum: soma em complemento de um de palavras de "tamanhoPalavra" bits.
// A última palavra é completada com zeros (como no checksum da Internet).
unsigned long somaComplementoUm(const std::vector<int>& bits, std::size_t quantidadeBits, int tamanhoPalavra) {
    const unsigned long long mascara = (1ull << tamanhoPalavra) - 1;
    unsigned long long soma = 0;

    for (std::size_t inicio = 0; inicio < quantidadeBits; inicio += static_cast<std::size_t>(tamanhoPalavra)) {
        unsigned long long palavra = 0;
        for (int j = 0; j < tamanhoPalavra; j++) {
            const std::size_t posicao = inicio + static_cast<std::size_t>(j);
            const int bit = posicao < quantidadeBits ? bits[posicao] : 0;
            palavra = (palavra << 1) | static_cast<unsigned long long>(bit);
        }
        soma += palavra;
        // "Vai um" circular: o que passa do tamanho da palavra volta para o início
        while (soma > mascara) soma = (soma & mascara) + (soma >> tamanhoPalavra);
    }
    return static_cast<unsigned long>(soma);
}

void validarTamanhoChecksum(int tamanhoBits) {
    if (tamanhoBits != 8 && tamanhoBits != 16 && tamanhoBits != 32) {
        throw std::invalid_argument("O checksum deve ter 8, 16 ou 32 bits");
    }
}

// Procura a flag 01111110 a partir da posição "inicio"; devolve npos se não achar
std::size_t encontrarFlagBits(const std::vector<int>& bits, std::size_t inicio) {
    for (std::size_t i = inicio; i + 8 <= bits.size(); i++) {
        if (std::equal(FLAG_BITS.begin(), FLAG_BITS.end(), bits.begin() + static_cast<long>(i))) return i;
    }
    return std::string::npos;
}

} // namespace

/* =========================================================================
 * ENQUADRAMENTO
 * ========================================================================= */

/*
 * Função: enquadrarContagem
 * -------------------------
 * Protocolo de Enquadramento: Contagem de Caracteres.
 * Adiciona no início do quadro um byte (8 bits) indicando o tamanho total
 * do quadro (cabeçalho + carga útil).
 */
std::vector<int> enquadrarContagem(const std::vector<int>& bits) {
    if (bits.size() % 8 != 0) {
        throw std::invalid_argument("Os dados devem conter bytes completos");
    }

    const std::size_t quantidadeBytes = bits.size() / 8;
    if (quantidadeBytes > 254) {
        throw std::invalid_argument("Quadro excede o tamanho permitido pelo byte de contagem");
    }

    std::vector<int> quadro;
    anexarValor(quadro, quantidadeBytes + 1, 8);
    quadro.insert(quadro.end(), bits.begin(), bits.end());
    return quadro;
}

/*
 * Função: desenquadrarContagem
 * ----------------------------
 * Lê o primeiro byte para descobrir o tamanho do quadro, verifica a validade
 * e extrai a carga útil.
 */
std::vector<int> desenquadrarContagem(const std::vector<int>& quadro) {
    if (quadro.size() < 8 || quadro.size() % 8 != 0) {
        throw std::invalid_argument("Quadro incompleto ou inválido");
    }

    const int tamanhoQuadro = lerByte(quadro, 0);
    if (tamanhoQuadro == 0 || static_cast<std::size_t>(tamanhoQuadro) != quadro.size() / 8) {
        throw std::invalid_argument("Tamanho do quadro incorreto");
    }

    return recorte(quadro, 8, quadro.size());
}

/*
 * Função: enquadrarInsercaoBytes
 * ------------------------------
 * Protocolo de Enquadramento: Inserção de Bytes (Byte Stuffing).
 * Delimita o quadro com a flag (0x0F). Se a flag ou o caractere de escape (0x1B)
 * aparecerem nos dados originais, insere um escape antes deles.
 */
std::vector<int> enquadrarInsercaoBytes(const std::vector<int>& bits) {
    if (bits.size() % 8 != 0) {
        throw std::invalid_argument("Os dados devem conter bytes completos");
    }

    std::vector<int> quadro;
    anexarValor(quadro, FLAG_BYTE, 8);

    for (std::size_t i = 0; i < bits.size(); i += 8) {
        const int byte = lerByte(bits, i);
        if (byte == FLAG_BYTE || byte == ESC_BYTE) anexarValor(quadro, ESC_BYTE, 8);
        anexarValor(quadro, static_cast<unsigned long>(byte), 8);
    }

    anexarValor(quadro, FLAG_BYTE, 8);
    return quadro;
}

/*
 * Função: desenquadrarInsercaoBytes
 * ---------------------------------
 * Remove as flags delimitadoras e os bytes de escape (0x1B) inseridos
 * durante a montagem do quadro para recuperar a mensagem original.
 */
std::vector<int> desenquadrarInsercaoBytes(const std::vector<int>& quadro) {
    if (quadro.size() < 16 || quadro.size() % 8 != 0) {
        throw std::invalid_argument("Quadro incompleto ou inválido");
    }

    if (lerByte(quadro, 0) != FLAG_BYTE || lerByte(quadro, quadro.size() - 8) != FLAG_BYTE) {
        throw std::invalid_argument("Flag inicial ou final ausente");
    }

    std::vector<int> dados;
    for (std::size_t i = 8; i < quadro.size() - 8; i += 8) {
        int byte = lerByte(quadro, i);

        if (byte == ESC_BYTE) {
            if (i + 8 >= quadro.size() - 8) throw std::invalid_argument("ESC sem byte seguinte");
            i += 8;
            byte = lerByte(quadro, i);
            if (byte != FLAG_BYTE && byte != ESC_BYTE) throw std::invalid_argument("Sequência de escape inválida");
        } else if (byte == FLAG_BYTE) {
            throw std::invalid_argument("FLAG inesperada dentro dos dados");
        }
        anexarValor(dados, static_cast<unsigned long>(byte), 8);
    }
    return dados;
}

/*
 * Função: enquadrarInsercaoBits
 * -----------------------------
 * Protocolo de Enquadramento: Inserção de Bits (Bit Stuffing).
 * Delimita o quadro com a flag (01111110). Se surgirem 5 bits '1' consecutivos
 * nos dados originais, insere um bit '0' logo após para não confundir com a flag.
 */
std::vector<int> enquadrarInsercaoBits(const std::vector<int>& bits) {
    std::vector<int> quadro = FLAG_BITS;
    int unsConsecutivos = 0;

    for (int bit : bits) {
        quadro.push_back(bit);
        if (bit == 1) {
            unsConsecutivos++;
            if (unsConsecutivos == 5) {
                quadro.push_back(0); // bit 0 inserido
                unsConsecutivos = 0;
            }
        } else {
            unsConsecutivos = 0;
        }
    }
    quadro.insert(quadro.end(), FLAG_BITS.begin(), FLAG_BITS.end());
    return quadro;
}

/*
 * Função: desenquadrarInsercaoBits
 * --------------------------------
 * Retira os bits 0 adicionados artificialmente após sequências de cinco bits 1
 * para restaurar a integridade original da mensagem transmitida.
 */
std::vector<int> desenquadrarInsercaoBits(const std::vector<int>& quadro) {
    if (quadro.size() < 16) throw std::invalid_argument("Quadro incompleto");

    for (int i = 0; i < 8; i++) {
        if (quadro[static_cast<std::size_t>(i)] != FLAG_BITS[static_cast<std::size_t>(i)] ||
            quadro[quadro.size() - 8 + static_cast<std::size_t>(i)] != FLAG_BITS[static_cast<std::size_t>(i)]) {
            throw std::invalid_argument("Flags inválidas");
        }
    }

    std::vector<int> dados;
    int unsConsecutivos = 0;

    for (std::size_t i = 8; i < quadro.size() - 8; i++) {
        const int bit = quadro[i];
        dados.push_back(bit);

        if (bit == 1) {
            unsConsecutivos++;
            if (unsConsecutivos == 5) {
                i++;
                if (i >= quadro.size() - 8 || quadro[i] != 0) {
                    throw std::invalid_argument("Inserção de bits inválida");
                }
                unsConsecutivos = 0;
            }
        } else {
            unsConsecutivos = 0;
        }
    }
    return dados;
}

/*
 * Função: enquadrarEntrelacamento
 * -------------------------------
 * Escreve os dados numa matriz de 8 colunas (um byte por linha) e transmite
 * lendo coluna por coluna. Assim, bits vizinhos no canal pertencem a bytes
 * diferentes, o que espalha erros em rajada. O entrelaçamento não usa
 * delimitadores: os quadros têm tamanho fixo, definido pela configuração
 * geral (ver separação dos quadros no receptor).
 */
std::vector<int> enquadrarEntrelacamento(const std::vector<int>& bits) {
    if (bits.size() % 8 != 0) throw std::invalid_argument("O entrelaçamento exige bytes completos");

    std::vector<int> quadro;
    const std::size_t quantidadeBytes = bits.size() / 8;

    for (std::size_t coluna = 0; coluna < 8; ++coluna) {
        for (std::size_t linha = 0; linha < quantidadeBytes; ++linha) {
            quadro.push_back(bits[linha * 8 + coluna]);
        }
    }
    return quadro;
}

/*
 * Função: desenquadrarEntrelacamento
 * ----------------------------------
 * Receptor: operação inversa, devolve cada bit à sua linha e coluna originais.
 */
std::vector<int> desenquadrarEntrelacamento(const std::vector<int>& quadro) {
    if (quadro.size() % 8 != 0) throw std::invalid_argument("Quadro entrelaçado incompleto");

    std::vector<int> bits(quadro.size());
    const std::size_t quantidadeBytes = quadro.size() / 8;
    std::size_t posicao = 0;

    for (std::size_t coluna = 0; coluna < 8; ++coluna) {
        for (std::size_t linha = 0; linha < quantidadeBytes; ++linha) {
            bits[linha * 8 + coluna] = quadro[posicao++];
        }
    }
    return bits;
}

/* =========================================================================
 * CONTROLE DE ERROS
 * ========================================================================= */

/*
 * Função: adicionarParidadePar
 * ----------------------------
 * Conta o número de bits '1' e adiciona um bit de paridade par no final
 * para que o número total de bits '1' seja sempre um número par.
 */
std::vector<int> adicionarParidadePar(const std::vector<int>& bits) {
    validarBits(bits);

    std::vector<int> resultado = bits;
    const long quantidadeDeUns = std::count(bits.begin(), bits.end(), 1);
    resultado.push_back(static_cast<int>(quantidadeDeUns % 2));
    return resultado;
}

/*
 * Função: verificarParidadePar
 * ----------------------------
 * Valida a integridade do quadro. Retorna true se a paridade estiver
 * correta (número total de bits 1 é par), senão false.
 */
bool verificarParidadePar(const std::vector<int>& bits) {
    if (bits.empty()) return false;

    int quantidadeDeUns = 0;
    for (int bit : bits) {
        if (bit != 0 && bit != 1) return false;
        if (bit == 1) quantidadeDeUns++;
    }
    return quantidadeDeUns % 2 == 0;
}

/*
 * Função: adicionarChecksum
 * -------------------------
 * Transmissor: divide os dados em palavras de "tamanhoBits" bits (8, 16 ou 32),
 * soma-as em complemento de um e acrescenta o complemento dessa soma.
 */
std::vector<int> adicionarChecksum(const std::vector<int>& bits, int tamanhoBits) {
    validarTamanhoChecksum(tamanhoBits);
    if (bits.size() % 8 != 0) throw std::invalid_argument("Os dados devem conter bytes completos");
    validarBits(bits);

    const unsigned long mascara = static_cast<unsigned long>((1ull << tamanhoBits) - 1);
    const unsigned long checksum = ~somaComplementoUm(bits, bits.size(), tamanhoBits) & mascara;

    std::vector<int> resultado = bits;
    anexarValor(resultado, checksum, tamanhoBits);
    return resultado;
}

/*
 * Função: verificarChecksum
 * -------------------------
 * Receptor: recalcula o checksum dos dados e compara com o recebido
 * (os últimos "tamanhoBits" bits do quadro).
 */
bool verificarChecksum(const std::vector<int>& quadro, int tamanhoBits) {
    validarTamanhoChecksum(tamanhoBits);
    if (quadro.size() < static_cast<std::size_t>(tamanhoBits) || quadro.size() % 8 != 0) return false;
    for (int bit : quadro) {
        if (bit != 0 && bit != 1) return false;
    }

    const std::size_t bitsDados = quadro.size() - static_cast<std::size_t>(tamanhoBits);
    const unsigned long mascara = static_cast<unsigned long>((1ull << tamanhoBits) - 1);
    const unsigned long esperado = ~somaComplementoUm(quadro, bitsDados, tamanhoBits) & mascara;

    unsigned long recebido = 0;
    for (std::size_t i = bitsDados; i < quadro.size(); i++) {
        recebido = (recebido << 1) | static_cast<unsigned long>(quadro[i]);
    }
    return esperado == recebido;
}

/*
 * Função: calcularCRC32IEEE
 * -------------------------
 * Implementa a divisão polinomial do gerador CRC-32 (IEEE 802).
 * Usa a forma refletida do polinômio 0x04C11DB7 (0xEDB88320), com valor
 * inicial e XOR final 0xFFFFFFFF. CRC-32("123456789") = 0xCBF43926.
 */
static unsigned int calcularCRC32IEEE(const std::vector<int>& bits) {
    if (bits.size() % 8 != 0) throw std::invalid_argument("CRC-32 IEEE exige bytes completos");
    validarBits(bits);

    unsigned int crc = 0xFFFFFFFFu;
    for (std::size_t i = 0; i < bits.size(); i += 8) {
        crc ^= static_cast<unsigned int>(lerByte(bits, i));
        for (int j = 0; j < 8; j++) {
            if (crc & 1u) crc = (crc >> 1) ^ 0xEDB88320u;
            else crc >>= 1;
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

/*
 * Função: adicionarCRC32
 * ----------------------
 * Transmissor: anexa os 32 bits do CRC (do mais para o menos significativo).
 */
std::vector<int> adicionarCRC32(const std::vector<int>& bits) {
    std::vector<int> mensagem = bits;
    anexarValor(mensagem, calcularCRC32IEEE(bits), 32);
    return mensagem;
}

/*
 * Função: verificarCRC32
 * ----------------------
 * Receptor: recalcula o CRC dos dados e compara com os 32 bits recebidos.
 */
bool verificarCRC32(const std::vector<int>& quadro) {
    if (quadro.size() < 32 || quadro.size() % 8 != 0) return false;
    for (int bit : quadro) {
        if (bit != 0 && bit != 1) return false;
    }

    const unsigned int crcCalculado = calcularCRC32IEEE(recorte(quadro, 0, quadro.size() - 32));
    unsigned int crcRecebido = 0;
    for (std::size_t i = quadro.size() - 32; i < quadro.size(); i++) {
        crcRecebido = (crcRecebido << 1) | static_cast<unsigned int>(quadro[i]);
    }
    return crcCalculado == crcRecebido;
}

/*
 * Função: codificarHamming
 * ------------------------
 * Correção de Erros (FEC): Algoritmo de Hamming.
 * Adiciona bits redundantes de paridade em posições que são potências de 2
 * (ex: posição 1, 2, 4, 8) para permitir a detecção e correção de até 1 bit corrompido.
 */
std::vector<int> codificarHamming(const std::vector<int>& bits) {
    if (bits.empty()) return {};
    validarBits(bits);

    const std::size_t m = bits.size();
    const std::size_t n = m + bitsParidadeHamming(m);
    std::vector<int> codigo(n, 0);
    std::size_t indiceDados = 0;

    // Dados nas posições que não são potência de 2
    for (std::size_t posicao = 1; posicao <= n; ++posicao) {
        const bool ehParidade = (posicao & (posicao - 1)) == 0;
        if (!ehParidade) codigo[posicao - 1] = bits[indiceDados++];
    }

    // Cada paridade p cobre as posições que têm o bit p ligado
    for (std::size_t p = 1; p <= n; p <<= 1) {
        int paridade = 0;
        for (std::size_t posicao = 1; posicao <= n; ++posicao) {
            if ((posicao & p) != 0) paridade ^= codigo[posicao - 1];
        }
        codigo[p - 1] = paridade;
    }
    return codigo;
}

/*
 * Função: decodificarHamming
 * --------------------------
 * Calcula a síndrome da mensagem recebida para localizar o bit em erro.
 * Se encontrar uma falha, corrige o bit corrompido invertendo-o e extrai a carga original.
 * Em posicaoCorrigida devolve a posição corrigida (1 a n) ou 0 se não havia erro.
 */
std::vector<int> decodificarHamming(const std::vector<int>& codigo, std::size_t& posicaoCorrigida) {
    posicaoCorrigida = 0;
    if (codigo.empty()) return {};
    validarBits(codigo);

    std::vector<int> corrigido = codigo;
    const std::size_t n = corrigido.size();
    std::size_t sindrome = 0;

    for (std::size_t p = 1; p <= n; p <<= 1) {
        int paridade = 0;
        for (std::size_t posicao = 1; posicao <= n; ++posicao) {
            if ((posicao & p) != 0) paridade ^= corrigido[posicao - 1];
        }
        if (paridade != 0) sindrome += p;
    }

    if (sindrome != 0) {
        if (sindrome > n) throw std::runtime_error("síndrome aponta posição inexistente; erro não corrigível");
        corrigido[sindrome - 1] ^= 1; // corrige o bit invertido
        posicaoCorrigida = sindrome;
    }

    std::vector<int> dados;
    for (std::size_t posicao = 1; posicao <= n; ++posicao) {
        const bool ehParidade = (posicao & (posicao - 1)) == 0;
        if (!ehParidade) dados.push_back(corrigido[posicao - 1]);
    }
    return dados;
}

/*
 * Função: adicionarParidadeColunas
 * --------------------------------
 * Organiza os dados em linhas de 8 bits (um byte por linha) e calcula, por XOR,
 * um bit de paridade par para cada uma das 8 colunas. Os 8 bits de paridade
 * são anexados ao final dos dados.
 */
std::vector<int> adicionarParidadeColunas(const std::vector<int>& bits) {
    if (bits.size() % 8 != 0) throw std::invalid_argument("A mensagem deve conter bytes completos");
    validarBits(bits);

    std::vector<int> resultado = bits;
    std::vector<int> paridade(8, 0);
    for (std::size_t i = 0; i < bits.size(); i++) paridade[i % 8] ^= bits[i];

    resultado.insert(resultado.end(), paridade.begin(), paridade.end());
    return resultado;
}

/*
 * Função: verificarParidadeColunas
 * --------------------------------
 * Receptor: o XOR de cada coluna, incluindo a linha de paridade, deve ser zero.
 */
bool verificarParidadeColunas(const std::vector<int>& quadro) {
    if (quadro.size() < 8 || quadro.size() % 8 != 0) return false;
    std::vector<int> paridade(8, 0);

    for (std::size_t i = 0; i < quadro.size(); i++) {
        if (quadro[i] != 0 && quadro[i] != 1) return false;
        paridade[i % 8] ^= quadro[i];
    }

    for (int bit : paridade) if (bit != 0) return false;
    return true;
}

/* =========================================================================
 * CAMADA DE ENLACE TRANSMISSORA E RECEPTORA
 * ========================================================================= */

/*
 * Função: bytesComControle
 * ------------------------
 * Tamanho, em bytes, do conteúdo de um quadro (dados + EDC). O conteúdo é
 * sempre completado até um número inteiro de bytes, exigido pela contagem
 * de caracteres, pela inserção de bytes e pelo entrelaçamento.
 */
std::size_t bytesComControle(std::size_t bytesDados, const Configuracao& configuracao) {
    switch (configuracao.controleErros) {
        case TipoControleErros::NENHUM: return bytesDados;
        case TipoControleErros::PARIDADE: return bytesDados + 1;          // 1 bit + 7 de preenchimento
        case TipoControleErros::CHECKSUM: return bytesDados + static_cast<std::size_t>(configuracao.tamanhoEDC / 8);
        case TipoControleErros::CRC32: return bytesDados + 4;
        case TipoControleErros::PARIDADE_COLUNAS: return bytesDados + 1;
        case TipoControleErros::HAMMING: {
            if (bytesDados == 0) return 0;
            const std::size_t m = 8 * bytesDados;
            return (m + bitsParidadeHamming(m) + 7) / 8;
        }
    }
    return bytesDados;
}

/*
 * Função: descricaoEDC
 * --------------------
 * Texto curto que a interface mostra junto da saída da detecção/correção.
 */
std::string descricaoEDC(const Configuracao& configuracao) {
    switch (configuracao.controleErros) {
        case TipoControleErros::NENHUM:
            return "Sem controle de erros";
        case TipoControleErros::PARIDADE:
            return "Bit de paridade par: 1 bit por quadro (mais 7 zeros para fechar o byte)";
        case TipoControleErros::CHECKSUM:
            return "Checksum: " + std::to_string(configuracao.tamanhoEDC) + " bits por quadro";
        case TipoControleErros::CRC32:
            return "CRC-32 (IEEE 802): 32 bits por quadro";
        case TipoControleErros::PARIDADE_COLUNAS:
            return "Paridade por colunas: 8 bits por quadro";
        case TipoControleErros::HAMMING: {
            const std::size_t m = 8 * static_cast<std::size_t>(configuracao.tamanhoMaximoQuadro);
            return "Hamming: " + std::to_string(bitsParidadeHamming(m)) +
                   " bits de paridade num quadro cheio (posições 1, 2, 4, 8...)";
        }
    }
    return "";
}

/*
 * Função: adicionarControleErros
 * ------------------------------
 * Aplica o método de detecção/correção escolhido aos dados de um quadro.
 */
static std::vector<int> adicionarControleErros(const std::vector<int>& dados, const Configuracao& configuracao) {
    switch (configuracao.controleErros) {
        case TipoControleErros::NENHUM: return dados;
        case TipoControleErros::PARIDADE: return completarByte(adicionarParidadePar(dados));
        case TipoControleErros::CHECKSUM: return adicionarChecksum(dados, configuracao.tamanhoEDC);
        case TipoControleErros::CRC32: return adicionarCRC32(dados);
        case TipoControleErros::HAMMING: return completarByte(codificarHamming(dados));
        case TipoControleErros::PARIDADE_COLUNAS: return adicionarParidadeColunas(dados);
    }
    return dados;
}

// Resultado da verificação do EDC de um quadro no receptor
struct VerificacaoEDC {
    bool valido = false;
    bool corrigido = false;
    std::vector<int> dados;
    std::string detalhe;
};

/*
 * Função: verificarControleErros
 * ------------------------------
 * Receptor: confere (ou corrige, no Hamming) o conteúdo de um quadro e
 * separa os dados do EDC.
 */
static VerificacaoEDC verificarControleErros(const std::vector<int>& conteudo, const Configuracao& configuracao) {
    VerificacaoEDC v;

    switch (configuracao.controleErros) {
        case TipoControleErros::NENHUM:
            v.valido = true;
            v.dados = conteudo;
            v.detalhe = "aceito sem verificação (sem controle de erros)";
            break;

        case TipoControleErros::PARIDADE:
            v.valido = conteudo.size() >= 8 && verificarParidadePar(conteudo);
            v.detalhe = v.valido ? "paridade par conferida" : "paridade par detectou erro";
            if (v.valido) v.dados = recorte(conteudo, 0, conteudo.size() - 8);
            break;

        case TipoControleErros::CHECKSUM: {
            const int tamanho = configuracao.tamanhoEDC;
            v.valido = verificarChecksum(conteudo, tamanho);
            v.detalhe = "checksum de " + std::to_string(tamanho) + (v.valido ? " bits conferido" : " bits detectou erro");
            if (v.valido) v.dados = recorte(conteudo, 0, conteudo.size() - static_cast<std::size_t>(tamanho));
            break;
        }

        case TipoControleErros::CRC32:
            v.valido = verificarCRC32(conteudo);
            v.detalhe = v.valido ? "CRC-32 conferido" : "CRC-32 detectou erro";
            if (v.valido) v.dados = recorte(conteudo, 0, conteudo.size() - 32);
            break;

        case TipoControleErros::PARIDADE_COLUNAS:
            v.valido = verificarParidadeColunas(conteudo);
            v.detalhe = v.valido ? "paridade por colunas conferida" : "paridade por colunas detectou erro";
            if (v.valido) v.dados = recorte(conteudo, 0, conteudo.size() - 8);
            break;

        case TipoControleErros::HAMMING: {
            // Descobre quantos bytes de dados geram um conteúdo desse tamanho.
            // A relação é crescente, então existe no máximo uma resposta.
            const std::size_t bytesRecebidos = conteudo.size() / 8;
            std::size_t bytesDados = 1;
            while (bytesComControle(bytesDados, configuracao) < bytesRecebidos) bytesDados++;

            if (conteudo.size() % 8 != 0 || bytesComControle(bytesDados, configuracao) != bytesRecebidos) {
                v.detalhe = "tamanho incompatível com o código de Hamming";
                break;
            }

            const std::size_t m = 8 * bytesDados;
            const std::size_t n = m + bitsParidadeHamming(m);
            try {
                std::size_t posicao = 0;
                v.dados = decodificarHamming(recorte(conteudo, 0, n), posicao);
                v.valido = true;
                v.corrigido = posicao != 0;
                v.detalhe = v.corrigido ? "Hamming corrigiu o bit " + std::to_string(posicao) +
                                              " (de " + std::to_string(n) + ")"
                                        : "Hamming: nenhum erro encontrado";
            } catch (const std::exception& erro) {
                v.detalhe = std::string("Hamming: ") + erro.what();
            }
            break;
        }
    }

    if (v.valido && v.dados.size() % 8 != 0) {
        v.valido = false;
        v.detalhe = "dados não formam bytes completos";
    }
    if (!v.valido) v.dados.clear();
    return v;
}

/*
 * Função: enquadrar / desenquadrar
 * --------------------------------
 * Chamam o protocolo de enquadramento escolhido para um único quadro.
 */
static std::vector<int> enquadrar(const std::vector<int>& conteudo, TipoEnquadramento tipo) {
    switch (tipo) {
        case TipoEnquadramento::CONTAGEM: return enquadrarContagem(conteudo);
        case TipoEnquadramento::INSERCAO_BYTES: return enquadrarInsercaoBytes(conteudo);
        case TipoEnquadramento::INSERCAO_BITS: return enquadrarInsercaoBits(conteudo);
        case TipoEnquadramento::ENTRELACAMENTO: return enquadrarEntrelacamento(conteudo);
    }
    return conteudo;
}

static std::vector<int> desenquadrar(const std::vector<int>& quadro, TipoEnquadramento tipo) {
    switch (tipo) {
        case TipoEnquadramento::CONTAGEM: return desenquadrarContagem(quadro);
        case TipoEnquadramento::INSERCAO_BYTES: return desenquadrarInsercaoBytes(quadro);
        case TipoEnquadramento::INSERCAO_BITS: return desenquadrarInsercaoBits(quadro);
        case TipoEnquadramento::ENTRELACAMENTO: return desenquadrarEntrelacamento(quadro);
    }
    return quadro;
}

/*
 * Funções: separarPor...
 * ----------------------
 * Receptor: encontram onde começa e termina cada quadro dentro do fluxo de
 * bits que veio da camada física. Bits soltos no final (menos de 1 byte)
 * são o preenchimento que a camada física usa para fechar o último símbolo
 * do 8PSK e do 32-QAM, e são ignorados.
 */

// Contagem de caracteres: o primeiro byte de cada quadro diz onde começa o próximo
static std::vector<std::vector<int>> separarPorContagem(const std::vector<int>& fluxo, std::string& aviso) {
    std::vector<std::vector<int>> quadros;
    std::size_t posicao = 0;

    while (fluxo.size() - posicao >= 8) {
        const int contagem = lerByte(fluxo, posicao);
        const std::size_t tamanhoBits = 8 * static_cast<std::size_t>(contagem);

        // Um quadro tem pelo menos o byte de contagem e 1 byte de conteúdo
        if (contagem < 2 || posicao + tamanhoBits > fluxo.size()) {
            aviso = "Contagem inválida (" + std::to_string(contagem) + ") no byte " +
                    std::to_string(posicao / 8 + 1) + " do fluxo: o receptor perdeu o sincronismo e "
                    "descartou os " + std::to_string(fluxo.size() - posicao) + " bits restantes.";
            break;
        }
        quadros.push_back(recorte(fluxo, posicao, posicao + tamanhoBits));
        posicao += tamanhoBits;
    }
    return quadros;
}

// Inserção de bytes: cada quadro vai de uma FLAG até a próxima FLAG sem escape
static std::vector<std::vector<int>> separarPorInsercaoBytes(const std::vector<int>& fluxo, std::string& aviso) {
    std::vector<std::vector<int>> quadros;
    const std::size_t totalBytes = fluxo.size() / 8;
    bool dentroQuadro = false;
    bool escapePendente = false;
    std::size_t inicio = 0;
    std::size_t bytesConteudo = 0;
    std::size_t bytesIgnorados = 0;

    for (std::size_t b = 0; b < totalBytes; b++) {
        const int byte = lerByte(fluxo, 8 * b);

        if (!dentroQuadro) {
            if (byte == FLAG_BYTE) {
                dentroQuadro = true;
                inicio = b;
                bytesConteudo = 0;
                escapePendente = false;
            } else {
                bytesIgnorados++;
            }
        } else if (escapePendente) {
            escapePendente = false;
            bytesConteudo++;
        } else if (byte == ESC_BYTE) {
            escapePendente = true;
        } else if (byte == FLAG_BYTE) {
            if (bytesConteudo == 0) {
                inicio = b; // duas FLAGs seguidas: esta é a FLAG inicial do próximo quadro
            } else {
                quadros.push_back(recorte(fluxo, 8 * inicio, 8 * (b + 1)));
                dentroQuadro = false;
            }
        } else {
            bytesConteudo++;
        }
    }

    if (dentroQuadro && bytesConteudo > 0) {
        quadros.push_back(recorte(fluxo, 8 * inicio, 8 * totalBytes)); // sem FLAG final
    }
    if (bytesIgnorados > 0) {
        aviso = std::to_string(bytesIgnorados) + " byte(s) fora de quadros foram ignorados.";
    }
    return quadros;
}

// Inserção de bits: cada quadro vai de uma flag 01111110 até a próxima
static std::vector<std::vector<int>> separarPorInsercaoBits(const std::vector<int>& fluxo, std::string& aviso) {
    std::vector<std::vector<int>> quadros;
    std::size_t bitsIgnorados = 0;
    std::size_t inicio = encontrarFlagBits(fluxo, 0);
    if (inicio != std::string::npos) bitsIgnorados += inicio;

    while (inicio != std::string::npos) {
        const std::size_t fim = encontrarFlagBits(fluxo, inicio + 8);

        if (fim == std::string::npos) {
            quadros.push_back(recorte(fluxo, inicio, fluxo.size())); // sem flag final
            break;
        }
        if (fim == inicio + 8) {
            inicio = fim; // duas flags seguidas: esta é a flag inicial do próximo quadro
            continue;
        }

        quadros.push_back(recorte(fluxo, inicio, fim + 8));
        inicio = encontrarFlagBits(fluxo, fim + 8);
        if (inicio != std::string::npos) bitsIgnorados += inicio - (fim + 8);
    }

    if (bitsIgnorados > 0) {
        aviso = std::to_string(bitsIgnorados) + " bit(s) fora de quadros foram ignorados.";
    }
    return quadros;
}

// Entrelaçamento: sem delimitadores, todos os quadros têm o tamanho de um quadro
// cheio (configuração geral), exceto o último, que vai até o fim do fluxo
static std::vector<std::vector<int>> separarPorEntrelacamento(const std::vector<int>& fluxo,
                                                              const Configuracao& configuracao) {
    std::vector<std::vector<int>> quadros;
    const std::size_t bytesPorQuadro =
        bytesComControle(static_cast<std::size_t>(std::max(configuracao.tamanhoMaximoQuadro, 1)), configuracao);
    const std::size_t totalBytes = fluxo.size() / 8;

    for (std::size_t b = 0; b < totalBytes; b += bytesPorQuadro) {
        quadros.push_back(recorte(fluxo, 8 * b, 8 * std::min(b + bytesPorQuadro, totalBytes)));
    }
    return quadros;
}

/*
 * Função: camadaEnlaceTransmissora
 * --------------------------------
 * [Transmissor] Divide a sequência de bits da aplicação em quadros de até
 * "tamanhoMaximoQuadro" bytes. Para cada quadro: adiciona o EDC e aplica o
 * enquadramento. Os quadros são concatenados num fluxo para a camada física.
 */
ResultadoEnlaceTransmissor camadaEnlaceTransmissora(const std::vector<int>& bits,
                                                    const Configuracao& configuracao) {
    if (bits.size() % 8 != 0) {
        throw std::invalid_argument("A aplicação deve entregar bytes completos");
    }
    if (configuracao.tamanhoMaximoQuadro < 1 || configuracao.tamanhoMaximoQuadro > LIMITE_TAMANHO_QUADRO) {
        throw std::invalid_argument("O tamanho máximo de quadro deve estar entre 1 e " +
                                    std::to_string(LIMITE_TAMANHO_QUADRO) + " bytes");
    }
    if (configuracao.controleErros == TipoControleErros::CHECKSUM) {
        validarTamanhoChecksum(configuracao.tamanhoEDC);
    }

    ResultadoEnlaceTransmissor resultado;
    const std::size_t bitsPorQuadro = 8 * static_cast<std::size_t>(configuracao.tamanhoMaximoQuadro);

    for (std::size_t inicio = 0; inicio < bits.size(); inicio += bitsPorQuadro) {
        QuadroTransmitido quadro;
        quadro.dados = recorte(bits, inicio, std::min(inicio + bitsPorQuadro, bits.size()));
        quadro.comControle = adicionarControleErros(quadro.dados, configuracao);
        quadro.enquadrado = enquadrar(quadro.comControle, configuracao.enquadramento);

        resultado.fluxo.insert(resultado.fluxo.end(), quadro.enquadrado.begin(), quadro.enquadrado.end());
        resultado.quadros.push_back(quadro);
    }
    return resultado;
}

/*
 * Função: camadaEnlaceReceptora
 * -----------------------------
 * [Receptor] Separa os quadros do fluxo recebido, retira o enquadramento,
 * verifica (ou corrige) o EDC e descarta os quadros com erro detectado.
 * Os dados dos quadros aceitos são entregues à aplicação, na ordem.
 */
ResultadoEnlaceReceptor camadaEnlaceReceptora(const std::vector<int>& fluxo,
                                              const Configuracao& configuracao) {
    ResultadoEnlaceReceptor resultado;
    std::vector<std::vector<int>> quadros;

    switch (configuracao.enquadramento) {
        case TipoEnquadramento::CONTAGEM: quadros = separarPorContagem(fluxo, resultado.aviso); break;
        case TipoEnquadramento::INSERCAO_BYTES: quadros = separarPorInsercaoBytes(fluxo, resultado.aviso); break;
        case TipoEnquadramento::INSERCAO_BITS: quadros = separarPorInsercaoBits(fluxo, resultado.aviso); break;
        case TipoEnquadramento::ENTRELACAMENTO: quadros = separarPorEntrelacamento(fluxo, configuracao); break;
    }

    for (const std::vector<int>& bitsQuadro : quadros) {
        QuadroRecebido quadro;
        quadro.enquadrado = bitsQuadro;

        try {
            quadro.comControle = desenquadrar(bitsQuadro, configuracao.enquadramento);
        } catch (const std::exception& erro) {
            quadro.situacao = SituacaoQuadro::DESCARTADO;
            quadro.detalhe = std::string("quadro malformado: ") + erro.what();
            resultado.quadros.push_back(quadro);
            continue;
        }

        const VerificacaoEDC verificacao = verificarControleErros(quadro.comControle, configuracao);
        quadro.detalhe = verificacao.detalhe;

        if (!verificacao.valido) {
            quadro.situacao = SituacaoQuadro::DESCARTADO;
        } else {
            quadro.situacao = verificacao.corrigido ? SituacaoQuadro::CORRIGIDO : SituacaoQuadro::ACEITO;
            quadro.dados = verificacao.dados;
            resultado.dados.insert(resultado.dados.end(), quadro.dados.begin(), quadro.dados.end());
        }
        resultado.quadros.push_back(quadro);
    }
    return resultado;
}
