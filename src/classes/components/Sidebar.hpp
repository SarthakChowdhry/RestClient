
#include <adwaita.h>
#include <gtk/gtk.h>
#include <gtkmm/box.h>
#include <gtkmm/enums.h>
#include <gtkmm/expander.h>
#include <gtkmm/label.h>
#include <gtkmm/listbox.h>
#include <gtkmm/object.h>
#include <gtkmm/widget.h>
#include <string>

enum class Methods { GET, POST, PUT, DELETE, PATCH };

constexpr std::string method_to_string(Methods method) {
  switch (method) {
  case Methods::GET:
    return "GET";
  case Methods::POST:
    return "POST";
  case Methods::PATCH:
    return "PATCH";
  case Methods::PUT:
    return "PUT";
  case Methods::DELETE:
    return "DELETE";
  };
  return "Invalid method";
}

class Sidebar : public Gtk::Box {
  GtkWidget *get_item(std::string text, Methods method) {
    auto *container = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 8);
    auto *method_label = gtk_label_new(method_to_string(method).c_str());
    auto *text_label = gtk_label_new(text.c_str());

    gtk_widget_add_css_class(method_label, method_to_string(method).c_str());
    gtk_widget_add_css_class(method_label, "method_label");
    gtk_widget_add_css_class(container, "expander_class");

    gtk_box_append(GTK_BOX(container), method_label);
    gtk_box_append(GTK_BOX(container), text_label);

    return container;
  }

public:
  Sidebar() : Gtk::Box(Gtk::Orientation::VERTICAL) {
    auto requests = ADW_EXPANDER_ROW(adw_expander_row_new());
    auto req = GTK_WIDGET(requests);

    adw_preferences_row_set_title(ADW_PREFERENCES_ROW(requests), "Requests");

    auto get = this->get_item("/users", Methods::GET);
    auto post = this->get_item("/users", Methods::POST);

    adw_expander_row_add_row(requests, get);
    adw_expander_row_add_row(requests, post);

    adw_expander_row_set_expanded(requests, TRUE);
    gtk_widget_add_css_class(req, "requests");

    add_css_class("sidebar");
    append(*Gtk::manage(Glib::wrap(GTK_WIDGET(requests))));
  };
};
