#include <gtk/gtk.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

GtkWidget *display;
GtkWidget *history_view;

double first_number = 0;
char operation = 0;
int new_input = 1;

/* ---------------- Display Functions ---------------- */

void set_display(double value)
{
    char text[100];
    snprintf(text, sizeof(text), "%.12g", value);
    gtk_entry_set_text(GTK_ENTRY(display), text);
}

double get_display_value()
{
    return atof(gtk_entry_get_text(GTK_ENTRY(display)));
}

/* ---------------- History ---------------- */

void add_history(const char *text)
{
    GtkTextBuffer *buffer =
        gtk_text_view_get_buffer(GTK_TEXT_VIEW(history_view));

    GtkTextIter end;
    gtk_text_buffer_get_end_iter(buffer, &end);

    gtk_text_buffer_insert(buffer, &end, text, -1);
    gtk_text_buffer_insert(buffer, &end, "\n", -1);
}

/* ---------------- Button Handler ---------------- */

void button_clicked(GtkWidget *widget, gpointer data)
{
    const char *button =
        gtk_button_get_label(GTK_BUTTON(widget));

    const char *current =
        gtk_entry_get_text(GTK_ENTRY(display));

    /* Clear */
    if (strcmp(button, "AC") == 0)
    {
        gtk_entry_set_text(GTK_ENTRY(display), "0");
        first_number = 0;
        operation = 0;
        new_input = 1;
        return;
    }

    /* Backspace */
    if (strcmp(button, "⌫") == 0)
    {
        int length = strlen(current);

        if (length > 1)
        {
            char temp[100];
            strcpy(temp, current);
            temp[length - 1] = '\0';

            gtk_entry_set_text(GTK_ENTRY(display), temp);
        }
        else
        {
            gtk_entry_set_text(GTK_ENTRY(display), "0");
        }

        return;
    }

    /* Change sign */
    if (strcmp(button, "+/-") == 0)
    {
        double value = get_display_value();
        set_display(-value);
        return;
    }

    /* Percentage */
    if (strcmp(button, "%") == 0)
    {
        double value = get_display_value();
        set_display(value / 100);
        return;
    }

    /* Square root */
    if (strcmp(button, "√") == 0)
    {
        double value = get_display_value();

        if (value < 0)
        {
            gtk_entry_set_text(GTK_ENTRY(display), "Error");
            return;
        }

        double result = sqrt(value);

        char history[200];
        snprintf(history, sizeof(history),
                 "√%.12g = %.12g", value, result);

        add_history(history);
        set_display(result);
        new_input = 1;

        return;
    }

    /* Square */
    if (strcmp(button, "x²") == 0)
    {
        double value = get_display_value();
        double result = value * value;

        char history[200];
        snprintf(history, sizeof(history),
                 "%.12g² = %.12g", value, result);

        add_history(history);
        set_display(result);
        new_input = 1;

        return;
    }

    /* Power */
    if (strcmp(button, "xʸ") == 0)
    {
        first_number = get_display_value();
        operation = '^';
        new_input = 1;

        return;
    }

    /* Operators */
    if (strcmp(button, "+") == 0 ||
        strcmp(button, "−") == 0 ||
        strcmp(button, "×") == 0 ||
        strcmp(button, "÷") == 0)
    {
        first_number = get_display_value();

        if (strcmp(button, "+") == 0)
            operation = '+';
        else if (strcmp(button, "−") == 0)
            operation = '-';
        else if (strcmp(button, "×") == 0)
            operation = '*';
        else if (strcmp(button, "÷") == 0)
            operation = '/';

        new_input = 1;
        return;
    }

    /* Equals */
    if (strcmp(button, "=") == 0)
    {
        double second_number = get_display_value();
        double result = 0;

        if (operation == '/' && second_number == 0)
        {
            gtk_entry_set_text(GTK_ENTRY(display), "Error");
            return;
        }

        switch (operation)
        {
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
                result = first_number / second_number;
                break;

            case '^':
                result = pow(first_number, second_number);
                break;

            default:
                return;
        }

        char history[200];

        snprintf(history, sizeof(history),
                 "%.12g %c %.12g = %.12g",
                 first_number,
                 operation,
                 second_number,
                 result);

        add_history(history);

        set_display(result);

        first_number = result;
        operation = 0;
        new_input = 1;

        return;
    }

    /* Decimal point */
    if (strcmp(button, ".") == 0)
    {
        if (new_input)
        {
            gtk_entry_set_text(GTK_ENTRY(display), "0.");
            new_input = 0;
            return;
        }

        if (!strchr(current, '.'))
        {
            char temp[100];

            snprintf(temp, sizeof(temp), "%s.", current);

            gtk_entry_set_text(GTK_ENTRY(display), temp);
        }

        return;
    }

    /* Number buttons */
    if (new_input)
    {
        gtk_entry_set_text(GTK_ENTRY(display), button);
        new_input = 0;
    }
    else
    {
        char temp[100];

        snprintf(temp, sizeof(temp), "%s%s", current, button);

        gtk_entry_set_text(GTK_ENTRY(display), temp);
    }
}

