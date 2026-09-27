
#include <gtk/gtk.h>
#include "InterfaceGUI.hpp"

// Estrutura que guarda os componentes da interface.
struct ComponentesGUI {
    GtkWidget* entradaMensagem;
    GtkWidget* comboModulacao;
    GtkWidget* comboEnquadramento;
    GtkWidget* comboControle;
    GtkWidget* entradaMedia;
    GtkWidget* entradaDesvio;
    GtkWidget* resultado;
};

// Executada quando o usuário clica em Transmitir.
static void aoClicarTransmitir(GtkWidget*,
                              gpointer dados) {
    auto* gui = static_cast<ComponentesGUI*>(dados);

    const char* mensagem = gtk_entry_get_text(
        GTK_ENTRY(gui->entradaMensagem)
    );

    if (mensagem[0] == '\0') {
        gtk_label_set_text(
            GTK_LABEL(gui->resultado),
            "Digite uma mensagem antes de transmitir."
        );
        return;
    }

    gtk_label_set_text(
        GTK_LABEL(gui->resultado),
        "Configuracao recebida. A transmissao sera "
        "integrada na proxima etapa."
    );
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

    gtk_container_add(
        GTK_CONTAINER(janela), caixa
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
        "Insercao de bits"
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
        "Hamming"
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

    gtk_widget_show_all(janela);

    gtk_main();

    delete gui;
}