/* =========================================================================
 * Ficheiro: InterfaceGUI.cpp
 * Descrição: Implementação da interface gráfica do simulador utilizando GTK.
 *            Gere a captura de parâmetros do utilizador, invoca as camadas
 *            de transmissão e desenha os gráficos dos sinais.
 * ========================================================================= */

#include <gtk/gtk.h>
#include "InterfaceGUI.hpp"
#include "Transmissao.hpp"
#include "Aplicacao.hpp"

#include <cmath>
#include <exception>
#include <locale>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>

/* 
 * Estrutura: ComponentesGUI
 * -------------------------
 * Armazena os ponteiros para os principais widgets (elementos visuais) do GTK.
 * Facilita a passagem de múltiplos elementos para as funções de callback.
 */
struct ComponentesGUI {
    GtkWidget* entradaMensagem;
    GtkWidget* comboModulacao;
    GtkWidget* comboEnquadramento;
    GtkWidget* comboControle;
    GtkWidget* entradaMedia;
    GtkWidget* entradaDesvio;
    GtkWidget* resultado;
    GtkWidget* graficoOriginal;
    GtkWidget* graficoRecebido;

    ResultadoTransmissao ultimaTransmissao;

    // Sinais banda-base (NRZ, Manchester, Bipolar) são desenhados em degraus;
    // sinais com portadora são desenhados como curva contínua.
    bool sinalEmDegraus = true;
};

/*
 * Função: lerNumero
 * -----------------
 * Lê o texto de um campo de entrada GTK e converte-o para double.
 * Aceita tanto vírgula quanto ponto como separador decimal ("0,5" ou "0.5").
 * A conversão usa a localidade "C" de propósito: o gtk_init() ativa o idioma
 * do sistema, e num Linux em português o strtod() só aceitaria vírgula.
 */
static bool lerNumero(GtkWidget* entrada, double& valor) {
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
 * cortaria o texto do rótulo) ou sequências UTF-8 inválidas. Esses bytes
 * são trocados pelo caractere de substituição "�".
 */
static std::string textoParaExibicao(const std::string& texto) {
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
 * Converte um vetor de inteiros (bits) numa string formatada para exibição,
 * adicionando um espaço a cada 8 bits (1 byte) para facilitar a leitura.
 */
static std::string formatarBits(const std::vector<int>& bits) {
    std::ostringstream saida;

    for (std::size_t i = 0; i < bits.size(); ++i) {
        saida << bits[i];

        if ((i + 1) % 8 == 0 && i + 1 < bits.size()) {
            saida << ' ';
        }
    }

    return saida.str();
}

/*
 * Função: desenharSinal
 * ---------------------
 * Renderiza um sinal elétrico (em volts) numa área de desenho usando Cairo.
 * Cada amostra ocupa um intervalo de mesma largura no eixo do tempo.
 *   - emDegraus = true: o nível de cada amostra é mantido até a próxima
 *     (forma correta para NRZ, Manchester e Bipolar, que têm 1 ou 2 amostras
 *     por bit e ficariam parecendo triângulos se os pontos fossem ligados).
 *   - emDegraus = false: as amostras são ligadas por retas (portadoras).
 */
static void desenharSinal(GtkWidget* widget, cairo_t* cr,
                          const std::vector<double>& sinal, bool emDegraus) {
    const int largura = gtk_widget_get_allocated_width(widget);
    const int altura = gtk_widget_get_allocated_height(widget);

    // Fundo branco
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_paint(cr);

    if (sinal.empty() || largura <= 0 || altura <= 0) {
        return;
    }

    const double margemEsquerda = 55.0; // espaço para a escala em volts
    const double margem = 12.0;
    const double centroY = altura / 2.0;
    const double escalaX = (largura - margemEsquerda - margem) / static_cast<double>(sinal.size());

    // Amplitude máxima usada para normalizar o eixo vertical
    double amplitudeMaxima = 1.0;
    for (double amostra : sinal) {
        amplitudeMaxima = std::max(amplitudeMaxima, std::abs(amostra));
    }
    const double escalaY = (altura / 2.0 - margem) / amplitudeMaxima;

    // Eixo do zero e escala em volts (+A, 0, -A)
    cairo_set_source_rgb(cr, 0.75, 0.75, 0.75);
    cairo_set_line_width(cr, 1.0);
    cairo_move_to(cr, margemEsquerda, centroY);
    cairo_line_to(cr, largura - margem, centroY);
    cairo_stroke(cr);

    cairo_set_source_rgb(cr, 0.35, 0.35, 0.35);
    cairo_set_font_size(cr, 11.0);
    std::ostringstream topo, base;
    topo.imbue(std::locale::classic());
    base.imbue(std::locale::classic());
    topo.precision(2);
    base.precision(2);
    topo << "+" << amplitudeMaxima << " V";
    base << "-" << amplitudeMaxima << " V";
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

        if (i == 0) {
            cairo_move_to(cr, x, y);
        } else {
            cairo_line_to(cr, x, y);
        }
        if (emDegraus) {
            cairo_line_to(cr, x + escalaX, y); // mantém o nível até a próxima amostra
        }
    }

    cairo_stroke(cr);
}

