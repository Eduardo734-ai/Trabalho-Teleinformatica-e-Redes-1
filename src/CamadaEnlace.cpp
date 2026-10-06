#include "CamadaEnlace.hpp"

#include<stdexcept>

std::vector<int> enquadrarContagem(const std::vector<int> &bits){
    if(bits.size() % 8 != 0){
        throw std::invalid_argument("Os dados devem conter bytes completos");
    }

    size_t quantidadeBytes = bits.size()/8;

    if(quantidadeBytes > 254){
        throw std::invalid_argument("Quadro excede o tamanho permitido");
    }

    int tamanhoQuadro = static_cast<int>(quantidadeBytes) + 1;

    std::vector<int> quadro;

    for(int i=7;i>=0;i--){
        quadro.push_back((tamanhoQuadro >> i) & 1);
    }

    quadro.insert(quadro.end(),bits.begin(),bits.end());

    return quadro;

}

std::vector<int> desenquadrarContagem(const std::vector<int> &quadro){
    if(quadro.size() < 8 || quadro.size() % 8 != 0){
        throw std::invalid_argument("Quadro incompleto ou invalido");
    }

    int tamanhoQuadro = 0;

    for(int i=0;i<8;i++){
        tamanhoQuadro = (tamanhoQuadro << 1) | quadro[i];
    }

    if(tamanhoQuadro == 0 || static_cast<size_t>(tamanhoQuadro) != quadro.size() / 8){
        throw std::invalid_argument("Tamanho do quadro incorreto");
    }

    return std::vector<int>(quadro.begin()+8,quadro.end());
}

std::vector<int> enquadrarInsercaoBytes(const std::vector<int> &bits){
    const int FLAG = 0x0F;
    const int ESC = 0x1B;

    if(bits.size()%8 != 0){
        throw std::invalid_argument("Os dados devem conter bytes completos");
    }

    std::vector<int> quadro;

    auto adicionarByte = [&quadro](int byte){
        for(int i=7;i>=0;i--){
            quadro.push_back((byte >> i) & 1);
        }
    };

    adicionarByte(FLAG);

    for(size_t i = 0;i<bits.size();i+=8){
        int byte = 0;

        for(int j=0;j<8;j++){
            byte = (byte << 1) | bits[i+j];
        }
        if(byte == FLAG || byte == ESC){
            adicionarByte(ESC);
        }
        adicionarByte(byte);
    }
    adicionarByte(FLAG);

    return quadro;
}

std::vector<int> desenquadrarInsercaoBytes(const std::vector<int> &quadro){
    const int FLAG = 0x0F;
    const int ESC = 0x1B;

    if(quadro.size() < 16 || quadro.size()%8!=0){
        throw std::invalid_argument("Quadro incompleto ou invalido");
    }

    auto lerByte = [&quadro](size_t posicao){
        int byte = 0;

        for(int j=0;j<8;j++){
            byte = (byte << 1) | quadro[posicao + j];
        }
        return byte;
    };

    if(lerByte(0) != FLAG || lerByte(quadro.size() - 8) != FLAG){
        throw std::invalid_argument("Flags inicial ou final ausentes");
    }

    std::vector<int> dados;

    for(size_t i = 8;i<quadro.size() - 8;i+=8){
        int byte = lerByte(i);

        if(byte == ESC){
            if(i+8 >=quadro.size() - 8){
                throw std::invalid_argument("ESC sem byte seguinte");
            }
            i+=8;
            byte = lerByte(i);

            if(byte != FLAG  && byte != ESC){
                throw std::invalid_argument("Sequencia de escape invalida");
            }
        }else if(byte == FLAG){
            throw std::invalid_argument("FLAG inesperada dentro dos dados");
        }
        for(int j=7;j>=0;j--){
            dados.push_back((byte >> j) & 1);
        }
    }
    return dados;
}

std::vector<int> enquadrarInsercaoBits(const std::vector<int> &bits){
    const std::vector<int> FLAG = {0,1,1,1,1,1,1,0};

    std::vector<int> quadro = FLAG;

    int unsConsecutivos = 0;

    for(int bit:bits){
        quadro.push_back(bit);

        if(bit == 1){
            unsConsecutivos++;

            if(unsConsecutivos == 5){
                quadro.push_back(0);
                unsConsecutivos = 0;
            }
        }else{
            unsConsecutivos = 0;
        }
    }
    quadro.insert(quadro.end(),FLAG.begin(),FLAG.end());

    return quadro;
}

