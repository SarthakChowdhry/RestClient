#include "./classes/components/Content.hpp"
#include "./classes/components/Sidebar.hpp"
#include <adwaita.h>
#include <glibmm/refptr.h>
#include <gtkmm/application.h>
#include <gtkmm/applicationwindow.h>
#include <gtkmm/box.h>
#include <gtkmm/enums.h>
#include <gtkmm/label.h>
#include <gtkmm/object.h>
class MainWindowController {
  Gtk::ApplicationWindow *m_window;
  Sidebar *m_sidebar;
  Content *m_content;

public:
  explicit MainWindowController(const Glib::RefPtr<Gtk::Application> &app) {
    this->m_sidebar = Gtk::make_managed<Sidebar>();
    this->m_content = Gtk::make_managed<Content>();
    m_window = new Gtk::ApplicationWindow(app);

    auto box = new Gtk::Box(Gtk::Orientation::VERTICAL);
    auto *split = Gtk::manage(Glib::wrap(adw_overlay_split_view_new()));
    auto *view = ADW_OVERLAY_SPLIT_VIEW(split->gobj());

    adw_overlay_split_view_set_sidebar(view, GTK_WIDGET(m_sidebar->gobj()));
    adw_overlay_split_view_set_content(view, GTK_WIDGET(m_content->gobj()));

    adw_overlay_split_view_set_sidebar_position(view,
                                                GtkPackType::GTK_PACK_START);

    box->append(*split);
    box->set_vexpand(true);
    box->set_margin(20);
    split->set_vexpand(true);
    m_window->set_default_size(900, 600);
    m_window->set_child(*box);
  }

  Gtk::Window *window() { return m_window; }
};
