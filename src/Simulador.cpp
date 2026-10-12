/* =========================================================================
 * Ficheiro: Simulador.cpp
 * Descrição: Ficheiro principal do simulador de redes. Contém a rotina
 *            de entrada (main) que inicializa a interface gráfica ou 
 *            executa as baterias de testes automatizados para validar a 
 *            camada física e de enlace.
 * ========================================================================= */

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cstddef>

#include "Aplicacao.hpp"
#include "CamadaFisica.hpp"
#include "CamadaEnlace.hpp"
#include "InterfaceGUI.hpp"
#include "Transmissao.hpp"

/* 
 * Função: testarTransmissaoConfiguravel
 * -------------------------------------
 * Executa uma bateria de testes combinando diferentes esquemas de modulação,
 * protocolos de enquadramento e mecanismos de controlo de erros para garantir
 * que a integração vertical das camadas funciona corretamente num canal ideal.
 */
void testarTransmissaoConfiguravel() {
    std::cout << "\n=== TRANSMISSAO CONFIGURAVEL ===\n";

    const TipoModulacao modulacoes[] = {
        TipoModulacao::NRZ_POLAR, TipoModulacao::MANCHESTER, TipoModulacao::BIPOLAR,
        TipoModulacao::ASK, TipoModulacao::FSK, TipoModulacao::PSK8, TipoModulacao::QAM32
    };

    const char* nomes[] = {
        "NRZ-Polar", "Manchester", "Bipolar", "ASK", "FSK", "8PSK", "32-QAM"
    };

    const TipoEnquadramento enquadramentos[] = {
        TipoEnquadramento::CONTAGEM, TipoEnquadramento::INSERCAO_BYTES, TipoEnquadramento::INSERCAO_BITS
    };

    const TipoControleErros controles[] = {
        TipoControleErros::NENHUM, TipoControleErros::CRC32, TipoControleErros::HAMMING
    };

    const char* nomesTestes[] = { "Contagem", "CRC-32", "Hamming" };

    int aprovados = 0;
    int reprovados = 0;

    // Testa as sete modulações com três configurações distintas
    for (int i = 0; i < 7; i++) {
        std::cout << "\nModulacao: " << nomes[i] << "\n";

        for (int j = 0; j < 3; j++) {
            try {
                std::string recebida = transmitirMensagem(
                    "OLA", enquadramentos[j], controles[j], modulacoes[i], 0.0, 0.0
                );

                if (recebida == "OLA") {
                    std::cout << nomesTestes[j] << ": OK\n";
                    aprovados++;
                } else {
                    std::cout << nomesTestes[j] << ": ERRO - mensagem recebida: " << recebida << "\n";
                    reprovados++;
                }
            }
            catch (const std::exception& erro) {
                std::cout << nomesTestes[j] << ": ERRO - " << erro.what() << "\n";
                reprovados++;
            }
        }
    }

    std::cout << "\n=== RESULTADO FINAL ===\n"
              << "Testes aprovados: " << aprovados << "\n"
              << "Testes reprovados: " << reprovados << "\n";
}

/* 
 * Função: testarTransmissaoComRuido
 * ---------------------------------
 * Avalia o impacto de diferentes níveis de desvio-padrão (ruído AWGN) 
 * na fiabilidade da transmissão para cada tipo de modulação digital e portadora.
 */
void testarTransmissaoComRuido() {
    std::cout << "\n=== TESTES COM RUIDO AWGN ===\n";

    const TipoModulacao modulacoes[] = {
        TipoModulacao::NRZ_POLAR, TipoModulacao::MANCHESTER, TipoModulacao::BIPOLAR,
        TipoModulacao::ASK, TipoModulacao::FSK, TipoModulacao::PSK8, TipoModulacao::QAM32
    };

    const char* nomes[] = {
        "NRZ-Polar", "Manchester", "Bipolar", "ASK", "FSK", "8PSK", "32-QAM"
    };

    const double desvios[] = { 0.0, 0.1, 0.3, 0.5, 1.0 };
    const int repeticoes = 100;

    for (int i = 0; i < 7; i++) {
        std::cout << "\nModulacao: " << nomes[i] << "\n";

        for (double desvio : desvios) {
            int sucessos = 0;
            int erros = 0;

            for (int tentativa = 0; tentativa < repeticoes; tentativa++) {
                try {
                    std::string recebida = transmitirMensagem(
                        "OLA", TipoEnquadramento::CONTAGEM, TipoControleErros::NENHUM, 
                        modulacoes[i], 0.0, desvio
                    );

                    if (recebida == "OLA") sucessos++;
                    else erros++;
                }
                catch (const std::exception&) {
                    erros++;
                }
            }

            std::cout << "Desvio: " << desvio << " | Sucessos: " << sucessos 
                      << " | Erros: " << erros << "\n";
        }
    }
}

