#include "../types/context.hpp"
#include "./JsonData.hpp"
#include <adwaita.h>
#include <gtk/gtk.h>
#include <gtkmm/box.h>
#include <gtkmm/enums.h>
#include <gtkmm/gestureclick.h>
#include <gtkmm/label.h>
#include <gtkmm/object.h>
#include <gtkmm/scrolledwindow.h>

enum class TAB { RESPONSE, HEADERS };

class Tabbed : public Gtk::Box {
  DataViewer *json;

  Gtk::Box tabs;
  Gtk::Box tab_response;
  Gtk::Box tab_header;
  Gtk::Box tab_content;

  Gtk::Box *header_container;
  Gtk::Label label_response;
  Gtk::Label label_header;

  Glib::RefPtr<Gtk::GestureClick> click_header;
  Glib::RefPtr<Gtk::GestureClick> click_response;
  AdwPreferencesGroup *group;
  Data &Content;

  TAB selected_tab = TAB::RESPONSE;

public:
  Tabbed(Data &Context)
      : Gtk::Box(Gtk::Orientation::VERTICAL), Content(Context),
        tabs(Gtk::Orientation::HORIZONTAL, 5),
        tab_response(Gtk::Orientation::VERTICAL),
        tab_content(Gtk::Orientation::VERTICAL),
        tab_header(Gtk::Orientation::VERTICAL), label_response("Response"),
        label_header("Headers") {
    json = new DataViewer();
    header_container = new Gtk::Box(Gtk::Orientation::VERTICAL);

    this->group = ADW_PREFERENCES_GROUP(adw_preferences_group_new());
    auto scrolled = Gtk::ScrolledWindow();
    adw_preferences_group_set_title(group, "headers");

    scrolled.set_child(*Gtk::manage(Glib::wrap(GTK_WIDGET(group))));
    scrolled.set_policy(Gtk::PolicyType::AUTOMATIC, Gtk::PolicyType::AUTOMATIC);
    scrolled.set_vexpand(true);

    header_container->append(scrolled);
    json->set_data(Context.data.c_str());
    Content.update = [this]() {
      this->json->set_data(this->Content.data, this->Content.content_type);
      for (auto i : this->Content.headers) {
        auto row = ADW_ACTION_ROW(adw_action_row_new());

        adw_preferences_row_set_title(ADW_PREFERENCES_ROW(row),
                                      i.first.c_str());
        adw_action_row_set_subtitle(row, i.second.c_str());
        gtk_widget_add_css_class(GTK_WIDGET(row), "property");

        adw_preferences_group_add(this->group, GTK_WIDGET(row));
      }
    };

    Content.set_loading = [this](bool state) {
      this->json->set_loading(state);
    };

    click_header = Gtk::GestureClick::create();
    click_response = Gtk::GestureClick::create();

    click_header->signal_pressed().connect([this](int n, double x, double y) {
      this->label_header.add_css_class("active");
      this->label_response.remove_css_class("active");
      selected_tab = TAB::HEADERS;
      select_tab();
    });

    click_response->signal_pressed().connect([this](int n, double x, double y) {
      this->label_header.remove_css_class("active");
      this->label_response.add_css_class("active");
      selected_tab = TAB::RESPONSE;
      select_tab();
    });

    tab_header.add_controller(click_header);
    tab_response.add_controller(click_response);

    label_response.add_css_class("active");

    label_header.add_css_class("tab_header");
    label_response.add_css_class("tab_header");

    tab_header.append(label_header);
    tab_response.append(label_response);

    tab_content.append(*json);
    tab_content.set_hexpand(true);
    tab_content.set_vexpand(true);

    tab_header.set_hexpand(true);
    tab_response.set_hexpand(true);

    tabs.set_margin_bottom(10);

    tabs.append(tab_response);
    tabs.append(tab_header);
    this->append(tabs);
    this->append(tab_content);
  }

  void select_tab() {
    if (selected_tab == TAB::RESPONSE) {
      tab_content.remove(*header_container);
      tab_content.append(*json);
    } else {
      tab_content.remove(*json);
      tab_content.append(*header_container);
    }
  }
};
