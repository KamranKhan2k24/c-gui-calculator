#include <gtk/gtk.h>
#include <stdlib.h>

GtkWidget *display;
double first_number = 0;
char operation = 0;

void button_clicked(GtkWidget *widget, gpointer data)
{
    const char *text = gtk_button_get_label(GTK_BUTTON(widget));
    const char *current = gtk_entry_get_text(GTK_ENTRY(display));

    if (g_strcmp0(text, "C") == 0) {
        gtk_entry_set_text(GTK_ENTRY(display), "");
        first_number = 0;
        operation = 0;
    }

    else if (g_strcmp0(text, "+") == 0 ||
             g_strcmp0(text, "-") == 0 ||
             g_strcmp0(text, "*") == 0 ||
             g_strcmp0(text, "/") == 0) {

        first_number = atof(current);
        operation = text[0];

        gtk_entry_set_text(GTK_ENTRY(display), "");
    }

    else if (g_strcmp0(text, "=") == 0) {

        double second_number = atof(current);
        double result = 0;

        switch (operation) {
            case '+':
                result = first_number + second_number;
                break;

            case '-':
                result = first_number - second_number;
                break;

            case '*':
                result = first_number * second_number;
                break;

            case '/':
                if (second_number != 0)
                    result = first_number / second_number;
                else {
                    gtk_entry_set_text(GTK_ENTRY(display), "Error");
                    return;
                }
                break;
        }

        char result_text[50];
        sprintf(result_text, "%g", result);

        gtk_entry_set_text(GTK_ENTRY(display), result_text);
    }

    else {
        char new_text[100];

        snprintf(new_text, sizeof(new_text), "%s%s", current, text);

        gtk_entry_set_text(GTK_ENTRY(display), new_text);
    }
}

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);

    GtkWidget *window;
    GtkWidget *grid;

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "C Calculator");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 400);

    g_signal_connect(window, "destroy",
                     G_CALLBACK(gtk_main_quit), NULL);

    grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(window), grid);

    display = gtk_entry_new();

    gtk_grid_attach(GTK_GRID(grid), display,
                    0, 0, 4, 1);

    const char *buttons[] = {
        "7", "8", "9", "/",
        "4", "5", "6", "*",
        "1", "2", "3", "-",
        "0", "C", "=", "+"
    };

    int index = 0;

    for (int row = 1; row <= 4; row++) {
        for (int col = 0; col < 4; col++) {

            GtkWidget *button =
                gtk_button_new_with_label(buttons[index]);

            gtk_widget_set_size_request(button, 70, 60);

            g_signal_connect(button, "clicked",
                             G_CALLBACK(button_clicked), NULL);

            gtk_grid_attach(GTK_GRID(grid), button,
                            col, row, 1, 1);

            index++;
        }
    }

    gtk_widget_show_all(window);

    gtk_main();

    return 0;
}