#include <gtk/gtk.h>
#include "../../solver/include/solver.h"
#include "../../pretraitement/image_processing.h"
#include "../../grid_processing/grid_processing.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <linux/limits.h>

GdkPixbuf *original_pixbuf = NULL;
GtkWidget *global_drawing_area = NULL; // Global reference to the drawing area


void launch_pretraitment(const char* filepath) {
    char *arguments[4];
    arguments[0] = "gn";
    arguments[1] = (char*)filepath;
    arguments[2] = "0";
    arguments[3] = NULL;
    pmain(3, arguments);
}


gboolean on_draw_event(GtkWidget *widget, cairo_t *cr, gpointer data) {
    if (!original_pixbuf)
        return FALSE;

    GtkAllocation allocation;
    gtk_widget_get_allocation(widget, &allocation);

    int widget_width = allocation.width;
    int widget_height = allocation.height;
    int img_width = gdk_pixbuf_get_width(original_pixbuf);
    int img_height = gdk_pixbuf_get_height(original_pixbuf);

    double scale = MIN((double)widget_width / img_width, (double)widget_height / img_height);
    int new_width = (int)(img_width * scale);
    int new_height = (int)(img_height * scale);

    GdkPixbuf *scaled_pixbuf = gdk_pixbuf_scale_simple(original_pixbuf, new_width, new_height, GDK_INTERP_BILINEAR);
    int x_offset = (widget_width - new_width) / 2;
    int y_offset = (widget_height - new_height) / 2;

    gdk_cairo_set_source_pixbuf(cr, scaled_pixbuf, x_offset, y_offset);
    cairo_paint(cr);

    g_object_unref(scaled_pixbuf);
    return FALSE;
}


void apply_css(GtkWidget *widget, const char *css_data) {
    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, css_data, -1, NULL);
    GtkStyleContext *context = gtk_widget_get_style_context(widget);
    gtk_style_context_add_provider(context, GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);
    g_object_unref(provider);
}


char* on_file_chosen(GtkWidget *widget) {
    GtkFileChooser *chooser = GTK_FILE_CHOOSER(widget);
    char *filename = gtk_file_chooser_get_filename(chooser);
    if (!filename) {
        g_print("No file selected.\n");
        return NULL;
    }

    const char *image_extensions[] = {".jpg", ".jpeg", ".png", ".bmp", ".gif", NULL};
    gboolean is_image = FALSE;
    for (const char **ext = image_extensions; *ext; ++ext) {
        if (g_str_has_suffix(filename, *ext)) {
            is_image = TRUE;
            break;
        }
    }

    if (!is_image) {
        g_print("Not a valid image file.\n");
        g_free(filename);
        return NULL;
    }

    char* file_to_return = g_strdup(filename);
    g_free(filename);
    return file_to_return;
}


void open_file_chooser(GtkWidget *button, gpointer dataStruct) {
    GtkWidget *dialog;
    GtkWidget **data_array = (GtkWidget **)dataStruct;
    GtkWidget *window = data_array[0];
    GtkWidget *drawing_area = data_array[1];
    GtkWidget *logLabel = data_array[2];

    dialog = gtk_file_chooser_dialog_new(
        "Choose your image",
        GTK_WINDOW(window),
        GTK_FILE_CHOOSER_ACTION_OPEN,
        "Cancel", GTK_RESPONSE_CANCEL,
        "Open", GTK_RESPONSE_ACCEPT,
        NULL
    );

    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        char *filepath = on_file_chosen(dialog);
        gtk_widget_destroy(dialog);

        if (!filepath) {
            gtk_label_set_text(GTK_LABEL(logLabel), "No valid file selected.");
            return;
        }


        gtk_label_set_text(GTK_LABEL(logLabel), "Running pre-treatment...");
        launch_pretraitment(filepath);

        // Check if BnW.png was created
        if (!g_file_test("BnW.png", G_FILE_TEST_EXISTS)) {
            gtk_label_set_text(GTK_LABEL(logLabel), "Pre-treatment failed (BnW.png not found).");
            g_free(filepath);
            return;
        }


        (void)system("mkdir -p letters");
        (void)system("mkdir -p words");


        gtk_label_set_text(GTK_LABEL(logLabel), "Running compute...");
        char *args[3];
        args[0] = "compute";
        args[1] = "BnW.png";
        args[2] = NULL;
        int ret = compute(2, args);
        if (ret != EXIT_SUCCESS) {
            gtk_label_set_text(GTK_LABEL(logLabel), "Compute failed.");
            g_free(filepath);
            return;
        }


        if (!g_file_test("solved.png", G_FILE_TEST_EXISTS)) {
            gtk_label_set_text(GTK_LABEL(logLabel), "No solved image found.");
            g_free(filepath);
            return;
        }

        // Load solved.png
        if (original_pixbuf) {
            g_object_unref(original_pixbuf);
            original_pixbuf = NULL;
        }

        original_pixbuf = gdk_pixbuf_new_from_file("solved.png", NULL);
        if (!original_pixbuf) {
            gtk_label_set_text(GTK_LABEL(logLabel), "Failed to load solved.png");
            g_free(filepath);
            return;
        }

        // Update UI
        gtk_widget_queue_draw(drawing_area);
        gtk_label_set_text(GTK_LABEL(logLabel), "Pre-treatment & Solve done!");
        g_free(filepath);
    } else {
        gtk_widget_destroy(dialog);
    }
}

