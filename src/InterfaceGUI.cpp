/* =========================================================================
 * Arquivo: InterfaceGUI.cpp
 * Descrição: Interface gráfica do simulador (GTK 3), organizada como a
 *            Figura 1 do enunciado:
 *              - Configuração geral: tamanho máximo de quadro, tamanho do
 *                EDC, tipos de enquadramento, de detecção/correção, de
 *                modulação digital e analógica, e o ruído (x e σ);
 *              - Coluna Tx e coluna Rx, com as saídas de cada camada:
 *                aplicação (texto e bits), enlace (bits da detecção/correção
 *                e do enquadramento) e física (amostradores de sinal).
 * ========================================================================= */

#include <gtk/gtk.h>

#include "InterfaceGUI.hpp"
#include "Simulador.hpp"

#include <algorithm>
#include <cmath>
#include <exception>
#include <locale>
#include <sstream>
#include <string>
#include <vector>

namespace {

/* =========================================================================
 * OPÇÕES DOS MENUS
 * A posição de cada nome corresponde à posição do valor no vetor ao lado.
 * ========================================================================= */

const std::vector<const char*> NOMES_ENQUADRAMENTOS = {
    "Contagem de caracteres", "Flags com inserção de bytes",
    "Flags com inserção de bits", "Entrelaçamento de bits"};
const std::vector<TipoEnquadramento> ENQUADRAMENTOS = {
    TipoEnquadramento::CONTAGEM, TipoEnquadramento::INSERCAO_BYTES,
    TipoEnquadramento::INSERCAO_BITS, TipoEnquadramento::ENTRELACAMENTO};

const std::vector<const char*> NOMES_CONTROLES = {
    "Nenhum", "Bit de paridade par", "Checksum", "CRC-32 (IEEE 802)",
    "Código de Hamming", "Paridade por colunas (extra)"};
const std::vector<TipoControleErros> CONTROLES = {
    TipoControleErros::NENHUM, TipoControleErros::PARIDADE, TipoControleErros::CHECKSUM,
    TipoControleErros::CRC32, TipoControleErros::HAMMING, TipoControleErros::PARIDADE_COLUNAS};

const std::vector<const char*> NOMES_CODIFICACOES = {"NRZ-Polar", "Manchester", "Bipolar"};
const std::vector<TipoCodificacao> CODIFICACOES = {
    TipoCodificacao::NRZ_POLAR, TipoCodificacao::MANCHESTER, TipoCodificacao::BIPOLAR};

const std::vector<const char*> NOMES_MODULACOES = {
    "Nenhuma (banda-base direto no meio)", "ASK", "FSK", "8PSK", "32-QAM"};
const std::vector<TipoModulacao> MODULACOES = {
    TipoModulacao::NENHUMA, TipoModulacao::ASK, TipoModulacao::FSK,
    TipoModulacao::PSK8, TipoModulacao::QAM32};

const std::vector<const char*> NOMES_TAMANHOS_EDC = {"8 bits", "16 bits", "32 bits"};
const std::vector<int> TAMANHOS_EDC = {8, 16, 32};

/* =========================================================================
 * ESTRUTURAS DA INTERFACE
 * ========================================================================= */

// Um "amostrador de sinal" da Figura 1: descrição + gráfico com rolagem horizontal
struct Amostrador {
    GtkWidget* descricao = nullptr;
    GtkWidget* area = nullptr;
    std::vector<double> sinal;
    bool emDegraus = true;            // banda-base em degraus; portadora como curva
    std::string mensagemSemSinal;     // texto mostrado quando a etapa não gera sinal
};

// Ponteiros para os widgets usados nos callbacks
struct ComponentesGUI {
    // Configuração geral
    GtkWidget* tamanhoQuadro = nullptr;
    GtkWidget* tamanhoEDC = nullptr;
    GtkWidget* enquadramento = nullptr;
    GtkWidget* controleErros = nullptr;
    GtkWidget* modulacaoDigital = nullptr;
    GtkWidget* modulacaoAnalogica = nullptr;
    GtkWidget* mediaRuido = nullptr;
    GtkWidget* desvioRuido = nullptr;
    GtkWidget* observacaoFisica = nullptr;

    // Entrada de texto do transmissor e resultado geral
    GtkWidget* entradaTexto = nullptr;
    GtkWidget* resultado = nullptr;

    // Coluna Tx
    GtkWidget* txTexto = nullptr;
    GtkWidget* txBitsAplicacao = nullptr;
    GtkWidget* txBitsDeteccao = nullptr;
    GtkWidget* txBitsEnquadramento = nullptr;
    Amostrador txCodificador;
    Amostrador txModulador;

