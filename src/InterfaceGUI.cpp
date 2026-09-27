
#include <gtk/gtk.h>
#include "InterfaceGUI.hpp"

#include "Transmissao.hpp"

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <exception>
#include <string>

#include "Aplicacao.hpp"

#include <sstream>
#include <vector>

#include <algorithm>

// Estrutura que guarda os componentes da interface.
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
};

// Executada quando o usuário clica em Transmitir.

static bool lerNumero(GtkWidget* entrada, double& valor) {
    const char* texto = gtk_entry_get_text(GTK_ENTRY(entrada));

    if (texto[0] == '\0') {
        return false;
    }

    char* fim = nullptr;
    errno = 0;

    valor = std::strtod(texto, &fim);

    return errno == 0 &&
           fim != texto &&
           *fim == '\0' &&
           std::isfinite(valor);
}

static std::string formatarBits(const std::vector<int>& bits) {
    std::ostringstream saida;

    for (std::size_t i = 0; i < bits.size(); ++i) {
        saida << bits[i];

        // Separa os bits em grupos de oito.
        if ((i + 1) % 8 == 0 && i + 1 < bits.size()) {
            saida << ' ';
        }
    }

    return saida.str();
}

static gboolean desenharSinal(
    GtkWidget* widget,
    cairo_t* cr,
    gpointer dados
) {
    auto* sinal =
        static_cast<std::vector<double>*>(dados);

    int largura = gtk_widget_get_allocated_width(widget);
    int altura = gtk_widget_get_allocated_height(widget);

    // Fundo branco.
    cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
    cairo_paint(cr);

    if (sinal->empty() || largura <= 0 || altura <= 0) {
        return FALSE;
    }

    const double margem = 15.0;
    const double centroY = altura / 2.0;
    const double escalaX =
        (largura - 2.0 * margem) /
        static_cast<double>(
            sinal->size() > 1 ? sinal->size() - 1 : 1
        );

    // Calcula a amplitude máxima para ajustar o gráfico.
    double amplitudeMaxima = 1.0;

    for (double amostra : *sinal) {
        amplitudeMaxima = std::max(
            amplitudeMaxima,
            std::abs(amostra)
        );
    }

    const double escalaY =
        (altura / 2.0 - margem) / amplitudeMaxima;

    // Linha horizontal indicando zero.
    cairo_set_source_rgb(cr, 0.75, 0.75, 0.75);
    cairo_set_line_width(cr, 1.0);

    cairo_move_to(cr, 0.0, centroY);
    cairo_line_to(cr, largura, centroY);
    cairo_stroke(cr);

    // Desenha o sinal.
    cairo_set_source_rgb(cr, 0.10, 0.40, 0.80);
    cairo_set_line_width(cr, 1.5);

    for (std::size_t i = 0; i < sinal->size(); ++i) {
        double x = margem + i * escalaX;
        double y = centroY - (*sinal)[i] * escalaY;

        if (i == 0) {
            cairo_move_to(cr, x, y);
        } else {
            cairo_line_to(cr, x, y);
        }
    }

    cairo_stroke(cr);

    return FALSE;
}