/* ---------------- Clear History ---------------- */

void clear_history(GtkWidget *widget, gpointer data)
{
    GtkTextBuffer *buffer =
        gtk_text_view_get_buffer(GTK_TEXT_VIEW(history_view));

    gtk_text_buffer_set_text(buffer, "", -1);
}

/* ---------------- Main ---------------- */

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);

    /* Main Window */
    GtkWidget *window =
        gtk_window_new(GTK_WINDOW_TOPLEVEL);

    gtk_window_set_title(
        GTK_WINDOW(window),
        "C GUI Calculator");

    gtk_window_set_default_size(
        GTK_WINDOW(window),
        420,
        650);

    gtk_window_set_resizable(
        GTK_WINDOW(window),
        FALSE);

    g_signal_connect(
        window,
        "destroy",
        G_CALLBACK(gtk_main_quit),
        NULL);

    /* Main container */
    GtkWidget *main_box =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);

    gtk_container_set_border_width(
        GTK_CONTAINER(main_box),
        15);

    gtk_container_add(
        GTK_CONTAINER(window),
        main_box);

    /* Title */
    GtkWidget *title =
        gtk_label_new("C GUI CALCULATOR");

    gtk_box_pack_start(
        GTK_BOX(main_box),
        title,
        FALSE,
        FALSE,
        5);

    /* Display */
    display = gtk_entry_new();

    gtk_entry_set_text(
        GTK_ENTRY(display),
        "0");

    gtk_entry_set_alignment(
        GTK_ENTRY(display),
        1.0);

    gtk_widget_set_size_request(
        display,
        -1,
        60);

    gtk_box_pack_start(
        GTK_BOX(main_box),
        display,
        FALSE,
        FALSE,
        5);

    /* Calculator grid */
    GtkWidget *grid =
        gtk_grid_new();

    gtk_grid_set_row_spacing(
        GTK_GRID(grid),
        5);

    gtk_grid_set_column_spacing(
        GTK_GRID(grid),
        5);

    gtk_box_pack_start(
        GTK_BOX(main_box),
        grid,
        FALSE,
        FALSE,
        5);

    const char *buttons[] =
    {
        "AC", "⌫", "%", "÷",
        "7", "8", "9", "×",
        "4", "5", "6", "−",
        "1", "2", "3", "+",
        "+/-", "0", ".", "=",
        "√", "x²", "xʸ"
    };

    int count = sizeof(buttons) / sizeof(buttons[0]);

    for (int i = 0; i < count; i++)
    {
        GtkWidget *button =
            gtk_button_new_with_label(buttons[i]);

        gtk_widget_set_size_request(
            button,
            90,
            55);

        g_signal_connect(
            button,
            "clicked",
            G_CALLBACK(button_clicked),
            NULL);

        int row = i / 4;
        int col = i % 4;

        gtk_grid_attach(
            GTK_GRID(grid),
            button,
            col,
            row,
            1,
            1);
    }

    /* History title */
    GtkWidget *history_label =
        gtk_label_new("Calculation History");

    gtk_box_pack_start(
        GTK_BOX(main_box),
        history_label,
        FALSE,
        FALSE,
        5);

    /* History */
    history_view =
        gtk_text_view_new();

    gtk_text_view_set_editable(
        GTK_TEXT_VIEW(history_view),
        FALSE);

    gtk_widget_set_size_request(
        history_view,
        -1,
        120);

    gtk_box_pack_start(
        GTK_BOX(main_box),
        history_view,
        TRUE,
        TRUE,
        5);

    /* Clear history */
    GtkWidget *clear_button =
        gtk_button_new_with_label(
            "Clear History");

    g_signal_connect(
        clear_button,
        "clicked",
        G_CALLBACK(clear_history),
        NULL);

    gtk_box_pack_start(
        GTK_BOX(main_box),
        clear_button,
        FALSE,
        FALSE,
        5);

    /* Show window */
    gtk_widget_show_all(window);

    gtk_main();

    return 0;
}