std::vector<int> desenquadrarInsercaoBits(const std::vector<int> &quadro){
    const std::vector<int> FLAG = {0,1,1,1,1,1,1,0};

    if(quadro.size() < 16){
        throw std::invalid_argument("Quadro incompleto");
    }

    for(int i=0;i<8;i++){
        if(quadro[i] != FLAG[i] || quadro[quadro.size()-8+i] != FLAG[i]){
            throw std::invalid_argument("Flags invalidas");
        }
    }
    
    std::vector<int> dados;
    int unsConsecutivos = 0;

    for(size_t i=8;i<quadro.size() - 8;i++){
        int bit = quadro[i];

        dados.push_back(bit);

        if(bit == 1){
            unsConsecutivos++;

            if(unsConsecutivos == 5){
                i++;

                if(i >= quadro.size() - 8 || quadro[i] != 0){
                    throw std::invalid_argument("Insercao de bits invalida");
                }
                unsConsecutivos = 0;
            }
        }else{
            unsConsecutivos = 0;
        }
    }
    return dados;
}

std::vector<int> adicionarParidadePar(const std::vector<int> &bits){

    std::vector<int> resultado = bits;

    int quantidadedeUns = 0;

    for(int bit : bits){
        if(bit != 0 && bit != 1){
            throw std::invalid_argument("Os dados devem conter apenas bits 0 ou 1");
        }
        if(bit == 1){
            quantidadedeUns++;
        }
    }
    int paridade = quantidadedeUns % 2;

    resultado.push_back(paridade);

    return resultado;
}

bool verificarParidadePar(const std::vector<int> &bits){
    if(bits.empty()){
        return false;
    }

    int quantidadedeUns = 0;

    for(int bit : bits){
        if(bit != 0 && bit != 1){
            return false;
        }
        if(bit == 1){
            quantidadedeUns++;
        }
    }
    return quantidadedeUns % 2 ==0;
}

static int calcularSomaChacksum(const std::vector<int> &bits){
    int soma = 0;

    for(size_t i = 0;i<bits.size();i+=8){
        int byte = 0;

        for(int j=0;j<8;j++){
            int bit = bits[i+j];
            if(bit != 0 && bit != 1){
                throw std::invalid_argument("Os dados devem conter apenas bits 0 ou 1");
            }
            byte = (byte << 1) | bit;
        }
        soma += byte;

        while(soma > 255){
            soma = (soma & 255) + (soma >> 8);
        }
    }
    return soma;
}

std::vector<int> adicionarChecksum(const std::vector<int> &bits){
    if(bits.size() % 8 != 0){
        throw std::invalid_argument("Os dados devem conter bytes completos");
    }

    int soma = calcularSomaChacksum(bits);

    int checksum = (~soma) & 255;

    std::vector<int> resultado = bits;

    for(int i=7;i>=0;i--){
        resultado.push_back((checksum >> i) & 1);
    }
    return resultado;
}

bool verificarChecksum(const std::vector<int> &bits){
    if(bits.size() < 8 || bits.size() % 8 != 0){
        return false;
    }
    try {
        int soma = calcularSomaChacksum(bits);

        int resultado = (~soma) & 255;
        return resultado == 0;
    }catch(const std::invalid_argument&){
        return false;
    }
}

static unsigned int calcularCRC32IEEE(const std::vector<int> &bits){
    if(bits.size() % 8 != 0){
        throw std::invalid_argument("CRC-32 IEEE exige bytes completos");
    }
    unsigned int crc = 0xFFFFFFFFu;

    for(size_t i=0;i<bits.size();i+=8){
        unsigned int byte = 0;

        for(int j=0;j<8;j++){
            if(bits[i+j] != 0 && bits[i+j] != 1){
                throw std::invalid_argument("Bit invalid");
            }
            byte = (byte << 1) | static_cast<unsigned int>(bits[i+j]);
        }
        crc ^= byte;

        for(int j = 0;j<8;j++){
            if(crc & 1u){
                crc = (crc >> 1) ^ 0xEDB88320u;
            }else{
                crc >>= 1;
            }
        }
    }
    return crc ^ 0xFFFFFFFFu;
}

std::vector<int> adicionarCRC32(const std::vector<int> &bits){
    unsigned int crc = calcularCRC32IEEE(bits);

    std::vector<int> mensagem = bits;

    for(int i=31;i>=0;i--){
        mensagem.push_back((crc >> i) & 1u);
    }
    return mensagem;
}

bool verificarCRC32(const std::vector<int> &quadro){
    if(quadro.size() < 32 || quadro.size() % 8 != 0){
        return false;
    }
    for(int bit : quadro){
        if(bit != 0 && bit != 1){
            return false;
        }
    }
    std::vector<int> dados(quadro.begin(),quadro.end() - 32);

    unsigned int crcCalculado = calcularCRC32IEEE(dados);

    unsigned int crcRecebido = 0;

    for(size_t i = quadro.size() - 32;i<quadro.size();i++){
        crcRecebido = (crcRecebido << 1) | static_cast<unsigned int>(quadro[i]);
    }
    return crcCalculado == crcRecebido;
}