    // Coluna Rx
    GtkWidget* rxTexto = nullptr;
    GtkWidget* rxBitsAplicacao = nullptr;
    GtkWidget* rxBitsDeteccao = nullptr;
    GtkWidget* rxBitsDesenquadramento = nullptr;
    Amostrador rxDecodificador;
    Amostrador rxDemodulador;
};

/* =========================================================================
 * FUNÇÕES AUXILIARES DE TEXTO
 * ========================================================================= */

/*
 * Função: lerNumero
 * -----------------
 * Lê o texto de um campo de entrada GTK e converte-o para double.
 * Aceita tanto vírgula quanto ponto como separador decimal ("0,5" ou "0.5").
 * A conversão usa a localidade "C" de propósito: o gtk_init() ativa o idioma
 * do sistema, e num Linux em português o strtod() só aceitaria vírgula.
 */
bool lerNumero(GtkWidget* entrada, double& valor) {
    std::string texto = gtk_entry_get_text(GTK_ENTRY(entrada));
    std::replace(texto.begin(), texto.end(), ',', '.');

    std::istringstream leitor(texto);
    leitor.imbue(std::locale::classic());
    leitor >> valor;

    if (leitor.fail() || !std::isfinite(valor)) {
        return false;
    }

    // Válido apenas se não sobrou nada além de espaços depois do número
    char resto;
    return !(leitor >> resto);
}

/*
 * Função: textoParaExibicao
 * -------------------------
 * Prepara a mensagem recebida para ser mostrada num GtkLabel. Com ruído, o
 * receptor pode reconstruir bytes de controle (inclusive o nulo '\0', que
 * cortaria o texto) ou sequências UTF-8 inválidas. Esses bytes são trocados
 * pelo caractere de substituição "�".
 */
std::string textoParaExibicao(const std::string& texto) {
    std::string seguro;

    for (unsigned char caractere : texto) {
        if (caractere < 0x20 || caractere == 0x7F) {
            seguro += "\xEF\xBF\xBD"; // "�" (U+FFFD)
        } else {
            seguro += static_cast<char>(caractere);
        }
    }

    gchar* valido = g_utf8_make_valid(seguro.c_str(), static_cast<gssize>(seguro.size()));
    std::string resultado(valido);
    g_free(valido);
    return resultado;
}

/*
 * Função: formatarBits
 * --------------------
 * Converte um vetor de bits em texto, com um espaço a cada 8 bits.
 */
std::string formatarBits(const std::vector<int>& bits) {
    std::string saida;
    for (std::size_t i = 0; i < bits.size(); ++i) {
        if (i > 0 && i % 8 == 0) saida += ' ';
        saida += static_cast<char>('0' + bits[i]);
    }
    return saida;
}

// Recorte [inicio, fim) de um vetor de bits, para mostrar dados e EDC separados
std::vector<int> recorteBits(const std::vector<int>& bits, std::size_t inicio, std::size_t fim) {
    return std::vector<int>(bits.begin() + static_cast<long>(std::min(inicio, bits.size())),
                            bits.begin() + static_cast<long>(std::min(fim, bits.size())));
}

std::string rotuloQuadro(std::size_t indice) {
    return "Q" + std::to_string(indice + 1);
}

// Troca o conteúdo de uma caixa de texto (GtkTextView)
void definirTexto(GtkWidget* visao, const std::string& texto) {
    GtkTextBuffer* buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(visao));
    gtk_text_buffer_set_text(buffer, texto.c_str(), -1);
}

// Mostra um texto num rótulo com uma cor (verde, laranja ou vermelho)
void definirResultado(GtkWidget* rotulo, const std::string& texto, const char* cor) {
    gchar* escapado = g_markup_escape_text(texto.c_str(), -1);
    const std::string marcacao = std::string("<b><span foreground=\"") + cor + "\">" + escapado + "</span></b>";
    gtk_label_set_markup(GTK_LABEL(rotulo), marcacao.c_str());
    g_free(escapado);
}

/* =========================================================================
 * AMOSTRADORES DE SINAL (GRÁFICOS)
 * ========================================================================= */

/*
 * Função: desenharSinal
 * ---------------------
 * Renderiza um sinal elétrico (em volts) usando Cairo. Cada amostra ocupa um
 * intervalo de mesma largura no eixo do tempo.
 *   - emDegraus = true: o nível de cada amostra é mantido até a próxima
 *     (forma correta para NRZ, Manchester e Bipolar, com 1 ou 2 amostras por bit).
 *   - emDegraus = false: as amostras são ligadas por retas (portadoras).
 */