/* Callbacks de desenho: cada área de desenho mostra um dos sinais guardados. */
static gboolean aoDesenharSinalOriginal(GtkWidget* widget, cairo_t* cr, gpointer dados) {
    auto* gui = static_cast<ComponentesGUI*>(dados);
    desenharSinal(widget, cr, gui->ultimaTransmissao.sinalOriginal, gui->sinalEmDegraus);
    return FALSE;
}

static gboolean aoDesenharSinalRecebido(GtkWidget* widget, cairo_t* cr, gpointer dados) {
    auto* gui = static_cast<ComponentesGUI*>(dados);
    desenharSinal(widget, cr, gui->ultimaTransmissao.sinalRecebido, gui->sinalEmDegraus);
    return FALSE;
}

/* 
 * Função: aoClicarTransmitir (Callback)
 * -------------------------------------
 * Acionada pelo evento de clique no botão "Transmitir". Valida as entradas, 
 * recolhe as configurações escolhidas nas caixas de seleção, invoca a rotina 
 * de transmissão e atualiza os resultados e gráficos na interface.
 */
static void aoClicarTransmitir(GtkWidget*, gpointer dados) {
    auto* gui = static_cast<ComponentesGUI*>(dados);

    const char* texto = gtk_entry_get_text(GTK_ENTRY(gui->entradaMensagem));

    if (texto[0] == '\0') {
        gtk_label_set_text(GTK_LABEL(gui->resultado), "Digite uma mensagem antes de transmitir.");
        return;
    }

    double media = 0.0;
    double desvio = 0.0;

    // Validação dos parâmetros do Ruído AWGN
    if (!lerNumero(gui->entradaMedia, media) ||
        !lerNumero(gui->entradaDesvio, desvio) ||
        desvio < 0.0) {
        gtk_label_set_text(GTK_LABEL(gui->resultado), 
            "Informe valores numericos validos. O desvio-padrao nao pode ser negativo.");
        return;
    }

    // Captura os índices selecionados nas comboboxes
    int indiceModulacao = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->comboModulacao));
    int indiceEnquadramento = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->comboEnquadramento));
    int indiceControle = gtk_combo_box_get_active(GTK_COMBO_BOX(gui->comboControle));

    // Mapeamento dos índices para os enums correspondentes
    const TipoModulacao modulacoes[] = {
        TipoModulacao::NRZ_POLAR, TipoModulacao::MANCHESTER, TipoModulacao::BIPOLAR,
        TipoModulacao::ASK, TipoModulacao::FSK, TipoModulacao::PSK8, TipoModulacao::QAM32
    };

    const TipoEnquadramento enquadramentos[] = {
        TipoEnquadramento::CONTAGEM, TipoEnquadramento::INSERCAO_BYTES,
        TipoEnquadramento::INSERCAO_BITS, TipoEnquadramento::ENTRELACAMENTO
    };

    const TipoControleErros controles[] = {
        TipoControleErros::NENHUM, TipoControleErros::CRC32, TipoControleErros::HAMMING,
        TipoControleErros::PARIDADE, TipoControleErros::CHECKSUM, TipoControleErros::PARIDADE_COLUNAS
    };

    if (indiceModulacao < 0 || indiceModulacao >= 7 ||
        indiceEnquadramento < 0 || indiceEnquadramento >= 4 ||
        indiceControle < 0 || indiceControle >= 6) {
        gtk_label_set_text(GTK_LABEL(gui->resultado), "Selecione todas as configuracoes.");
        return;
    }

    TipoModulacao modulacao = modulacoes[indiceModulacao];
    TipoEnquadramento enquadramento = enquadramentos[indiceEnquadramento];
    TipoControleErros controle = controles[indiceControle];

    gui->sinalEmDegraus = (modulacao == TipoModulacao::NRZ_POLAR ||
                           modulacao == TipoModulacao::MANCHESTER ||
                           modulacao == TipoModulacao::BIPOLAR);

    try {
        // Invoca a simulação da transmissão
        gui->ultimaTransmissao = transmitirComDetalhes(
            texto, enquadramento, controle, modulacao, media, desvio
        );

        std::string recebida = gui->ultimaTransmissao.mensagemRecebida;

        // Solicita ao GTK que redesenhe as áreas de desenho (gráficos)
        gtk_widget_queue_draw(gui->graficoOriginal);
        gtk_widget_queue_draw(gui->graficoRecebido);

        // Conversão e formatação para apresentação ao utilizador
        std::vector<int> bitsEnviados = textoParaBits(std::string(texto));
        std::vector<int> bitsRecebidos = textoParaBits(recebida);

        std::string resultado =
            "Mensagem enviada: " + std::string(texto) +
            "\nBits enviados: " + formatarBits(bitsEnviados) +
            "\n\nMensagem recebida: " + textoParaExibicao(recebida) +
            "\nBits recebidos: " + formatarBits(bitsRecebidos);

        if (recebida == texto) {
            resultado += "\nResultado: transmissao correta.";
        } else {
            resultado += "\nResultado: mensagem recebida com erros.";
        }

        gtk_label_set_text(GTK_LABEL(gui->resultado), resultado.c_str());

    }
    catch (const ErroTransmissao& erro) {
        gui->ultimaTransmissao.mensagemRecebida.clear();
        gui->ultimaTransmissao.sinalOriginal = erro.sinalOriginal;
        gui->ultimaTransmissao.sinalRecebido = erro.sinalRecebido;

        gtk_widget_queue_draw(gui->graficoOriginal);
        gtk_widget_queue_draw(gui->graficoRecebido);

        std::string resultado = "Transmissao rejeitada: " + std::string(erro.what());
        gtk_label_set_text(GTK_LABEL(gui->resultado), resultado.c_str());
    }
    catch (const std::exception& erro) {
        // Falha antes de gerar o sinal (ex.: mensagem grande demais para o quadro):
        // limpa os gráficos para não mostrar o sinal da transmissão anterior.
        gui->ultimaTransmissao = ResultadoTransmissao{};
        gtk_widget_queue_draw(gui->graficoOriginal);
        gtk_widget_queue_draw(gui->graficoRecebido);

        std::string resultado = "Erro na transmissao: " + std::string(erro.what());
        gtk_label_set_text(GTK_LABEL(gui->resultado), resultado.c_str());
    }
}