std::vector<int> codificarHamming(const std::vector<int> &bits){
    if(bits.empty()){
        return {};
    }

    for(int bit : bits){
        if(bit != 0 && bit != 1){
            throw std::invalid_argument(
                "Os dados devem conter apenas 0 ou 1"
            );
        }
    }

    const std::size_t m = bits.size();

    std::size_t r = 0;

    while((static_cast<std::size_t>(1) << r) < (m + r + 1)){
        ++r;
    }

    const std::size_t n = m + r;

    std::vector<int> codigo(n, 0);

    std::size_t indiceDados = 0;

    for(std::size_t posicao = 1; posicao <= n; ++posicao){

        bool ehParidade =
            (posicao & (posicao - 1)) == 0;

        if(!ehParidade){
            codigo[posicao - 1] = bits[indiceDados++];
        }
    }

    for(std::size_t p = 1; p <= n; p <<= 1){

        int paridade = 0;

        for(std::size_t posicao = 1;
            posicao <= n;
            ++posicao){

            if((posicao & p) != 0){
                paridade ^= codigo[posicao - 1];
            }
        }

        codigo[p - 1] = paridade;
    }

    return codigo;
}

std::vector<int> decodificarHamming(const std::vector<int> &codigo){
    if(codigo.empty()){
        return {};
    }

    std::vector<int> corrigido = codigo;

    for(int bit : corrigido){
        if(bit != 0 && bit != 1){
            throw std::invalid_argument(
                "Codigo contem bits invalidos"
            );
        }
    }

    const std::size_t n = corrigido.size();

    std::size_t posicaoErro = 0;

    for(std::size_t p = 1; p <= n; p <<= 1){

        int paridade = 0;

        for(std::size_t posicao = 1;
            posicao <= n;
            ++posicao){

            if((posicao & p) != 0){
                paridade ^= corrigido[posicao - 1];
            }
        }

        if(paridade != 0){
            posicaoErro += p;
        }
    }

    if(posicaoErro != 0){

        if(posicaoErro > n){
            throw std::runtime_error(
                "Erro Hamming nao pode ser corrigido"
            );
        }

        corrigido[posicaoErro - 1] ^= 1;
    }

    std::vector<int> dados;

    for(std::size_t posicao = 1;
        posicao <= n;
        ++posicao){

        bool ehParidade =
            (posicao & (posicao - 1)) == 0;

        if(!ehParidade){
            dados.push_back(corrigido[posicao - 1]);
        }
    }

    return dados;
}

std::vector<int> adicionarHamming(const std::vector<int> &bits){
    if(bits.empty()){
        return {};
    }

    return codificarHamming(bits);
}

std::vector<int> removerHamming(const std::vector<int> &codigo){
    if(codigo.empty()){
        return {};
    }

    return decodificarHamming(codigo);
}

std::vector<int> adicionarParidadeColunas(const std::vector<int> &bits){
    if(bits.size() % 8 != 0){
        throw std::invalid_argument("A mensagem deve conter bytes completos");
    }

    std::vector<int> resultado = bits;
    std::vector<int> paridade(8,0);

    for(size_t i = 0;i<bits.size();i++){
        if(bits[i] != 0 && bits[i] != 1){
            throw std::invalid_argument("Bit invalido");
        }
        paridade[i % 8] ^= bits[i]; 
    }

    resultado.insert(resultado.end(),paridade.begin(),paridade.end());

    return resultado;

}

bool verificarParidadeColunas(const std::vector<int> &quadro){
    if(quadro.size() < 8 || quadro.size() % 8 != 0){
        return false;
    }

    std::vector<int> paridade(8,0);

    for(size_t i = 0;i < quadro.size();i++){
        if(quadro[i] != 0 && quadro[i] != 1){
            return false;
        }
        paridade[i%8] ^= quadro[i];
    }
    for(int bit : paridade){
        if(bit != 0){
            return false;
        }
    }
    return true;
}

std::vector<int> enquadrarEntrelacamento(const std::vector<int> &bits){
    if(bits.size() % 8 != 0){
        throw std::invalid_argument("O entelacamento exige bytes completos");
    }

    std::vector<int> quadro;
    const std::size_t quantidadeBytes = bits.size() / 8;

    for(std::size_t coluna = 0;coluna < 8;++coluna){
        for(std::size_t linha = 0;linha < quantidadeBytes;++linha){
            quadro.push_back(bits[linha*8+coluna]);
        }
    }
    return quadro;
}

std::vector<int> desenquadrarEntrelacamento(const std::vector<int> &quadro){
    if(quadro.size() % 8 != 0){
        throw std::invalid_argument("Quadro entrelacado incompleto");
    }

    std::vector<int> bits(quadro.size());
    const std::size_t quantidadeBytes = quadro.size()/8;

    std::size_t posicao = 0;

    for(std::size_t coluna = 0;coluna < 8;++coluna){
        for(std::size_t linha = 0;linha < quantidadeBytes;++linha){
            bits[linha*8 + coluna] = quadro[posicao++];
        }
    }
    return bits;
}