void desenharSinal(GtkWidget* widget, cairo_t* cr, const Amostrador& amostrador) {
    const int largura = gtk_widget_get_allocated_width(widget);
    const int altura = gtk_widget_get_allocated_height(widget);
    const std::vector<double>& sinal = amostrador.sinal;

    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_paint(cr);

    if (largura <= 0 || altura <= 0) return;

    if (sinal.empty()) {
        cairo_set_source_rgb(cr, 0.55, 0.55, 0.55);
        cairo_set_font_size(cr, 12.0);
        cairo_move_to(cr, 12.0, altura / 2.0 + 4.0);
        cairo_show_text(cr, amostrador.mensagemSemSinal.c_str());
        return;
    }

    const double margemEsquerda = 55.0; // espaço para a escala em volts
    const double margem = 12.0;
    const double centroY = altura / 2.0;
    const double escalaX = (largura - margemEsquerda - margem) / static_cast<double>(sinal.size());

    // Amplitude máxima usada para normalizar o eixo vertical
    double amplitudeMaxima = 1.0;
    for (double amostra : sinal) amplitudeMaxima = std::max(amplitudeMaxima, std::abs(amostra));
    const double escalaY = (altura / 2.0 - margem) / amplitudeMaxima;

    // Eixo do zero
    cairo_set_source_rgb(cr, 0.75, 0.75, 0.75);
    cairo_set_line_width(cr, 1.0);
    cairo_move_to(cr, margemEsquerda, centroY);
    cairo_line_to(cr, largura - margem, centroY);
    cairo_stroke(cr);

    // Escala em volts (+A, 0, -A)
    std::ostringstream topo, base;
    topo.imbue(std::locale::classic());
    base.imbue(std::locale::classic());
    topo.precision(2);
    base.precision(2);
    topo << "+" << amplitudeMaxima << " V";
    base << "-" << amplitudeMaxima << " V";

    cairo_set_source_rgb(cr, 0.35, 0.35, 0.35);
    cairo_set_font_size(cr, 11.0);
    cairo_move_to(cr, 4.0, margem + 4.0);
    cairo_show_text(cr, topo.str().c_str());
    cairo_move_to(cr, 4.0, centroY + 4.0);
    cairo_show_text(cr, "0 V");
    cairo_move_to(cr, 4.0, altura - margem + 4.0);
    cairo_show_text(cr, base.str().c_str());

    // Forma de onda
    cairo_set_source_rgb(cr, 0.10, 0.40, 0.80);
    cairo_set_line_width(cr, 1.5);
    for (std::size_t i = 0; i < sinal.size(); ++i) {
        const double x = margemEsquerda + static_cast<double>(i) * escalaX;
        const double y = centroY - sinal[i] * escalaY;

        if (i == 0) cairo_move_to(cr, x, y);
        else cairo_line_to(cr, x, y);

        if (amostrador.emDegraus) cairo_line_to(cr, x + escalaX, y); // mantém o nível
    }
    cairo_stroke(cr);
}

gboolean aoDesenharAmostrador(GtkWidget* widget, cairo_t* cr, gpointer dados) {
    desenharSinal(widget, cr, *static_cast<Amostrador*>(dados));
    return FALSE;
}

/*
 * Função: atualizarAmostrador
 * ---------------------------
 * Troca o sinal mostrado e ajusta a largura do gráfico: cada amostra recebe
 * alguns pixels, e a rolagem horizontal permite percorrer o sinal inteiro.
 */
void atualizarAmostrador(Amostrador& amostrador, const std::vector<double>& sinal, bool emDegraus,
                         const std::string& descricao, const std::string& mensagemSemSinal = "") {
    amostrador.sinal = sinal;
    amostrador.emDegraus = emDegraus;
    amostrador.mensagemSemSinal = mensagemSemSinal;
    gtk_label_set_text(GTK_LABEL(amostrador.descricao), descricao.c_str());

    const double pixelsPorAmostra = emDegraus ? 10.0 : 3.0;
    const double larguraDesejada = 70.0 + pixelsPorAmostra * static_cast<double>(sinal.size());
    const int largura = static_cast<int>(std::min(larguraDesejada, 30000.0)); // limite do GTK
    gtk_widget_set_size_request(amostrador.area, sinal.empty() ? -1 : largura, 150);
    gtk_widget_queue_draw(amostrador.area);
}

/* =========================================================================
 * PREENCHIMENTO DAS SAÍDAS
 * ========================================================================= */

// Coluna Tx, camada de enlace: dados e EDC de cada quadro
std::string textoDeteccaoTX(const ResultadoTransmissor& tx, const Configuracao& configuracao) {
    std::string texto = descricaoEDC(configuracao) + "\n";

    for (std::size_t i = 0; i < tx.enlace.quadros.size(); ++i) {
        const QuadroTransmitido& quadro = tx.enlace.quadros[i];
        texto += rotuloQuadro(i) + " (" + std::to_string(quadro.dados.size() / 8) + " bytes de dados): ";

        if (configuracao.controleErros == TipoControleErros::NENHUM) {
            texto += formatarBits(quadro.dados);
        } else if (configuracao.controleErros == TipoControleErros::HAMMING) {
            texto += "código " + formatarBits(quadro.comControle);
        } else {
            texto += formatarBits(quadro.dados) + "  | EDC: " +
                     formatarBits(recorteBits(quadro.comControle, quadro.dados.size(), quadro.comControle.size()));
        }
        texto += "\n";
    }
    return texto;
}

// Coluna Tx, camada de enlace: quadros enquadrados
std::string textoEnquadramentoTX(const ResultadoTransmissor& tx) {
    std::string texto;
    for (std::size_t i = 0; i < tx.enlace.quadros.size(); ++i) {
        texto += rotuloQuadro(i) + ": " + formatarBits(tx.enlace.quadros[i].enquadrado) + "\n";
    }
    texto += "Fluxo entregue à camada física: " + std::to_string(tx.enlace.fluxo.size()) +
             " bits em " + std::to_string(tx.enlace.quadros.size()) + " quadro(s)";
    return texto;
}

