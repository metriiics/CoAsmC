#include <gtk/gtk.h>
#include <stdlib.h>
#include <string.h>

extern int binary_search_asm(int *arr, int size, int key);

struct Widgets {
    GtkWidget *entry_arr;
    GtkWidget *entry_key;
    GtkWidget *label_result;
};

static int parse_array(const char *input, int *arr, int max_len) {
    int count = 0;
    const char *p = input;
    char *endptr;
    while (*p != '\0' && count < max_len) {
        long val = strtol(p, &endptr, 10);
        if (p == endptr) break;
        arr[count++] = (int)val;
        p = endptr;
        while (*p == ' ') p++;
    }
    return count;
}

static void on_search_clicked(GtkButton *button, gpointer user_data) {
    struct Widgets *widgets = (struct Widgets *)user_data;

    GtkEntry *entry_arr = GTK_ENTRY(widgets->entry_arr);
    GtkEntry *entry_key = GTK_ENTRY(widgets->entry_key);
    GtkLabel *label_result = GTK_LABEL(widgets->label_result);

    const char *arr_text = gtk_editable_get_text(GTK_EDITABLE(entry_arr));
    const char *key_text = gtk_editable_get_text(GTK_EDITABLE(entry_key));

    int arr[100];
    int size = parse_array(arr_text, arr, 100);
    if (size == 0) {
        gtk_label_set_text(label_result, "Array empty or format is incorrect");
        return;
    }

    char *endptr;
    int key = (int)strtol(key_text, &endptr, 10);
    if (key_text == endptr) {
        gtk_label_set_text(label_result, "Wrong number for search");
        return;
    }

    int idx = binary_search_asm(arr, size, key);

    if (idx == -1) {
        gtk_label_set_text(label_result, "Element not found");
    } else {
        char buf[128];
        snprintf(buf, sizeof(buf), "Item found on index: %d", idx);
        gtk_label_set_text(label_result, buf);
    }
}

static void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "Binary Search on ASM and GTK4");
    gtk_window_set_default_size(GTK_WINDOW(window), 400, 200);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    gtk_window_set_child(GTK_WINDOW(window), vbox);

    GtkWidget *entry_arr = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_arr), "Input sort array, example: 1 3 5 7 9");
    gtk_box_append(GTK_BOX(vbox), entry_arr);

    GtkWidget *entry_key = gtk_entry_new();
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry_key), "Input target");
    gtk_box_append(GTK_BOX(vbox), entry_key);

    GtkWidget *button = gtk_button_new_with_label("Search");
    gtk_box_append(GTK_BOX(vbox), button);

    GtkWidget *label_result = gtk_label_new("");
    gtk_box_append(GTK_BOX(vbox), label_result);

    struct Widgets *widgets = g_malloc(sizeof(struct Widgets));
    widgets->entry_arr = entry_arr;
    widgets->entry_key = entry_key;
    widgets->label_result = label_result;

    g_signal_connect(button, "clicked", G_CALLBACK(on_search_clicked), widgets);

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[]) {
    GtkApplication *app = gtk_application_new("org.example.binsearch", 0);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}