static void aoClicarTransmitir(GtkWidget*, gpointer dados) {
    auto* gui = static_cast<ComponentesGUI*>(dados);

    const char* texto = gtk_entry_get_text(
        GTK_ENTRY(gui->entradaMensagem)
    );

    if (texto[0] == '\0') {
        gtk_label_set_text(
            GTK_LABEL(gui->resultado),
            "Digite uma mensagem antes de transmitir."
        );
        return;
    }

    double media = 0.0;
    double desvio = 0.0;

    if (!lerNumero(gui->entradaMedia, media) ||
        !lerNumero(gui->entradaDesvio, desvio) ||
        desvio < 0.0) {

        gtk_label_set_text(
            GTK_LABEL(gui->resultado),
            "Informe valores numericos validos. "
            "O desvio-padrao nao pode ser negativo."
        );
        return;
    }

    int indiceModulacao = gtk_combo_box_get_active(
        GTK_COMBO_BOX(gui->comboModulacao)
    );

    int indiceEnquadramento = gtk_combo_box_get_active(
        GTK_COMBO_BOX(gui->comboEnquadramento)
    );

    int indiceControle = gtk_combo_box_get_active(
        GTK_COMBO_BOX(gui->comboControle)
    );

    const TipoModulacao modulacoes[] = {
        TipoModulacao::NRZ_POLAR,
        TipoModulacao::MANCHESTER,
        TipoModulacao::BIPOLAR,
        TipoModulacao::ASK,
        TipoModulacao::FSK,
        TipoModulacao::PSK8,
        TipoModulacao::QAM32
    };

    const TipoEnquadramento enquadramentos[] = {
        TipoEnquadramento::CONTAGEM,
        TipoEnquadramento::INSERCAO_BYTES,
        TipoEnquadramento::INSERCAO_BITS,
        TipoEnquadramento::ENTRELACAMENTO
    };

    const TipoControleErros controles[] = {
        TipoControleErros::NENHUM,
        TipoControleErros::CRC32,
        TipoControleErros::HAMMING,
        TipoControleErros::PARIDADE,
        TipoControleErros::CHECKSUM,
        TipoControleErros::PARIDADE_COLUNAS
    };

    if (indiceModulacao < 0 || indiceModulacao >= 7 ||
    indiceEnquadramento < 0 || indiceEnquadramento >= 4 ||
    indiceControle < 0 || indiceControle >= 6) {

        gtk_label_set_text(
            GTK_LABEL(gui->resultado),
            "Selecione todas as configuracoes."
        );
        return;
    }

    TipoModulacao modulacao = modulacoes[indiceModulacao];

    TipoEnquadramento enquadramento =
        enquadramentos[indiceEnquadramento];

    TipoControleErros controle = controles[indiceControle];

    // O Hamming 7/4 pode gerar uma quantidade de bits
    // que nao e multipla de oito.
    if ((controle == TipoControleErros::HAMMING ||
     controle == TipoControleErros::PARIDADE) &&
    enquadramento != TipoEnquadramento::INSERCAO_BITS) {

        gui->ultimaTransmissao.sinalOriginal.clear();
    gui->ultimaTransmissao.sinalRecebido.clear();

    gtk_widget_queue_draw(gui->graficoOriginal);
    gtk_widget_queue_draw(gui->graficoRecebido);

    gtk_label_set_text(
        GTK_LABEL(gui->resultado),
        "Selecione Insercao de bits para "
        "utilizar Hamming ou Paridade par."
    );

        return;
    }

    try {
        gui->ultimaTransmissao = transmitirComDetalhes(
            texto,
            enquadramento,
            controle,
            modulacao,
            media,
            desvio
        );

        std::string recebida =
            gui->ultimaTransmissao.mensagemRecebida;

        // Solicita que o GTK atualize os dois graficos.
        gtk_widget_queue_draw(gui->graficoOriginal);
        gtk_widget_queue_draw(gui->graficoRecebido);

        
        std::vector<int> bitsEnviados =
            textoParaBits(std::string(texto));

        std::vector<int> bitsRecebidos =
            textoParaBits(recebida);

        std::string resultado =
            "Mensagem enviada: " + std::string(texto) +
            "\nBits enviados: " + formatarBits(bitsEnviados) +
            "\n\nMensagem recebida: " + recebida +
            "\nBits recebidos: " + formatarBits(bitsRecebidos);

        if (recebida == texto) {
            resultado += "\nResultado: transmissao correta.";
        } else {
            resultado +=
                "\nResultado: mensagem recebida com erros.";
        }

        gtk_label_set_text(
            GTK_LABEL(gui->resultado),
            resultado.c_str()
        );

    
    }
    catch (const ErroTransmissao& erro) {

        // Limpa a mensagem recebida anteriormente.
        gui->ultimaTransmissao.mensagemRecebida.clear();

        // Guarda os sinais da tentativa que falhou.
        gui->ultimaTransmissao.sinalOriginal =
            erro.sinalOriginal;

        gui->ultimaTransmissao.sinalRecebido =
            erro.sinalRecebido;

        // Atualiza os dois graficos.
        gtk_widget_queue_draw(gui->graficoOriginal);
        gtk_widget_queue_draw(gui->graficoRecebido);

        // Mostra o motivo da rejeicao.
        std::string resultado =
            "Transmissao rejeitada: " +
            std::string(erro.what());

        gtk_label_set_text(
            GTK_LABEL(gui->resultado),
            resultado.c_str()
        );
    }
    catch (const std::exception& erro) {

        // Trata erros que nao possuem sinais disponiveis.
        std::string resultado =
            "Erro na transmissao: " +
            std::string(erro.what());

        gtk_label_set_text(
            GTK_LABEL(gui->resultado),
            resultado.c_str()
        );
    }
}