// Coluna Rx, camada de enlace: resultado do desenquadramento
std::string textoDesenquadramentoRX(const ResultadoReceptor& rx) {
    std::string texto = "Fluxo recebido da camada física: " + std::to_string(rx.fisica.bits.size()) + " bits\n";
    if (!rx.enlace.aviso.empty()) texto += "Aviso: " + rx.enlace.aviso + "\n";

    for (std::size_t i = 0; i < rx.enlace.quadros.size(); ++i) {
        const QuadroRecebido& quadro = rx.enlace.quadros[i];
        texto += rotuloQuadro(i) + ": ";
        if (quadro.comControle.empty() && quadro.situacao == SituacaoQuadro::DESCARTADO) {
            texto += "não desenquadrado (" + quadro.detalhe + ")";
        } else {
            texto += formatarBits(quadro.comControle);
        }
        texto += "\n";
    }
    return texto;
}

// Coluna Rx, camada de enlace: verificação/correção de cada quadro
std::string textoDeteccaoRX(const ResultadoReceptor& rx) {
    std::string texto;
    for (std::size_t i = 0; i < rx.enlace.quadros.size(); ++i) {
        const QuadroRecebido& quadro = rx.enlace.quadros[i];
        texto += rotuloQuadro(i) + ": ";

        switch (quadro.situacao) {
            case SituacaoQuadro::ACEITO: texto += "aceito"; break;
            case SituacaoQuadro::CORRIGIDO: texto += "CORRIGIDO"; break;
            case SituacaoQuadro::DESCARTADO: texto += "DESCARTADO"; break;
        }
        texto += " (" + quadro.detalhe + ")";
        if (quadro.situacao != SituacaoQuadro::DESCARTADO) texto += "\n    dados: " + formatarBits(quadro.dados);
        texto += "\n";
    }
    if (rx.enlace.quadros.empty()) texto = "Nenhum quadro encontrado no fluxo.";
    return texto;
}

// Amostradores da camada física, nas duas colunas
void atualizarAmostradores(ComponentesGUI* gui, const ResultadoSimulacao& resultado,
                           const Configuracao& configuracao) {
    const ResultadoFisicaTransmissora& ftx = resultado.transmissor.fisica;
    const ResultadoFisicaReceptora& frx = resultado.receptor.fisica;
    const int indiceCodificacao = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->modulacaoDigital));
    const int indiceModulacao = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->modulacaoAnalogica));
    const std::string codificacao = NOMES_CODIFICACOES[static_cast<std::size_t>(indiceCodificacao)];
    const std::string modulacao = NOMES_MODULACOES[static_cast<std::size_t>(indiceModulacao)];

    if (configuracao.modulacao == TipoModulacao::NENHUMA) {
        atualizarAmostrador(gui->txCodificador, ftx.sinalBandaBase, true,
                            codificacao + ": " + std::to_string(ftx.sinalBandaBase.size()) +
                                " amostras, enviadas direto ao meio");
        atualizarAmostrador(gui->txModulador, {}, false, "Sem modulação analógica",
                            "Sem portadora: o sinal banda-base vai direto ao meio de comunicação");
        atualizarAmostrador(gui->rxDecodificador, frx.sinalBandaBase, true,
                            "Sinal recebido do meio (com ruído), decodificado como " + codificacao);
        atualizarAmostrador(gui->rxDemodulador, {}, false, "Sem modulação analógica",
                            "Sem portadora: o sinal recebido vai direto ao decodificador");
        return;
    }

    std::string descricaoCodificador = "NRZ-Polar entregue ao modulador: " +
                                       std::to_string(ftx.sinalBandaBase.size()) + " amostras (1 por bit)";
    if (ftx.bitsPreenchimento > 0) {
        descricaoCodificador += ", com " + std::to_string(ftx.bitsPreenchimento) +
                                " bit(s) 0 para completar o último símbolo";
    }
    atualizarAmostrador(gui->txCodificador, ftx.sinalBandaBase, true, descricaoCodificador);
    atualizarAmostrador(gui->txModulador, ftx.sinalModulado, false,
                        modulacao + ": " + std::to_string(ftx.sinalModulado.size()) +
                            " amostras (20 por bit ou símbolo), enviadas ao meio");
    atualizarAmostrador(gui->rxDecodificador, frx.sinalBandaBase, true,
                        "NRZ-Polar recuperado pelo demodulador: " + std::to_string(frx.sinalBandaBase.size()) +
                            " amostras");
    atualizarAmostrador(gui->rxDemodulador, frx.sinalRecebido, false,
                        "Sinal recebido do meio (com ruído): " + std::to_string(frx.sinalRecebido.size()) +
                            " amostras");
}

