#include "window.hpp"
#include <gtk/gtk.h>
#include <gtkmm/application.h>
#include <gtkmm/applicationwindow.h>
#include <gtkmm/builder.h>
#include <gtkmm/cssprovider.h>
#include <gtkmm/widget.h>
#include <gtkmm/window.h>
#include <memory>

#include <adwaita.h>

int main(int argc, char *argv[]) {
  auto app = Gtk::Application::create("com.sarthak");
  auto css = Gtk::CssProvider::create();
  css->load_from_path("./src/styles/main.css");

  app->signal_activate().connect([app, css]() {
    adw_init();
    gtk_init();
    auto windowController = std::make_unique<MainWindowController>(app);

    auto window = windowController->window();
    Gtk::StyleProvider::add_provider_for_display(
        window->get_display(), css, GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
    app->add_window(*window);
    window->present();
  });
  return app->run(argc, argv);
}
