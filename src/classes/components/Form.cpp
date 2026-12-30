#include "../RequestClient.hpp"
#include "../types/context.hpp"
#include <adwaita.h>
#include <exception>
#include <gio/gio.h>
#include <giomm/cancellable.h>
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

class Form;

struct HttpTaskData {
  std::string url;
};

class HttpWorker {
public:
  static void complete(GObject *source, GAsyncResult *result,
                       gpointer user_data);

  static void worker(GTask *task, gpointer source, gpointer task_data,
                     GCancellable *cancellable);
};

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
  void handle_button_click() {
    this->context.set_loading.value()(true);
    GTask *task = g_task_new(nullptr, nullptr, HttpWorker::complete, this);
    std::string text = gtk_editable_get_text(GTK_EDITABLE(entry_row));
    auto task_data = new HttpTaskData{text};
    g_task_set_task_data(task, task_data, [](auto ptr) {});
    g_task_run_in_thread(task, HttpWorker::worker);
    g_object_unref(task);
  }

  Form(Data &Context)
      : context(Context), Gtk::Box(Gtk::Orientation::VERTICAL),
        Container(Gtk::Orientation::HORIZONTAL, 10) {
    button_entity = new Gtk::Button("Submit");
    button_entity->signal_clicked().connect(
        [this]() { this->handle_button_click(); });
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
  Data &get_context() { return context; }
};

void HttpWorker::complete(GObject *source, GAsyncResult *result,
                          gpointer user_data) {
  auto *self = static_cast<Form *>(user_data);
  GError *error = nullptr;
  auto *response = static_cast<HttpResponse *>(
      g_task_propagate_pointer(G_TASK(result), &error));
  self->get_context().set_loading.value()(false);
  if (error) {
    g_printerr("Error: %s\n", error->message);
    g_error_free(error);
    return;
  }
  if (response->data && self->get_context().update) {
    self->get_context().data = *response->data;
    self->get_context().headers = response->header;
    self->get_context().content_type =
        response->content_type.value_or("application/json");
    (*self->get_context().update)();
  }
}
void HttpWorker::worker(GTask *task, gpointer source, gpointer task_Data,
                        GCancellable *cancellable) {
  auto data = static_cast<HttpTaskData *>(task_Data);
  try {
    auto res = HttpClient::get(data->url);
    auto *result = new HttpResponse(std::move(res));
    g_task_return_pointer(task, result, [](gpointer ptr) {
      delete static_cast<HttpResponse *>(ptr);
    });
  } catch (const std::exception &e) {
    g_task_return_new_error(task, G_IO_ERROR, G_IO_ERROR_FAILED, "%s",
                            e.what());
  }
}