// Linha de resultado geral, comparando o que foi enviado com o que chegou
void atualizarResultado(ComponentesGUI* gui, const ResultadoSimulacao& resultado) {
    const ResultadoTransmissor& tx = resultado.transmissor;
    const ResultadoReceptor& rx = resultado.receptor;

    std::size_t descartados = 0, corrigidos = 0;
    for (const QuadroRecebido& quadro : rx.enlace.quadros) {
        if (quadro.situacao == SituacaoQuadro::DESCARTADO) descartados++;
        if (quadro.situacao == SituacaoQuadro::CORRIGIDO) corrigidos++;
    }

    const std::string quadros = std::to_string(tx.enlace.quadros.size()) + " quadro(s) enviado(s), " +
                                std::to_string(rx.enlace.quadros.size()) + " separado(s) pelo receptor";

    if (rx.mensagem == tx.mensagem) {
        std::string texto = "Transmissão correta: " + quadros;
        if (corrigidos > 0) texto += ", " + std::to_string(corrigidos) + " corrigido(s) pelo Hamming";
        definirResultado(gui->resultado, texto + ".", "#1b7a1b");
    } else if (descartados > 0 || !rx.enlace.aviso.empty() || rx.enlace.quadros.size() != tx.enlace.quadros.size()) {
        std::string texto = "Mensagem incompleta: " + quadros + ", " + std::to_string(descartados) +
                            " descartado(s) por erro detectado.";
        if (!rx.enlace.aviso.empty()) texto += " Desenquadramento: " + rx.enlace.aviso;
        definirResultado(gui->resultado, texto, "#b35c00");
    } else {
        definirResultado(gui->resultado,
                         "Mensagem recebida com erros que o controle escolhido não detectou (" + quadros + ").",
                         "#b00020");
    }
}

/* =========================================================================
 * EVENTOS
 * ========================================================================= */

/*
 * Função: lerConfiguracao
 * -----------------------
 * Monta a configuração geral a partir dos campos da tela.
 */
bool lerConfiguracao(ComponentesGUI* gui, Configuracao& configuracao, std::string& erro) {
    const int enquadramento = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->enquadramento));
    const int controle = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->controleErros));
    const int codificacao = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->modulacaoDigital));
    const int modulacao = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->modulacaoAnalogica));
    const int tamanhoEDC = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->tamanhoEDC));

    if (enquadramento < 0 || controle < 0 || codificacao < 0 || modulacao < 0 || tamanhoEDC < 0) {
        erro = "Selecione todas as opções da configuração geral.";
        return false;
    }

    if (!lerNumero(gui->mediaRuido, configuracao.mediaRuido) ||
        !lerNumero(gui->desvioRuido, configuracao.desvioRuido) || configuracao.desvioRuido < 0.0) {
        erro = "Informe números válidos para o ruído (ex.: 0,3 ou 0.3). O desvio-padrão não pode ser negativo.";
        return false;
    }

    configuracao.tamanhoMaximoQuadro = gtk_spin_button_get_value_as_int(GTK_SPIN_BUTTON(gui->tamanhoQuadro));
    configuracao.tamanhoEDC = TAMANHOS_EDC[static_cast<std::size_t>(tamanhoEDC)];
    configuracao.enquadramento = ENQUADRAMENTOS[static_cast<std::size_t>(enquadramento)];
    configuracao.controleErros = CONTROLES[static_cast<std::size_t>(controle)];
    configuracao.codificacao = CODIFICACOES[static_cast<std::size_t>(codificacao)];
    configuracao.modulacao = MODULACOES[static_cast<std::size_t>(modulacao)];
    return true;
}

// Limpa as saídas (usado quando a transmissão nem começa)
void limparSaidas(ComponentesGUI* gui) {
    for (GtkWidget* rotulo : {gui->txTexto, gui->rxTexto}) gtk_label_set_text(GTK_LABEL(rotulo), "");
    for (GtkWidget* visao : {gui->txBitsAplicacao, gui->txBitsDeteccao, gui->txBitsEnquadramento,
                             gui->rxBitsAplicacao, gui->rxBitsDeteccao, gui->rxBitsDesenquadramento}) {
        definirTexto(visao, "");
    }
    for (Amostrador* amostrador : {&gui->txCodificador, &gui->txModulador, &gui->rxDecodificador, &gui->rxDemodulador}) {
        atualizarAmostrador(*amostrador, {}, true, "", "");
    }
}

/*
 * Função: aoClicarTransmitir (callback)
 * -------------------------------------
 * Lê a configuração e a mensagem, executa a simulação (threads TX e RX) e
 * preenche as saídas de cada camada nas colunas Tx e Rx.
 */
