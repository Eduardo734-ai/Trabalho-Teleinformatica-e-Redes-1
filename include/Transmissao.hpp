/* =========================================================================
 * Ficheiro: Transmissao.hpp
 * Descrição: Definições da interface de integração vertical do simulador.
 *            Contém os enumeradores de configuração (Enquadramento, Controlo 
 *            de Erros, Modulação) e as assinaturas das funções que orquestram
 *            o envio da mensagem pela camada de enlace, física e canal AWGN.
 * ========================================================================= */

#ifndef TRANSMISSAO_HPP
#define TRANSMISSAO_HPP

#include <string>
#include <vector>
#include <stdexcept>

/* 
 * Enumerações de Configuração
 * ---------------------------
 * Definem as técnicas e protocolos disponíveis para configurar a simulação.
 * Estes valores são selecionados na Interface Gráfica ou definidos nos testes.
 */
enum class TipoEnquadramento {
    CONTAGEM,
    INSERCAO_BYTES,
    INSERCAO_BITS,
    ENTRELACAMENTO
};

enum class TipoControleErros {
    NENHUM,
    CRC32,
    HAMMING,
    PARIDADE,
    CHECKSUM,
    PARIDADE_COLUNAS
};

enum class TipoModulacao {
    NRZ_POLAR,
    MANCHESTER,
    BIPOLAR,
    ASK,
    FSK,
    PSK8,
    QAM32
};

/* 
 * Estrutura: ResultadoTransmissao
 * -------------------------------
 * Agrupa os dados resultantes de uma transmissão completa.
 * É utilizada principalmente pela Interface Gráfica (GTK) para obter
 * a string decodificada e os dados necessários para desenhar os gráficos.
 */
struct ResultadoTransmissao {
    std::string mensagemRecebida;

    // Sinal elétrico (V/W) original, antes de passar pelo canal.
    std::vector<double> sinalOriginal;

    // Sinal elétrico degradado após a adição do ruído AWGN.
    std::vector<double> sinalRecebido;
};

/* 
 * Classe: ErroTransmissao
 * -----------------------
 * Exceção personalizada lançada quando ocorre uma falha na receção 
 * (ex: erro não corrigível pelo Hamming, CRC inválido).
 * Guarda o estado dos sinais para que a interface possa desenhar os gráficos
 * mesmo quando a transmissão falha e é interrompida.
 */
class ErroTransmissao : public std::runtime_error {
public:
    std::vector<double> sinalOriginal;
    std::vector<double> sinalRecebido;

    ErroTransmissao(
        const std::string& mensagem,
        const std::vector<double>& original,
        const std::vector<double>& recebido
    )
        : std::runtime_error(mensagem),
          sinalOriginal(original),
          sinalRecebido(recebido) {}
};

/* 
 * Função: transmitirComDetalhes
 * -----------------------------
 * Simula a descida e subida na pilha de protocolos (Integração Vertical).
 * 
 * Parâmetros:
 *   - mensagem: Texto legível originado na aplicação transmissora.
 *   - enquadramento: Técnica de montagem do quadro na camada de enlace.
 *   - controle: Mecanismo de deteção/correção de erro na camada de enlace.
 *   - modulacao: Esquema de codificação banda-base ou portadora (Física).
 *   - mediaRuido: Média da variável aleatória Gaussiana (AWGN).
 *   - desvioRuido: Desvio-padrão (nível de degradação) do ruído AWGN.
 * 
 * Retorno:
 *   - Objeto ResultadoTransmissao com a mensagem final e os sinais da simulação.
 */
ResultadoTransmissao transmitirComDetalhes(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
);

/* 
 * Função: transmitirMensagem
 * --------------------------
 * Função simplificada legada, utilizada primariamente pelas rotinas de 
 * testes automatizados do ficheiro Simulador.cpp.
 * Executa a mesma lógica da integração vertical, mas descarta os vetores 
 * de sinal, devolvendo unicamente a string recebida.
 */
std::string transmitirMensagem(
    const std::string& mensagem,
    TipoEnquadramento enquadramento,
    TipoControleErros controle,
    TipoModulacao modulacao,
    double mediaRuido,
    double desvioRuido
);

#endif