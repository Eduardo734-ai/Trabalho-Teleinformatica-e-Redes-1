/* =========================================================================
 * Ficheiro: CamadaEnlace.cpp
 * Descrição: Implementação das funções de enquadramento (formatação dos dados
 *            em quadros) e do controlo de erros (deteção e correção) para a
 *            camada de enlace.
 * ========================================================================= */

#include "CamadaEnlace.hpp"
#include <stdexcept>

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

    size_t quantidadeBytes = bits.size() / 8;

    if (quantidadeBytes > 254) {
        throw std::invalid_argument("Quadro excede o tamanho permitido");
    }

    int tamanhoQuadro = static_cast<int>(quantidadeBytes) + 1;
    std::vector<int> quadro;

    for (int i = 7; i >= 0; i--) {
        quadro.push_back((tamanhoQuadro >> i) & 1);
    }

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
        throw std::invalid_argument("Quadro incompleto ou invalido");
    }

    int tamanhoQuadro = 0;
    for (int i = 0; i < 8; i++) {
        tamanhoQuadro = (tamanhoQuadro << 1) | quadro[i];
    }

    if (tamanhoQuadro == 0 || static_cast<size_t>(tamanhoQuadro) != quadro.size() / 8) {
        throw std::invalid_argument("Tamanho do quadro incorreto");
    }

    return std::vector<int>(quadro.begin() + 8, quadro.end());
}

/* 
 * Função: enquadrarInsercaoBytes
 * ------------------------------
 * Protocolo de Enquadramento: Inserção de Bytes (Byte Stuffing).
 * Delimita o quadro com a flag (0x0F). Se a flag ou o caractere de escape (0x1B) 
 * aparecerem nos dados originais, insere um escape antes deles.
 */
std::vector<int> enquadrarInsercaoBytes(const std::vector<int>& bits) {
    const int FLAG = 0x0F;
    const int ESC = 0x1B;

    if (bits.size() % 8 != 0) {
        throw std::invalid_argument("Os dados devem conter bytes completos");
    }

    std::vector<int> quadro;
    auto adicionarByte = [&quadro](int byte) {
        for (int i = 7; i >= 0; i--) quadro.push_back((byte >> i) & 1);
    };

    adicionarByte(FLAG);

    for (size_t i = 0; i < bits.size(); i += 8) {
        int byte = 0;
        for (int j = 0; j < 8; j++) byte = (byte << 1) | bits[i + j];
        
        if (byte == FLAG || byte == ESC) adicionarByte(ESC);
        adicionarByte(byte);
    }
    adicionarByte(FLAG);
    return quadro;
}

/* 
 * Função: desenquadrarInsercaoBytes
 * ---------------------------------
 * Remove as flags delimitadoras e os bytes de escape (0x1B) inseridos
 * durante a montagem do quadro para recuperar a mensagem original.
 */
