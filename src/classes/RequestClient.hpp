#include <cpr/api.h>
#include <cpr/cpr.h>
#include <cpr/cprtypes.h>
#include <cpr/response.h>
#include <optional>
#include <pango/pango-font.h>
#include <string>

typedef struct HttpResponse {
  bool success;
  std::optional<int> status_code;
  std::optional<std::string> message;
  std::optional<std::string> data;
  std::optional<std::string> content_type;
  cpr::Header header;
} HttpResponse;

class HttpClient {
public:
  static HttpResponse get(const std::string &url) {
    cpr::Response response = cpr::Get(cpr::Url{url});
    HttpResponse result;
    if (response.error) {
      result.message = response.error.message;
      return result;
    }
    result.status_code = response.status_code;
    result.data = response.text;
    result.success = response.status_code >= 200 && response.status_code < 300;
    result.header = response.header;
    auto it = response.header.find("content-type");
    if (it != response.header.end()) {
      result.content_type = it->second;
    }
    return result;
  }
};
