#include <gtk/gtk.h>
#include "InterfaceGUI.hpp"

void iniciarInterfaceGrafica(int argc,char *argv[]){
    gtk_init(&argc,&argv);

    GtkWidget *janela = gtk_window_new(GTK_WINDOW_TOPLEVEL);

    gtk_window_set_title(GTK_WINDOW(janela),"Simulador de Redes - TR1");

    gtk_window_set_default_size(GTK_WINDOW(janela),900,650);

    gtk_window_set_position(GTK_WINDOW(janela),GTK_WIN_POS_CENTER);

    g_signal_connect(janela,"destroy",G_CALLBACK(gtk_main_quit),nullptr);

    GtkWidget *titulo = gtk_label_new("Simulador de Transmissao de Dados");

    gtk_container_add(GTK_CONTAINER(janela),titulo);

    gtk_widget_show_all(janela);

    gtk_main();

}