void aoClicarTransmitir(GtkWidget*, gpointer dados) {
    auto* gui = static_cast<ComponentesGUI*>(dados);
    const std::string mensagem = gtk_entry_get_text(GTK_ENTRY(gui->entradaTexto));

    Configuracao configuracao;
    std::string erro;
    if (mensagem.empty()) erro = "Digite uma mensagem antes de transmitir.";
    else if (!lerConfiguracao(gui, configuracao, erro)) { /* erro já preenchido */ }

    if (!erro.empty()) {
        limparSaidas(gui);
        definirResultado(gui->resultado, erro, "#b00020");
        return;
    }

    ResultadoSimulacao resultado;
    try {
        resultado = simularComunicacao(mensagem, configuracao);
    } catch (const std::exception& excecao) {
        limparSaidas(gui);
        definirResultado(gui->resultado, std::string("Erro na transmissão: ") + excecao.what(), "#b00020");
        return;
    }

    const ResultadoTransmissor& tx = resultado.transmissor;
    const ResultadoReceptor& rx = resultado.receptor;

    // Aplicação
    gtk_label_set_text(GTK_LABEL(gui->txTexto), tx.mensagem.c_str());
    definirTexto(gui->txBitsAplicacao, formatarBits(tx.bitsAplicacao));
    gtk_label_set_text(GTK_LABEL(gui->rxTexto), textoParaExibicao(rx.mensagem).c_str());
    definirTexto(gui->rxBitsAplicacao, formatarBits(rx.bitsAplicacao));

    // Enlace
    definirTexto(gui->txBitsDeteccao, textoDeteccaoTX(tx, configuracao));
    definirTexto(gui->txBitsEnquadramento, textoEnquadramentoTX(tx));
    definirTexto(gui->rxBitsDesenquadramento, textoDesenquadramentoRX(rx));
    definirTexto(gui->rxBitsDeteccao, textoDeteccaoRX(rx));

    // Física
    atualizarAmostradores(gui, resultado, configuracao);

    atualizarResultado(gui, resultado);
}

/*
 * Função: aoMudarConfiguracao (callback)
 * --------------------------------------
 * Habilita só os campos que valem para a combinação escolhida:
 *   - o tamanho do EDC é usado pelo checksum;
 *   - com modulação analógica, o modulador recebe NRZ (Figura 1), então a
 *     escolha de modulação digital só vale para a transmissão em banda-base.
 */
void aoMudarConfiguracao(GtkWidget*, gpointer dados) {
    auto* gui = static_cast<ComponentesGUI*>(dados);

    const int controle = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->controleErros));
    const bool usaChecksum = controle >= 0 && CONTROLES[static_cast<std::size_t>(controle)] == TipoControleErros::CHECKSUM;
    gtk_widget_set_sensitive(gui->tamanhoEDC, usaChecksum);

    const int modulacao = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->modulacaoAnalogica));
    const bool semPortadora = modulacao <= 0;
    gtk_widget_set_sensitive(gui->modulacaoDigital, semPortadora);
    gtk_label_set_text(GTK_LABEL(gui->observacaoFisica),
                       semPortadora
                           ? "Sem modulação analógica: o sinal da modulação digital vai direto ao meio de comunicação."
                           : "Com modulação analógica: o codificador banda-base entrega NRZ-Polar ao modulador (Figura 1).");
}

/* =========================================================================
 * CONSTRUÇÃO DA JANELA
 * ========================================================================= */

GtkWidget* criarRotulo(const char* texto) {
    GtkWidget* rotulo = gtk_label_new(texto);
    gtk_widget_set_halign(rotulo, GTK_ALIGN_START);
    gtk_label_set_xalign(GTK_LABEL(rotulo), 0.0f); // texto quebrado também alinhado à esquerda
    return rotulo;
}

GtkWidget* criarTitulo(const char* texto) {
    GtkWidget* rotulo = gtk_label_new(nullptr);
    const std::string marcacao = std::string("<b>") + texto + "</b>";
    gtk_label_set_markup(GTK_LABEL(rotulo), marcacao.c_str());
    gtk_widget_set_halign(rotulo, GTK_ALIGN_START);
    gtk_widget_set_margin_top(rotulo, 10);
    return rotulo;
}

GtkWidget* criarMenu(const std::vector<const char*>& opcoes, int ativa = 0) {
    GtkWidget* menu = gtk_combo_box_text_new();
    for (const char* opcao : opcoes) gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(menu), opcao);
    gtk_combo_box_set_active(GTK_COMBO_BOX(menu), ativa);
    gtk_widget_set_hexpand(menu, TRUE);
    return menu;
}

// Moldura com título contendo um widget
GtkWidget* criarCelula(const char* titulo, GtkWidget* conteudo) {
    GtkWidget* moldura = gtk_frame_new(titulo);
    GtkWidget* caixa = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);
    gtk_container_set_border_width(GTK_CONTAINER(caixa), 6);
    gtk_box_pack_start(GTK_BOX(caixa), conteudo, TRUE, TRUE, 0);
    gtk_container_add(GTK_CONTAINER(moldura), caixa);
    return moldura;
}

// Saída de texto da aplicação (rótulo selecionável)
GtkWidget* criarSaidaTexto(GtkWidget** rotulo) {
    *rotulo = criarRotulo("");
    gtk_label_set_selectable(GTK_LABEL(*rotulo), TRUE);
    gtk_label_set_line_wrap(GTK_LABEL(*rotulo), TRUE);
    gtk_label_set_line_wrap_mode(GTK_LABEL(*rotulo), PANGO_WRAP_WORD_CHAR);
    return *rotulo;
}