/* 
 * Função: criarCampo
 * ------------------
 * Função auxiliar que cria uma caixa de texto (GtkEntry) com um rótulo associado
 * e os empacota num contentor vertical ou horizontal.
 */
static GtkWidget* criarCampo(GtkWidget* caixa, const char* titulo) {
    GtkWidget* rotulo = gtk_label_new(titulo);
    gtk_widget_set_halign(rotulo, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(caixa), rotulo, FALSE, FALSE, 0);

    GtkWidget* entrada = gtk_entry_new();
    gtk_box_pack_start(GTK_BOX(caixa), entrada, FALSE, FALSE, 0);

    return entrada;
}

/* 
 * Função: criarSelecao
 * --------------------
 * Função auxiliar que cria um menu pendente (GtkComboBoxText) com um rótulo 
 * associado e os empacota no contentor.
 */
static GtkWidget* criarSelecao(GtkWidget* caixa, const char* titulo) {
    GtkWidget* rotulo = gtk_label_new(titulo);
    gtk_widget_set_halign(rotulo, GTK_ALIGN_START);
    gtk_box_pack_start(GTK_BOX(caixa), rotulo, FALSE, FALSE, 0);

    GtkWidget* combo = gtk_combo_box_text_new();
    gtk_box_pack_start(GTK_BOX(caixa), combo, FALSE, FALSE, 0);

    return combo;
}

/* 
 * Função: iniciarInterfaceGrafica
 * -------------------------------
 * Ponto de entrada para a renderização do GTK. Constrói a janela principal, 
 * insere os campos de configuração da simulação e vincula os eventos (sinais).
 */