/* 
 * Função: testarBER (Bit Error Rate)
 * ----------------------------------
 * Calcula a taxa de erro de bit (BER) isolando o canal físico, injetando ruído
 * num fluxo cru de bits e comparando a entrada com a saída bit a bit.
 */
void testarBER() {
    std::cout << "\n=== TESTES DE BER ===\n";

    const TipoModulacao modulacoes[] = {
        TipoModulacao::NRZ_POLAR, TipoModulacao::MANCHESTER, TipoModulacao::BIPOLAR,
        TipoModulacao::ASK, TipoModulacao::FSK, TipoModulacao::PSK8, TipoModulacao::QAM32
    };

    const char* nomes[] = {
        "NRZ-Polar", "Manchester", "Bipolar", "ASK", "FSK", "8PSK", "32-QAM"
    };

    const double desvios[] = { 0.0, 0.1, 0.3, 0.5, 1.0 };
    const int repeticoes = 1000;

    // Usamos apenas os bits da mensagem pura (sem enlace)
    const std::vector<int> bitsOriginais = textoParaBits("OLA");

    for (int i = 0; i < 7; i++) {
        std::cout << "\nModulacao: " << nomes[i] << "\n";

        for (double desvio : desvios) {
            long long totalBits = 0;
            long long bitsErrados = 0;

            for (int tentativa = 0; tentativa < repeticoes; tentativa++) {
                std::vector<int> bits = bitsOriginais;

                // Preenchimento para símbolos completos (8PSK e 32-QAM)
                if (modulacoes[i] == TipoModulacao::PSK8) {
                    while (bits.size() % 3 != 0) bits.push_back(0);
                } else if (modulacoes[i] == TipoModulacao::QAM32) {
                    while (bits.size() % 5 != 0) bits.push_back(0);
                }

                // Modulação
                std::vector<double> sinal;
                switch (modulacoes[i]) {
                    case TipoModulacao::NRZ_POLAR: sinal = codificarNRZPolar(bits); break;
                    case TipoModulacao::MANCHESTER: sinal = codificarManchester(bits); break;
                    case TipoModulacao::BIPOLAR: sinal = codificarBipolar(bits); break;
                    case TipoModulacao::ASK: sinal = modularASK(bits); break;
                    case TipoModulacao::FSK: sinal = modularFSK(bits); break;
                    case TipoModulacao::PSK8: sinal = modular8PSK(bits); break;
                    case TipoModulacao::QAM32: sinal = modular32QAM(bits); break;
                }

                // Aplicação do canal AWGN
                std::vector<double> sinalRecebido = adicionarRuidoAWGN(sinal, 0.0, desvio);

                // Demodulação
                std::vector<int> bitsRecebidos;
                switch (modulacoes[i]) {
                    case TipoModulacao::NRZ_POLAR: bitsRecebidos = decodificarNRZPolar(sinalRecebido); break;
                    case TipoModulacao::MANCHESTER: bitsRecebidos = decodificarManchester(sinalRecebido); break;
                    case TipoModulacao::BIPOLAR: bitsRecebidos = decodificarBipolar(sinalRecebido); break;
                    case TipoModulacao::ASK: bitsRecebidos = demodularASK(sinalRecebido); break;
                    case TipoModulacao::FSK: bitsRecebidos = demodularFSK(sinalRecebido); break;
                    case TipoModulacao::PSK8: bitsRecebidos = demodular8PSK(sinalRecebido); break;
                    case TipoModulacao::QAM32: bitsRecebidos = demodular32QAM(sinalRecebido); break;
                }

                if (bitsRecebidos.size() < bitsOriginais.size()) {
                    throw std::runtime_error("Demodulacao retornou menos bits que o esperado");
                }

                bitsRecebidos.resize(bitsOriginais.size());

                // Comparação bit a bit
                for (std::size_t j = 0; j < bitsOriginais.size(); j++) {
                    totalBits++;
                    if (bitsOriginais[j] != bitsRecebidos[j]) {
                        bitsErrados++;
                    }
                }
            }

            double ber = static_cast<double>(bitsErrados) / totalBits;
            std::cout << "Desvio: " << desvio << " | Bits: " << totalBits 
                      << " | Erros: " << bitsErrados << " | BER: " << ber << "\n";
        }
    }
}

/* 
 * Função: testarControleErrosComRuido
 * -----------------------------------
 * Verifica a robustez dos protocolos da camada de enlace em ambiente ruidoso.
 */