// Cria um campo com seu respectivo rótulo.
static GtkWidget* criarCampo(GtkWidget* caixa,
                             const char* titulo) {
    GtkWidget* rotulo = gtk_label_new(titulo);

    gtk_widget_set_halign(rotulo, GTK_ALIGN_START);

    gtk_box_pack_start(
        GTK_BOX(caixa), rotulo, FALSE, FALSE, 0
    );

    GtkWidget* entrada = gtk_entry_new();

    gtk_box_pack_start(
        GTK_BOX(caixa), entrada, FALSE, FALSE, 0
    );

    return entrada;
}

// Cria uma caixa de seleção.
static GtkWidget* criarSelecao(GtkWidget* caixa,
                               const char* titulo) {
    GtkWidget* rotulo = gtk_label_new(titulo);

    gtk_widget_set_halign(rotulo, GTK_ALIGN_START);

    gtk_box_pack_start(
        GTK_BOX(caixa), rotulo, FALSE, FALSE, 0
    );

    GtkWidget* combo = gtk_combo_box_text_new();

    gtk_box_pack_start(
        GTK_BOX(caixa), combo, FALSE, FALSE, 0
    );

    return combo;
}

void iniciarInterfaceGrafica(int argc, char* argv[]) {
    gtk_init(&argc, &argv);

    GtkWidget* janela = gtk_window_new(
        GTK_WINDOW_TOPLEVEL
    );

    gtk_window_set_title(
        GTK_WINDOW(janela),
        "Simulador de Redes - TR1"
    );

    gtk_window_set_default_size(
        GTK_WINDOW(janela), 800, 650
    );

    g_signal_connect(
        janela,
        "destroy",
        G_CALLBACK(gtk_main_quit),
        nullptr
    );

    // Caixa principal da janela.
    GtkWidget* caixa = gtk_box_new(
        GTK_ORIENTATION_VERTICAL, 12
    );

    gtk_container_set_border_width(
        GTK_CONTAINER(caixa), 24
    );

   GtkWidget* rolagem = gtk_scrolled_window_new(
    nullptr, nullptr
    );

    gtk_container_add(
        GTK_CONTAINER(janela), rolagem
    );

    gtk_container_add(
        GTK_CONTAINER(rolagem), caixa
    );

    GtkWidget* titulo = gtk_label_new(
        "Simulador de Transmissao de Dados"
    );

    gtk_box_pack_start(
        GTK_BOX(caixa), titulo, FALSE, FALSE, 0
    );

    auto* gui = new ComponentesGUI{};

    // Mensagem.
    gui->entradaMensagem = criarCampo(
        caixa, "Mensagem a transmitir:"
    );

    // Modulação.
    gui->comboModulacao = criarSelecao(
        caixa, "Modulacao:"
    );

    const char* modulacoes[] = {
        "NRZ-Polar",
        "Manchester",
        "Bipolar",
        "ASK",
        "FSK",
        "8PSK",
        "32-QAM"
    };

    for (const char* nome : modulacoes) {
        gtk_combo_box_text_append_text(
            GTK_COMBO_BOX_TEXT(gui->comboModulacao),
            nome
        );
    }

    gtk_combo_box_set_active(
        GTK_COMBO_BOX(gui->comboModulacao), 0
    );

    // Enquadramento.
    gui->comboEnquadramento = criarSelecao(
        caixa, "Enquadramento:"
    );

    const char* enquadramentos[] = {
        "Contagem de caracteres",
        "Insercao de bytes",
        "Insercao de bits",
        "Entrelacamento de bits"
    };

    for (const char* nome : enquadramentos) {
        gtk_combo_box_text_append_text(
            GTK_COMBO_BOX_TEXT(gui->comboEnquadramento),
            nome
        );
    }

    gtk_combo_box_set_active(
        GTK_COMBO_BOX(gui->comboEnquadramento), 0
    );

    // Controle de erros.
    gui->comboControle = criarSelecao(
        caixa, "Controle de erros:"
    );

    const char* controles[] = {
        "Nenhum",
        "CRC-32",
        "Hamming",
        "Paridade par",
        "Checksum",
        "Paridade por colunas"
    };

    for (const char* nome : controles) {
        gtk_combo_box_text_append_text(
            GTK_COMBO_BOX_TEXT(gui->comboControle),
            nome
        );
    }

    gtk_combo_box_set_active(
        GTK_COMBO_BOX(gui->comboControle), 0
    );

    // Parâmetros do ruído AWGN.
    gui->entradaMedia = criarCampo(
        caixa, "Media do ruido AWGN:"
    );

    gtk_entry_set_text(
        GTK_ENTRY(gui->entradaMedia), "0"
    );

    gui->entradaDesvio = criarCampo(
        caixa, "Desvio-padrao do ruido AWGN:"
    );

    gtk_entry_set_text(
        GTK_ENTRY(gui->entradaDesvio), "0"
    );

    // Botão de transmissão.
    GtkWidget* botao = gtk_button_new_with_label(
        "Transmitir"
    );

    gtk_box_pack_start(
        GTK_BOX(caixa), botao, FALSE, FALSE, 0
    );

    // Resultado.
    gui->resultado = gtk_label_new(
        "Aguardando transmissao..."
    );

    gtk_label_set_line_wrap(
        GTK_LABEL(gui->resultado), TRUE
    );

    gtk_box_pack_start(
        GTK_BOX(caixa),
        gui->resultado,
        FALSE,
        FALSE,
        0
    );

    g_signal_connect(
        botao,
        "clicked",
        G_CALLBACK(aoClicarTransmitir),
        gui
    );


    // Titulo do primeiro grafico.
    GtkWidget* tituloOriginal = gtk_label_new(
        "Sinal modulado (antes do AWGN)"
    );

    gtk_box_pack_start(
        GTK_BOX(caixa),
        tituloOriginal,
        FALSE,
        FALSE,
        0
    );

    // Area do sinal original.
    gui->graficoOriginal = gtk_drawing_area_new();

    gtk_widget_set_size_request(
        gui->graficoOriginal, -1, 130
    );

    gtk_box_pack_start(
        GTK_BOX(caixa),
        gui->graficoOriginal,
        FALSE,
        FALSE,
        0
    );

    // Titulo do segundo grafico.
    GtkWidget* tituloRecebido = gtk_label_new(
        "Sinal recebido (depois do AWGN)"
    );

    gtk_box_pack_start(
        GTK_BOX(caixa),
        tituloRecebido,
        FALSE,
        FALSE,
        0
    );

    // Area do sinal recebido.
    gui->graficoRecebido = gtk_drawing_area_new();

    gtk_widget_set_size_request(
        gui->graficoRecebido, -1, 130
    );

    gtk_box_pack_start(
        GTK_BOX(caixa),
        gui->graficoRecebido,
        FALSE,
        FALSE,
        0
    );

    // Associa os vetores aos respectivos graficos.
    g_signal_connect(
        gui->graficoOriginal,
        "draw",
        G_CALLBACK(desenharSinal),
        &gui->ultimaTransmissao.sinalOriginal
    );

    g_signal_connect(
        gui->graficoRecebido,
        "draw",
        G_CALLBACK(desenharSinal),
        &gui->ultimaTransmissao.sinalRecebido
    );

    gtk_widget_show_all(janela);

    gtk_main();

    delete gui;
}