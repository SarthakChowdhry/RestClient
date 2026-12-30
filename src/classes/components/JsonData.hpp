#pragma once

#include <gtkmm/box.h>
#include <gtkmm/overlay.h>
#include <gtkmm/scrolledwindow.h>
#include <gtkmm/widget.h>

#include <adwaita.h>
#include <gtksourceview/gtksource.h>

#include <nlohmann/json.hpp>

#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_map>

class DataViewer : public Gtk::Box {
private:
  GtkSourceBuffer *buffer = nullptr;
  GtkSourceView *source_view = nullptr;

  Gtk::Overlay overlay;
  Gtk::ScrolledWindow scroller;

  GtkSourceLanguageManager *language_manager = nullptr;

  GtkWidget *loading_box = nullptr;
  GtkWidget *spinner = nullptr;

  bool loading = false;

  static std::string normalize_language(std::string language) {
    const auto semicolon = language.find(';');

    if (semicolon != std::string::npos)
      language.resize(semicolon);

    const auto first = language.find_first_not_of(" \t\n\r");

    if (first == std::string::npos)
      return "none";

    const auto last = language.find_last_not_of(" \t\n\r");

    language = language.substr(first, last - first + 1);

    std::transform(
        language.begin(), language.end(), language.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    static const std::unordered_map<std::string, std::string> aliases = {
        {"application/json", "json"},
        {"text/json", "json"},
        {"application/xml", "xml"},
        {"text/xml", "xml"},
        {"text/html", "html"},
        {"application/xhtml+xml", "html"},
        {"text/css", "css"},
        {"text/javascript", "js"},
        {"application/javascript", "js"},
        {"application/typescript", "typescript"},
        {"text/typescript", "typescript"},
        {"text/markdown", "markdown"},
        {"application/yaml", "yaml"},
        {"text/yaml", "yaml"},
        {"application/x-yaml", "yaml"},
        {"text/plain", "none"},
        {"application/octet-stream", "none"},
        {"c++", "cpp"},
        {"javascript", "js"},
        {"python3", "python"},
        {"bash", "sh"},
        {"shell", "sh"},
        {"yml", "yaml"},
        {"plain", "none"}};

    const auto it = aliases.find(language);

    return it != aliases.end() ? it->second : language;
  }

  void set_language(const std::string &content_type) {
    const auto id = normalize_language(content_type);

    if (id == "none") {
      gtk_source_buffer_set_language(buffer, nullptr);
      return;
    }

    auto *lang =
        gtk_source_language_manager_get_language(language_manager, id.c_str());

    gtk_source_buffer_set_language(buffer, lang);
  }

  void setup_loading_overlay() {
    loading_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);

    gtk_widget_set_halign(loading_box, GTK_ALIGN_FILL);
    gtk_widget_set_valign(loading_box, GTK_ALIGN_FILL);

    // Prevent interaction with the underlying editor.
    gtk_widget_set_can_target(loading_box, TRUE);

    // Centered spinner.
    GtkWidget *spinner_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);

    gtk_widget_set_halign(spinner_container, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(spinner_container, GTK_ALIGN_CENTER);
    gtk_widget_set_hexpand(spinner_container, TRUE);
    gtk_widget_set_vexpand(spinner_container, TRUE);

    spinner = adw_spinner_new();

    gtk_widget_set_size_request(spinner, 48, 48);

    gtk_box_append(GTK_BOX(spinner_container), spinner);
    gtk_box_append(GTK_BOX(loading_box), spinner_container);

    // Subtle background behind the loading indicator.
    gtk_widget_add_css_class(loading_box, "loading-overlay");

    overlay.add_overlay(*Gtk::manage(Glib::wrap(loading_box)));

    overlay.set_measure_overlay(*Gtk::manage(Glib::wrap(loading_box)), false);

    gtk_widget_set_visible(loading_box, FALSE);
  }

public:
  DataViewer() : Gtk::Box(Gtk::Orientation::VERTICAL) {

    buffer = gtk_source_buffer_new(nullptr);

    source_view = GTK_SOURCE_VIEW(gtk_source_view_new_with_buffer(buffer));

    language_manager = gtk_source_language_manager_get_default();

    gtk_text_view_set_editable(GTK_TEXT_VIEW(source_view), FALSE);

    gtk_text_view_set_cursor_visible(GTK_TEXT_VIEW(source_view), TRUE);

    gtk_text_view_set_monospace(GTK_TEXT_VIEW(source_view), TRUE);

    gtk_source_view_set_show_line_numbers(source_view, TRUE);

    gtk_source_view_set_highlight_current_line(source_view, TRUE);

    gtk_source_view_set_auto_indent(source_view, TRUE);

    gtk_source_buffer_set_highlight_syntax(buffer, TRUE);

    auto *scheme_manager = gtk_source_style_scheme_manager_get_default();

    auto *scheme = gtk_source_style_scheme_manager_get_scheme(scheme_manager,
                                                              "Adwaita-dark");

    if (scheme)
      gtk_source_buffer_set_style_scheme(buffer, scheme);

    set_language("application/json");

    // Scrolled editor.
    scroller.set_child(*Gtk::manage(Glib::wrap(GTK_WIDGET(source_view))));

    scroller.set_policy(Gtk::PolicyType::AUTOMATIC, Gtk::PolicyType::AUTOMATIC);

    scroller.set_expand(true);

    // Overlay.
    overlay.set_child(scroller);
    overlay.set_expand(true);

    setup_loading_overlay();

    append(overlay);
  }

  void set_data(const std::string &data,
                const std::string &content_type = "application/json") {

    set_language(content_type);

    std::string output = data;

    if (normalize_language(content_type) == "json") {
      try {
        auto parsed = nlohmann::json::parse(data);

        if (parsed.is_string() && parsed.get<std::string>().empty()) {
          output.clear();
        } else {
          output = parsed.dump(4);
        }

      } catch (const nlohmann::json::parse_error &) {
        // Keep original content if JSON parsing fails.
      }
    }

    gtk_text_buffer_set_text(GTK_TEXT_BUFFER(buffer), output.c_str(),
                             static_cast<gint>(output.size()));
  }

  void set_loading(bool value) {
    if (loading == value)
      return;

    loading = value;

    gtk_widget_set_visible(loading_box, loading);

    // Block interaction with the underlying editor.
    gtk_widget_set_sensitive(GTK_WIDGET(source_view), !loading);
    gtk_widget_set_can_target(loading_box, loading);
  }

  bool is_loading() const { return loading; }

  void clear() { gtk_text_buffer_set_text(GTK_TEXT_BUFFER(buffer), "", 0); }
};
