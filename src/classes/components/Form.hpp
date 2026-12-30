#include "../RequestClient.hpp"
#include "../types/context.hpp"
#include <adwaita.h>
#include <gio/gio.h>
#include <glib-object.h>
#include <glib.h>
#include <gtk/gtk.h>
#include <gtkmm/box.h>
#include <gtkmm/button.h>
#include <gtkmm/enums.h>
#include <gtkmm/label.h>
#include <gtkmm/object.h>
#include <gtkmm/widget.h>
#include <string>

class Form : public Gtk::Box {
  Gtk::Widget *entry;
  Gtk::Button *button_entity;
  AdwEntryRow *entry_row;
  Gtk::Widget *combo_entry;
  Gtk::Box Container;
  Gtk::Box TabsContainer;
  AdwPreferencesGroup *group;
  Data &context;

  auto config_entry(AdwEntryRow *entry) {
    adw_preferences_row_set_title(ADW_PREFERENCES_ROW(entry), "Request url");
  }

public:
  Form(Data &Context)
      : context(Context), Gtk::Box(Gtk::Orientation::VERTICAL),
        Container(Gtk::Orientation::HORIZONTAL, 10) {

    button_entity = new Gtk::Button("Submit");
    button_entity->signal_clicked().connect([this]() {
      std::string text = gtk_editable_get_text(GTK_EDITABLE(entry_row));
      auto res = HttpClient::get(text);
      if (res.data.has_value() && context.update.has_value()) {
        context.data = *res.data;
        context.headers = res.header;
        res.content_type.has_value()
            ? context.content_type = *res.content_type
            : context.content_type = "application/json";
        (*context.update)();
      }
    });

    const char *methods[] = {"GET", "POST", "PUT", "PATCH", "DELETE", nullptr};
    auto *model = gtk_string_list_new(methods);

    entry_row = ADW_ENTRY_ROW(adw_entry_row_new());
    auto combo_row = ADW_COMBO_ROW(adw_combo_row_new());
    group = ADW_PREFERENCES_GROUP(adw_preferences_group_new());

    config_entry(entry_row);
    adw_combo_row_set_model(combo_row, G_LIST_MODEL(model));
    adw_preferences_group_add(group, GTK_WIDGET(combo_row));

    entry = Gtk::manage(Glib::wrap(GTK_WIDGET(entry_row)));
    combo_entry = Gtk::manage(Glib::wrap(GTK_WIDGET(combo_row)));

    Container.set_hexpand(true);
    Container.append(*Gtk::manage(Glib::wrap(GTK_WIDGET(group))));
    Container.append(*entry);
    Container.append(*button_entity);

    entry->add_css_class("entry_row");
    entry->set_hexpand(true);

    this->append(TabsContainer);
    this->append(Container);
  }
};