std::vector<int> desenquadrarInsercaoBytes(const std::vector<int>& quadro) {
    const int FLAG = 0x0F;
    const int ESC = 0x1B;

    if (quadro.size() < 16 || quadro.size() % 8 != 0) {
        throw std::invalid_argument("Quadro incompleto ou invalido");
    }

    auto lerByte = [&quadro](size_t posicao) {
        int byte = 0;
        for (int j = 0; j < 8; j++) byte = (byte << 1) | quadro[posicao + j];
        return byte;
    };

    if (lerByte(0) != FLAG || lerByte(quadro.size() - 8) != FLAG) {
        throw std::invalid_argument("Flags inicial ou final ausentes");
    }

    std::vector<int> dados;
    for (size_t i = 8; i < quadro.size() - 8; i += 8) {
        int byte = lerByte(i);

        if (byte == ESC) {
            if (i + 8 >= quadro.size() - 8) throw std::invalid_argument("ESC sem byte seguinte");
            i += 8;
            byte = lerByte(i);
            if (byte != FLAG && byte != ESC) throw std::invalid_argument("Sequencia de escape invalida");
        } else if (byte == FLAG) {
            throw std::invalid_argument("FLAG inesperada dentro dos dados");
        }
        for (int j = 7; j >= 0; j--) dados.push_back((byte >> j) & 1);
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
    const std::vector<int> FLAG = {0, 1, 1, 1, 1, 1, 1, 0};
    std::vector<int> quadro = FLAG;
    int unsConsecutivos = 0;

    for (int bit : bits) {
        quadro.push_back(bit);
        if (bit == 1) {
            unsConsecutivos++;
            if (unsConsecutivos == 5) {
                quadro.push_back(0); // Stuffing do bit 0
                unsConsecutivos = 0;
            }
        } else {
            unsConsecutivos = 0;
        }
    }
    quadro.insert(quadro.end(), FLAG.begin(), FLAG.end());
    return quadro;
}

/* 
 * Função: desenquadrarInsercaoBits
 * --------------------------------
 * Retira os bits 0 adicionados artificialmente após sequências de cinco bits 1 
 * para restaurar a integridade original da mensagem transmitida.
 */
std::vector<int> desenquadrarInsercaoBits(const std::vector<int>& quadro) {
    const std::vector<int> FLAG = {0, 1, 1, 1, 1, 1, 1, 0};

    if (quadro.size() < 16) throw std::invalid_argument("Quadro incompleto");

    for (int i = 0; i < 8; i++) {
        if (quadro[i] != FLAG[i] || quadro[quadro.size() - 8 + i] != FLAG[i]) {
            throw std::invalid_argument("Flags invalidas");
        }
    }
    
    std::vector<int> dados;
    int unsConsecutivos = 0;

    for (size_t i = 8; i < quadro.size() - 8; i++) {
        int bit = quadro[i];
        dados.push_back(bit);

        if (bit == 1) {
            unsConsecutivos++;
            if (unsConsecutivos == 5) {
                i++;
                if (i >= quadro.size() - 8 || quadro[i] != 0) {
                    throw std::invalid_argument("Insercao de bits invalida");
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
 * Função: adicionarParidadePar
 * ----------------------------
 * Controlo de Erro: Bit de Paridade.
 * Conta o número de bits '1' e adiciona um bit de paridade par no final
 * para que o número total de bits '1' seja sempre um número par.
 */
std::vector<int> adicionarParidadePar(const std::vector<int>& bits) {
    std::vector<int> resultado = bits;
    int quantidadeDeUns = 0;

    for (int bit : bits) {
        if (bit != 0 && bit != 1) throw std::invalid_argument("Os dados devem conter apenas bits 0 ou 1");
        if (bit == 1) quantidadeDeUns++;
    }

    resultado.push_back(quantidadeDeUns % 2);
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
 * Função: calcularSomaChecksum
 * ----------------------------
 * Controlo de Erro: Algoritmo base para Checksum.
 * Soma todos os bytes agrupando-os de 8 em 8 bits e garantindo o tratamento de "vai um".
 */
static int calcularSomaChecksum(const std::vector<int>& bits) {
    int soma = 0;

    for (size_t i = 0; i < bits.size(); i += 8) {
        int byte = 0;
        for (int j = 0; j < 8; j++) {
            int bit = bits[i + j];
            if (bit != 0 && bit != 1) throw std::invalid_argument("Os dados devem conter apenas bits 0 ou 1");
            byte = (byte << 1) | bit;
        }
        soma += byte;
        while (soma > 255) soma = (soma & 255) + (soma >> 8);
    }
    return soma;
}

/*
 * Função: adicionarChecksum
 * -------------------------
 * Transmissor: calcula a soma em complemento de um dos bytes e acrescenta
 * o complemento dessa soma (8 bits) ao final dos dados.
 */
std::vector<int> adicionarChecksum(const std::vector<int>& bits) {
    if (bits.size() % 8 != 0) throw std::invalid_argument("Os dados devem conter bytes completos");

    int soma = calcularSomaChecksum(bits);
    int checksum = (~soma) & 255;
    std::vector<int> resultado = bits;

    for (int i = 7; i >= 0; i--) resultado.push_back((checksum >> i) & 1);
    return resultado;
}

/*
 * Função: verificarChecksum
 * -------------------------
 * Receptor: soma todos os bytes, incluindo o checksum recebido. Se não houve
 * erro, a soma em complemento de um resulta em 11111111 (complemento = 0).
 */
bool verificarChecksum(const std::vector<int>& bits) {
    if (bits.size() < 8 || bits.size() % 8 != 0) return false;
    try {
        int soma = calcularSomaChecksum(bits);
        return ((~soma) & 255) == 0;
    } catch (const std::invalid_argument&) {
        return false;
    }
}

/*
 * Função: calcularCRC32IEEE
 * -------------------------
 * Controlo de Erro: CRC-32.
 * Implementa a lógica polinomial do gerador CRC-32 (IEEE 802).
 * Usa a forma refletida do polinômio 0x04C11DB7 (0xEDB88320), com valor
 * inicial e XOR final 0xFFFFFFFF. CRC-32("123456789") = 0xCBF43926.
 */
static unsigned int calcularCRC32IEEE(const std::vector<int>& bits) {
    if (bits.size() % 8 != 0) throw std::invalid_argument("CRC-32 IEEE exige bytes completos");
    
    unsigned int crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < bits.size(); i += 8) {
        unsigned int byte = 0;
        for (int j = 0; j < 8; j++) {
            if (bits[i + j] != 0 && bits[i + j] != 1) throw std::invalid_argument("Bit invalido");
            byte = (byte << 1) | static_cast<unsigned int>(bits[i + j]);
        }
        crc ^= byte;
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
    unsigned int crc = calcularCRC32IEEE(bits);
    std::vector<int> mensagem = bits;

    for (int i = 31; i >= 0; i--) mensagem.push_back((crc >> i) & 1u);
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

    std::vector<int> dados(quadro.begin(), quadro.end() - 32);
    unsigned int crcCalculado = calcularCRC32IEEE(dados);
    unsigned int crcRecebido = 0;

    for (size_t i = quadro.size() - 32; i < quadro.size(); i++) {
        crcRecebido = (crcRecebido << 1) | static_cast<unsigned int>(quadro[i]);
    }
    return crcCalculado == crcRecebido;
}

/* 
 * Função: codificarHamming
 * ------------------------
 * Correção de Erros (FEC): Algoritmo de Hamming.
 * Adiciona bits redundantes de paridade em posições que são potências de 2
 * (ex: posição 1, 2, 4, 8) para permitir a deteção e correção de até 1 bit corrompido.
 */
std::vector<int> codificarHamming(const std::vector<int>& bits) {
    if (bits.empty()) return {};
    for (int bit : bits) {
        if (bit != 0 && bit != 1) throw std::invalid_argument("Os dados devem conter apenas 0 ou 1");
    }

    const std::size_t m = bits.size();
    std::size_t r = 0;
    while ((static_cast<std::size_t>(1) << r) < (m + r + 1)) ++r;

    const std::size_t n = m + r;
    std::vector<int> codigo(n, 0);
    std::size_t indiceDados = 0;

    for (std::size_t posicao = 1; posicao <= n; ++posicao) {
        bool ehParidade = (posicao & (posicao - 1)) == 0;
        if (!ehParidade) codigo[posicao - 1] = bits[indiceDados++];
    }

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
 * Calcula o síndrome da mensagem recebida para localizar o bit em erro. 
 * Se encontrar uma falha, corrige o bit corrompido invertendo-o e extrai a carga original.
 */
std::vector<int> decodificarHamming(const std::vector<int>& codigo) {
    if (codigo.empty()) return {};
    std::vector<int> corrigido = codigo;

    for (int bit : corrigido) {
        if (bit != 0 && bit != 1) throw std::invalid_argument("Codigo contem bits invalidos");
    }

    const std::size_t n = corrigido.size();
    std::size_t posicaoErro = 0;

    for (std::size_t p = 1; p <= n; p <<= 1) {
        int paridade = 0;
        for (std::size_t posicao = 1; posicao <= n; ++posicao) {
            if ((posicao & p) != 0) paridade ^= corrigido[posicao - 1];
        }
        if (paridade != 0) posicaoErro += p;
    }

    if (posicaoErro != 0) {
        if (posicaoErro > n) throw std::runtime_error("Erro Hamming nao pode ser corrigido");
        corrigido[posicaoErro - 1] ^= 1; // Corrige o bit invertido
    }

    std::vector<int> dados;
    for (std::size_t posicao = 1; posicao <= n; ++posicao) {
        bool ehParidade = (posicao & (posicao - 1)) == 0;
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

    std::vector<int> resultado = bits;
    std::vector<int> paridade(8, 0);

    for (size_t i = 0; i < bits.size(); i++) {
        if (bits[i] != 0 && bits[i] != 1) throw std::invalid_argument("Bit invalido");
        paridade[i % 8] ^= bits[i]; 
    }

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

    for (size_t i = 0; i < quadro.size(); i++) {
        if (quadro[i] != 0 && quadro[i] != 1) return false;
        paridade[i % 8] ^= quadro[i];
    }
    
    for (int bit : paridade) if (bit != 0) return false;
    return true;
}

/*
 * Função: enquadrarEntrelacamento
 * -------------------------------
 * Escreve os dados numa matriz de 8 colunas (um byte por linha) e transmite
 * lendo coluna por coluna. Assim, bits vizinhos no canal pertencem a bytes
 * diferentes, o que espalha erros em rajada.
 */
std::vector<int> enquadrarEntrelacamento(const std::vector<int>& bits) {
    if (bits.size() % 8 != 0) throw std::invalid_argument("O entrelacamento exige bytes completos");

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
    if (quadro.size() % 8 != 0) throw std::invalid_argument("Quadro entrelacado incompleto");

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