// Saída de bits: caixa de texto somente leitura, com rolagem
GtkWidget* criarSaidaBits(GtkWidget** visao) {
    *visao = gtk_text_view_new();
    gtk_text_view_set_editable(GTK_TEXT_VIEW(*visao), FALSE);
    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(*visao), FALSE);
    gtk_text_view_set_monospace(GTK_TEXT_VIEW(*visao), TRUE);
    gtk_text_view_set_wrap_mode(GTK_TEXT_VIEW(*visao), GTK_WRAP_WORD_CHAR);

    GtkWidget* rolagem = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(rolagem), GTK_POLICY_NEVER, GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(rolagem), 95);
    gtk_container_add(GTK_CONTAINER(rolagem), *visao);
    return rolagem;
}

// Amostrador de sinal: descrição + área de desenho com rolagem horizontal
GtkWidget* criarAmostrador(Amostrador& amostrador) {
    GtkWidget* caixa = gtk_box_new(GTK_ORIENTATION_VERTICAL, 4);

    amostrador.descricao = criarRotulo("");
    gtk_label_set_line_wrap(GTK_LABEL(amostrador.descricao), TRUE);
    gtk_box_pack_start(GTK_BOX(caixa), amostrador.descricao, FALSE, FALSE, 0);

    amostrador.area = gtk_drawing_area_new();
    gtk_widget_set_size_request(amostrador.area, -1, 150);
    g_signal_connect(amostrador.area, "draw", G_CALLBACK(aoDesenharAmostrador), &amostrador);

    GtkWidget* rolagem = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(rolagem), GTK_POLICY_AUTOMATIC, GTK_POLICY_NEVER);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(rolagem), 165);
    gtk_container_add(GTK_CONTAINER(rolagem), amostrador.area);
    gtk_box_pack_start(GTK_BOX(caixa), rolagem, TRUE, TRUE, 0);
    return caixa;
}

// Bloco "Configuração geral" da Figura 1
GtkWidget* criarConfiguracaoGeral(ComponentesGUI* gui) {
    GtkWidget* grade = gtk_grid_new();
    gtk_grid_set_row_spacing(GTK_GRID(grade), 6);
    gtk_grid_set_column_spacing(GTK_GRID(grade), 10);
    gtk_container_set_border_width(GTK_CONTAINER(grade), 8);

    gui->tamanhoQuadro = gtk_spin_button_new_with_range(1, LIMITE_TAMANHO_QUADRO, 1);
    gtk_spin_button_set_value(GTK_SPIN_BUTTON(gui->tamanhoQuadro), Configuracao{}.tamanhoMaximoQuadro);
    gtk_widget_set_hexpand(gui->tamanhoQuadro, TRUE);
    gui->tamanhoEDC = criarMenu(NOMES_TAMANHOS_EDC, 1);
    gui->enquadramento = criarMenu(NOMES_ENQUADRAMENTOS);
    gui->controleErros = criarMenu(NOMES_CONTROLES);
    gui->modulacaoDigital = criarMenu(NOMES_CODIFICACOES);
    gui->modulacaoAnalogica = criarMenu(NOMES_MODULACOES);
    gui->mediaRuido = gtk_entry_new();
    gui->desvioRuido = gtk_entry_new();
    gtk_entry_set_text(GTK_ENTRY(gui->mediaRuido), "0");
    gtk_entry_set_text(GTK_ENTRY(gui->desvioRuido), "0");

    gtk_grid_attach(GTK_GRID(grade), criarRotulo("Tamanho máximo de quadro (bytes de dados):"), 0, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), gui->tamanhoQuadro, 1, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarRotulo("Tamanho do EDC (checksum):"), 2, 0, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), gui->tamanhoEDC, 3, 0, 1, 1);

    gtk_grid_attach(GTK_GRID(grade), criarRotulo("Tipo de enquadramento:"), 0, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), gui->enquadramento, 1, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarRotulo("Tipo de detecção ou correção:"), 2, 1, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), gui->controleErros, 3, 1, 1, 1);

    gtk_grid_attach(GTK_GRID(grade), criarRotulo("Tipo de modulação digital:"), 0, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), gui->modulacaoDigital, 1, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarRotulo("Tipo de modulação analógica:"), 2, 2, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), gui->modulacaoAnalogica, 3, 2, 1, 1);

    gtk_grid_attach(GTK_GRID(grade), criarRotulo("Ruído: média x (V):"), 0, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), gui->mediaRuido, 1, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarRotulo("Ruído: desvio-padrão σ (V):"), 2, 3, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), gui->desvioRuido, 3, 3, 1, 1);

    gui->observacaoFisica = criarRotulo("");
    gtk_grid_attach(GTK_GRID(grade), gui->observacaoFisica, 0, 4, 4, 1);

    for (GtkWidget* menu : {gui->controleErros, gui->modulacaoAnalogica}) {
        g_signal_connect(menu, "changed", G_CALLBACK(aoMudarConfiguracao), gui);
    }
    aoMudarConfiguracao(nullptr, gui);

    GtkWidget* moldura = gtk_frame_new("Configuração geral");
    gtk_container_add(GTK_CONTAINER(moldura), grade);
    return moldura;
}