void on_window_close(GtkWidget *widget, gpointer data) {
    gtk_main_quit();
}

int main(int argc, char** argv) {
    gtk_init(&argc, &argv);

    GtkWidget *window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_default_size(GTK_WINDOW(window), 800, 600);
    gtk_window_set_title(GTK_WINDOW(window), "Projet OCR");
    g_signal_connect(G_OBJECT(window), "destroy", G_CALLBACK(on_window_close), NULL);

    GtkWidget* title = gtk_label_new("Bienvenue sur le projet OCR !");
    gtk_widget_set_halign(title, GTK_ALIGN_START);
    gtk_widget_set_valign(title, GTK_ALIGN_START);
    gtk_label_set_use_markup(GTK_LABEL(title), TRUE);
    apply_css(title, "label { font: 18px 'Courier New'; color: green; border: 1px solid black; padding: 5px; background-color: white; }");

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
    gtk_container_add(GTK_CONTAINER(window), vbox);
    gtk_box_pack_start(GTK_BOX(vbox), title, FALSE, FALSE, 0);

    GtkWidget* resultLabel = gtk_label_new("");
    gtk_box_pack_start(GTK_BOX(vbox), resultLabel, FALSE, FALSE, 0);
    apply_css(resultLabel, "label { font: 18px 'Impact'; color: purple; margin: 5px; font-weight: bold; }");


    original_pixbuf = gdk_pixbuf_new_from_file("files/abeille_cool.png", NULL);

    GtkWidget *drawing_area = gtk_drawing_area_new();
    global_drawing_area = drawing_area; 
    gtk_widget_set_size_request(drawing_area, 200, 200);
    g_signal_connect(G_OBJECT(drawing_area), "draw", G_CALLBACK(on_draw_event), NULL);
    gtk_box_pack_start(GTK_BOX(vbox), drawing_area, TRUE, TRUE, 0);
    apply_css(drawing_area, "drawingarea { margin: 25px; }");

    GtkWidget* logLabel = gtk_label_new("");
    gtk_box_pack_end(GTK_BOX(vbox), logLabel, FALSE, FALSE, 0);
    apply_css(logLabel, "label { font: 12px 'Courier New'; color: blue; font-weight: bold; }");


    GtkWidget *openBtn = gtk_button_new_with_label("OPEN NEW GAME");
    gtk_widget_set_size_request(openBtn, 10, 20);
    apply_css(openBtn, "button { font: 15px 'Courier New'; font-weight: bold; border: solid 1px black; box-shadow: 0px 3px 22px -20px rgba(0,0,0,0.75); background: linear-gradient(0deg, rgba(229,251,255,1) 0%, rgba(169,187,250,1) 51%, rgba(229,251,255,1) 100%); }");


    gtk_box_pack_start(GTK_BOX(vbox), openBtn, FALSE, FALSE, 0);

    GtkWidget *data_array[3] = { window, drawing_area, logLabel };
    g_signal_connect(openBtn, "clicked", G_CALLBACK(open_file_chooser), data_array);

    GtkWidget *errorLabel = gtk_label_new("");
    gtk_box_pack_end(GTK_BOX(vbox), errorLabel, FALSE, FALSE, 0);
    apply_css(errorLabel, "label { font: 10px 'Courier New'; color: red; font-weight: bold; }");

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