void testarControleErrosComRuido() {
    std::cout << "\n=== CONTROLE DE ERROS COM AWGN ===\n";

    const TipoControleErros controles[] = {
        TipoControleErros::NENHUM, TipoControleErros::CRC32, TipoControleErros::HAMMING
    };

    const char* nomes[] = { "Sem controle", "CRC-32", "Hamming" };
    const double desvios[] = { 0.0, 0.3, 0.5, 1.0 };
    const int repeticoes = 100;
    const TipoModulacao modulacao = TipoModulacao::FSK;

    for (int i = 0; i < 3; i++) {
        std::cout << "\nControle: " << nomes[i] << "\n";

        for (double desvio : desvios) {
            int corretas = 0;
            int incorretas = 0;
            int rejeitadas = 0;

            for (int tentativa = 0; tentativa < repeticoes; tentativa++) {
                try {
                    std::string recebida = transmitirMensagem(
                        "OLA", TipoEnquadramento::INSERCAO_BITS, controles[i], 
                        modulacao, 0.0, desvio
                    );

                    if (recebida == "OLA") corretas++;
                    else incorretas++;
                }
                catch (const std::exception&) {
                    rejeitadas++;
                }
            }

            std::cout << "Desvio: " << desvio << " | Corretas: " << corretas 
                      << " | Incorretas: " << incorretas << " | Rejeitadas: " << rejeitadas << "\n";
        }
    }
}

/* 
 * Função: testarErrosControlados
 * ------------------------------
 * Testa forçadamente os algoritmos de verificação e correção injetando
 * bit flips manuais para validar se o CRC-32 deteta e se o Hamming corrige.
 */
void testarErrosControlados() {
    std::cout << "\n=== TESTES CONTROLADOS DE ERROS ===\n";

    const std::vector<int> mensagem = textoParaBits("OLA");

    // TESTE 1: CRC-32 sem erros
    std::vector<int> quadroCRC = adicionarCRC32(mensagem);
    bool crcSemErro = verificarCRC32(quadroCRC);
    std::cout << "\nCRC-32 sem erros: " << (crcSemErro ? "OK" : "FALHOU") << "\n";

    // TESTE 2: CRC-32 com um bit invertido
    std::vector<int> crcCorrompido = quadroCRC;
    crcCorrompido[3] ^= 1; // Injeção de erro
    bool crcDetectou = !verificarCRC32(crcCorrompido);
    std::cout << "CRC-32 detectou um erro: " << (crcDetectou ? "OK" : "FALHOU") << "\n";

    // TESTE 3: Hamming sem erros
    std::vector<int> quadroHamming = adicionarHamming(mensagem);
    std::vector<int> recuperada = removerHamming(quadroHamming);
    bool hammingSemErro = (recuperada == mensagem);
    std::cout << "\nHamming sem erros: " << (hammingSemErro ? "OK" : "FALHOU") << "\n";

    // TESTE 4: Hamming com um bit invertido
    std::vector<int> hammingUmErro = quadroHamming;
    hammingUmErro[2] ^= 1;
    std::vector<int> corrigida = removerHamming(hammingUmErro);
    bool hammingCorrigiu = (corrigida == mensagem);
    std::cout << "Hamming corrigiu um erro: " << (hammingCorrigiu ? "OK" : "FALHOU") << "\n";

    // TESTE 5: Hamming com dois bits invertidos (limite do protocolo)
    std::vector<int> hammingDoisErros = quadroHamming;
    hammingDoisErros[2] ^= 1;
    hammingDoisErros[4] ^= 1;
    std::vector<int> resultadoDoisErros = removerHamming(hammingDoisErros);
    bool recuperouDoisErros = (resultadoDoisErros == mensagem);
    std::cout << "Hamming com dois erros no mesmo bloco: " 
              << (recuperouDoisErros ? "Mensagem recuperada" : "Mensagem incorreta") << "\n";
}

/* 
 * Função: main
 * ------------
 * Ponto de entrada do simulador. Executa testes via CLI se a flag "--testes"
 * for passada, caso contrário, inicializa a interface gráfica (GTK).
 */
int main(int argc, char* argv[]) {
    // Interceta a flag de testes via linha de comandos
    if (argc > 1 && std::string(argv[1]) == "--testes") {
        testarTransmissaoConfiguravel();
        testarTransmissaoComRuido();
        testarBER();
        testarControleErrosComRuido();
        testarErrosControlados();
        return 0;
    }

    // Inicializa a interface principal
    iniciarInterfaceGrafica(argc, argv);

    return 0;
}