// Colunas Tx e Rx com as saídas de cada camada (Figura 1)
GtkWidget* criarColunasTxRx(ComponentesGUI* gui) {
    GtkWidget* grade = gtk_grid_new();
    gtk_grid_set_column_homogeneous(GTK_GRID(grade), TRUE);
    gtk_grid_set_row_spacing(GTK_GRID(grade), 6);
    gtk_grid_set_column_spacing(GTK_GRID(grade), 12);

    int linha = 0;
    gtk_grid_attach(GTK_GRID(grade), criarTitulo("TRANSMISSOR (Tx)"), 0, linha, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarTitulo("RECEPTOR (Rx)"), 1, linha++, 1, 1);

    // Aplicação de rede
    gtk_grid_attach(GTK_GRID(grade), criarTitulo("Aplicação de rede"), 0, linha++, 2, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Saída de texto", criarSaidaTexto(&gui->txTexto)), 0, linha, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Saída de texto (conversor de bits em texto)",
                                                 criarSaidaTexto(&gui->rxTexto)), 1, linha++, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Saída de bits (codificador em bits)",
                                                 criarSaidaBits(&gui->txBitsAplicacao)), 0, linha, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Saída de bits (entregue pela camada de enlace)",
                                                 criarSaidaBits(&gui->rxBitsAplicacao)), 1, linha++, 1, 1);

    // Camada de enlace
    gtk_grid_attach(GTK_GRID(grade), criarTitulo("Camada de enlace"), 0, linha++, 2, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Detecção e correção de erros: saída de bits",
                                                 criarSaidaBits(&gui->txBitsDeteccao)), 0, linha, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Detecção e correção de erros: saída de bits",
                                                 criarSaidaBits(&gui->rxBitsDeteccao)), 1, linha++, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Enquadramento: saída de bits",
                                                 criarSaidaBits(&gui->txBitsEnquadramento)), 0, linha, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Desenquadramento: saída de bits",
                                                 criarSaidaBits(&gui->rxBitsDesenquadramento)), 1, linha++, 1, 1);

    // Camada física
    gtk_grid_attach(GTK_GRID(grade), criarTitulo("Camada física"), 0, linha++, 2, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Codificador banda-base: amostrador de sinal",
                                                 criarAmostrador(gui->txCodificador)), 0, linha, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Decodificador banda-base: amostrador de sinal",
                                                 criarAmostrador(gui->rxDecodificador)), 1, linha++, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Modulador: amostrador de sinal",
                                                 criarAmostrador(gui->txModulador)), 0, linha, 1, 1);
    gtk_grid_attach(GTK_GRID(grade), criarCelula("Demodulador: amostrador de sinal",
                                                 criarAmostrador(gui->rxDemodulador)), 1, linha++, 1, 1);
    return grade;
}

} // namespace

/*
 * Função: iniciarInterfaceGrafica
 * -------------------------------
 * Ponto de entrada da interface: constrói a janela, liga os eventos e
 * inicia o laço de eventos do GTK.
 */
void iniciarInterfaceGrafica(int argc, char* argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget* janela = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(janela), "Simulador de Redes - TR1");
    gtk_window_set_default_size(GTK_WINDOW(janela), 1280, 900);
    g_signal_connect(janela, "destroy", G_CALLBACK(gtk_main_quit), nullptr);

    auto* gui = new ComponentesGUI{};

    GtkWidget* caixa = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_set_border_width(GTK_CONTAINER(caixa), 16);

    GtkWidget* rolagem = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_container_add(GTK_CONTAINER(janela), rolagem);
    gtk_container_add(GTK_CONTAINER(rolagem), caixa);

    GtkWidget* titulo = gtk_label_new(nullptr);
    gtk_label_set_markup(GTK_LABEL(titulo), "<big><b>Simulador de Transmissão de Dados - TR1</b></big>");
    gtk_box_pack_start(GTK_BOX(caixa), titulo, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(caixa), criarConfiguracaoGeral(gui), FALSE, FALSE, 0);

    // Entrada de texto da aplicação transmissora
    GtkWidget* linhaEntrada = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    gui->entradaTexto = gtk_entry_new();
    gtk_widget_set_hexpand(gui->entradaTexto, TRUE);
    GtkWidget* botao = gtk_button_new_with_label("Transmitir");
    gtk_box_pack_start(GTK_BOX(linhaEntrada), criarRotulo("Mensagem (entrada de texto do Tx):"), FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(linhaEntrada), gui->entradaTexto, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(linhaEntrada), botao, FALSE, FALSE, 0);
    gtk_box_pack_start(GTK_BOX(caixa), linhaEntrada, FALSE, FALSE, 0);

    gui->resultado = criarRotulo("Digite uma mensagem e clique em Transmitir.");
    gtk_label_set_line_wrap(GTK_LABEL(gui->resultado), TRUE);
    gtk_box_pack_start(GTK_BOX(caixa), gui->resultado, FALSE, FALSE, 0);

    gtk_box_pack_start(GTK_BOX(caixa), criarColunasTxRx(gui), FALSE, FALSE, 0);

    g_signal_connect(botao, "clicked", G_CALLBACK(aoClicarTransmitir), gui);
    g_signal_connect(gui->entradaTexto, "activate", G_CALLBACK(aoClicarTransmitir), gui);

    gtk_widget_show_all(janela);
    gtk_main();

    delete gui;
}
