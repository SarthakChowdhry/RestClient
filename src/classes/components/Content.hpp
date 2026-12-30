#include "../types/context.hpp"
#include "./Form.hpp"
#include "./tabbed.hpp"
#include <gtkmm/box.h>
#include <gtkmm/enums.h>
#include <gtkmm/label.h>
#include <gtkmm/object.h>
#include <gtkmm/paned.h>

class Content : public Gtk::Box {
  Tabbed *tab;
  Form *form_view;
  Gtk::Paned paned{Gtk::Orientation::VERTICAL};
  Data context;

public:
  Content() : Gtk::Box(Gtk::Orientation::VERTICAL) {
    context = Data();
    this->form_view = Gtk::make_managed<Form>(context);
    this->tab = Gtk::make_managed<Tabbed>(context);
    tab->set_size_request(-1, 300);
    form_view->set_size_request(-1, 300);

    paned.set_start_child(*form_view);
    paned.set_end_child(*tab);

    paned.set_shrink_start_child(false);
    paned.set_shrink_end_child(false);
    paned.set_resize_start_child(true);
    paned.set_resize_end_child(true);
    paned.set_wide_handle(true);
    paned.set_vexpand(true);
    paned.set_hexpand(true);

    paned.set_margin_top(10);
    paned.set_margin_bottom(10);

    append(paned);
    set_vexpand(true);
    set_hexpand(true);
  }
};
