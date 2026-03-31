#ifndef WINDOW_H
#define WINDOW_H

#include <gtk/gtk.h>
#include "../../solver/include/solver.h"
#include "../../pretraitement/image_processing.h"
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <linux/limits.h>
#include <glib.h>
#include <pthread.h>

typedef struct {
    char *filepath;
    GtkWidget *logLabel;
} ThreadData;


typedef struct {
  GtkWidget *image;
  GtkWidget *window;
  char* filepath;
  GtkWidget* logLabel;
} CallbackOpenData;


void on_save_file_clicked(GtkWidget *widget, gpointer window);

// Function Prototypes

/**
 * Starts the GTK application and creates the main window.
 *
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return Status code of the application.
 */
int window(int argc, char **argv);

/**
 * Applies CSS styling to a GTK widget.
 *
 * @param widget The GTK widget to style.
 * @param css_data The CSS data string to apply.
 */
void apply_css(GtkWidget *widget, const char *css_data);

/**
 * Updates the log message on the UI.
 *
 * @param user_data Pointer to the log label widget.
 * @return FALSE to remove the callback from the event loop.
 */
static gboolean update_log_message(gpointer user_data);

/**
 * Removes temporary pre-treatment files created during processing.
 */
void remove_tmp_pretaitement_files();

/**
 * Performs background processing tasks in a separate thread.
 *
 * @param data Pointer to the thread data structure.
 * @return NULL upon completion.
 */
void *background_processing(void *data);

/**
 * Launches the image pre-treatment process.
 *
 * @param filepath Path to the file to process.
 */
void launch_pretraitment(char *filepath);

/**
 * Opens a file chooser dialog and processes the selected file.
 *
 * @param button The GTK button that triggered the event.
 * @param dataStruct Pointer to the CallbackOpenData structure.
 */
void open_file_chooser(GtkWidget *button, gpointer dataStruct);

/**
 * Handles the window close event.
 *
 * @param widget The GTK window widget.
 * @param event The GDK event.
 * @param data Pointer to user data.
 * @return TRUE to stop further event propagation.
 */
gboolean on_window_close(GtkWidget *widget, GdkEvent *event, gpointer data);

/**
 * Called when a file is selected from the file chooser.
 *
 * @param widget The file chooser widget.
 * @param data Pointer to the drawing area.
 * @return The selected file's path.
 */
char *on_file_chosen(GtkWidget *widget, gpointer data);

/**
 * Draws the image onto the GTK drawing area.
 *
 * @param widget The GTK drawing area widget.
 * @param cr Cairo context for drawing.
 * @param data Pointer to user data.
 * @return FALSE to indicate that the drawing was handled.
 */
gboolean on_draw_event(GtkWidget *widget, cairo_t *cr, gpointer data);

/**
 * Displays the GTK window and starts the main loop.
 *
 * @param window The GTK window to show.
 */
void show(GtkWidget *window);

#endif // WINDOW_H
