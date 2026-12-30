#include <cpr/cprtypes.h>
#include <functional>
#include <optional>
#include <string>
#pragma once

typedef struct Data {
  std::string data;
  std::string content_type;
  cpr::Header headers;
  std::optional<std::function<void()>> update;
  std::optional<std::function<void(bool)>> set_loading;
  Data() : data(""), content_type("application/json;") {};
} Data;