void iniciarInterfaceGrafica(int argc, char* argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget* janela = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(janela), "Simulador de Redes - TR1");
    gtk_window_set_default_size(GTK_WINDOW(janela), 800, 650);

    g_signal_connect(janela, "destroy", G_CALLBACK(gtk_main_quit), nullptr);

    // Contentor principal e scroll
    GtkWidget* caixa = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);
    gtk_container_set_border_width(GTK_CONTAINER(caixa), 24);

    GtkWidget* rolagem = gtk_scrolled_window_new(nullptr, nullptr);
    gtk_container_add(GTK_CONTAINER(janela), rolagem);
    gtk_container_add(GTK_CONTAINER(rolagem), caixa);

    GtkWidget* titulo = gtk_label_new("Simulador de Transmissao de Dados");
    gtk_box_pack_start(GTK_BOX(caixa), titulo, FALSE, FALSE, 0);

    auto* gui = new ComponentesGUI{};

    // Construção dos campos de entrada
    gui->entradaMensagem = criarCampo(caixa, "Mensagem a transmitir:");
    gui->comboModulacao = criarSelecao(caixa, "Modulacao:");

    const char* modulacoes[] = {
        "NRZ-Polar", "Manchester", "Bipolar",
        "ASK", "FSK", "8PSK", "32-QAM"
    };
    for (const char* nome : modulacoes) {
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(gui->comboModulacao), nome);
    }
    gtk_combo_box_set_active(GTK_COMBO_BOX(gui->comboModulacao), 0);

    gui->comboEnquadramento = criarSelecao(caixa, "Enquadramento:");
    const char* enquadramentos[] = {
        "Contagem de caracteres", "Insercao de bytes",
        "Insercao de bits", "Entrelacamento de bits"
    };
    for (const char* nome : enquadramentos) {
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(gui->comboEnquadramento), nome);
    }
    gtk_combo_box_set_active(GTK_COMBO_BOX(gui->comboEnquadramento), 0);

    gui->comboControle = criarSelecao(caixa, "Controle de erros:");
    const char* controles[] = {
        "Nenhum", "CRC-32", "Hamming", "Paridade par", "Checksum", "Paridade por colunas"
    };
    for (const char* nome : controles) {
        gtk_combo_box_text_append_text(GTK_COMBO_BOX_TEXT(gui->comboControle), nome);
    }
    gtk_combo_box_set_active(GTK_COMBO_BOX(gui->comboControle), 0);

    gui->entradaMedia = criarCampo(caixa, "Media do ruido AWGN:");
    gtk_entry_set_text(GTK_ENTRY(gui->entradaMedia), "0");

    gui->entradaDesvio = criarCampo(caixa, "Desvio-padrao do ruido AWGN:");
    gtk_entry_set_text(GTK_ENTRY(gui->entradaDesvio), "0");

    // Construção do botão e rótulo de resultado
    GtkWidget* botao = gtk_button_new_with_label("Transmitir");
    gtk_box_pack_start(GTK_BOX(caixa), botao, FALSE, FALSE, 0);

    gui->resultado = gtk_label_new("Aguardando transmissao...");
    gtk_label_set_line_wrap(GTK_LABEL(gui->resultado), TRUE);
    gtk_box_pack_start(GTK_BOX(caixa), gui->resultado, FALSE, FALSE, 0);

    g_signal_connect(botao, "clicked", G_CALLBACK(aoClicarTransmitir), gui);

    // Áreas de desenho dos gráficos
    GtkWidget* tituloOriginal = gtk_label_new("Sinal modulado (antes do AWGN)");
    gtk_box_pack_start(GTK_BOX(caixa), tituloOriginal, FALSE, FALSE, 0);

    gui->graficoOriginal = gtk_drawing_area_new();
    gtk_widget_set_size_request(gui->graficoOriginal, -1, 130);
    gtk_box_pack_start(GTK_BOX(caixa), gui->graficoOriginal, FALSE, FALSE, 0);

    GtkWidget* tituloRecebido = gtk_label_new("Sinal recebido (depois do AWGN)");
    gtk_box_pack_start(GTK_BOX(caixa), tituloRecebido, FALSE, FALSE, 0);

    gui->graficoRecebido = gtk_drawing_area_new();
    gtk_widget_set_size_request(gui->graficoRecebido, -1, 130);
    gtk_box_pack_start(GTK_BOX(caixa), gui->graficoRecebido, FALSE, FALSE, 0);

    g_signal_connect(gui->graficoOriginal, "draw", G_CALLBACK(aoDesenharSinalOriginal), gui);
    g_signal_connect(gui->graficoRecebido, "draw", G_CALLBACK(aoDesenharSinalRecebido), gui);

    // Renderiza a janela
    gtk_widget_show_all(janela);
    gtk_main();

    delete gui;
}