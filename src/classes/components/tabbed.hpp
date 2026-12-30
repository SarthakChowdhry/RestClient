#include "../types/context.hpp"
#include "./JsonData.hpp"
#include <adwaita.h>
#include <gtk/gtk.h>
#include <gtkmm/box.h>
#include <gtkmm/enums.h>
#include <gtkmm/gestureclick.h>
#include <gtkmm/label.h>
#include <gtkmm/object.h>

enum class TAB { RESPONSE, HEADERS };

class Tabbed : public Gtk::Box {
  DataViewer *json;

  Gtk::Box tabs;
  Gtk::Box tab_response;
  Gtk::Box tab_header;
  Gtk::Box tab_content;

  Gtk::Label l1;
  Gtk::Label label_response;
  Gtk::Label label_header;

  Glib::RefPtr<Gtk::GestureClick> click_header;
  Glib::RefPtr<Gtk::GestureClick> click_response;

  Data &Content;

  TAB selected_tab = TAB::RESPONSE;

public:
  Tabbed(Data &Context)
      : Gtk::Box(Gtk::Orientation::VERTICAL), Content(Context),
        tabs(Gtk::Orientation::HORIZONTAL, 5),
        tab_response(Gtk::Orientation::VERTICAL),
        tab_content(Gtk::Orientation::VERTICAL),
        tab_header(Gtk::Orientation::VERTICAL), label_response("Response"),
        l1("h"), label_header("Headers") {
    json = new DataViewer();

    json->set_data(Context.data.c_str());
    Content.update = [this]() {
      this->json->set_data(this->Content.data, this->Content.content_type);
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
      tab_content.remove(l1);
      tab_content.append(*json);
    } else {
      tab_content.remove(*json);
      tab_content.append(l1);
    }
  }
};
