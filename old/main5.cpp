#include <curl/curl.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>

using json = nlohmann::json;
using namespace std;

// Callback function for libcurl to write received data into a string
size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
  ((string *)userp)->append((char *)contents, size * nmemb);
  return size * nmemb;
}

int main() {
  CURL *curl;
  CURLcode res;
  string readBuffer;

  curl = curl_easy_init();
  if (curl) {
    curl_easy_setopt(curl, CURLOPT_URL,
                     "https://api.coindesk.com/v1/bpi/currentprice/BTC.json");
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
    res = curl_easy_perform(curl);
    curl_easy_cleanup(curl);

    if (res == CURLE_OK) {
      try {
        auto j = json::parse(readBuffer);
        double price = j["bpi"]["USD"]["rate_float"];
        cout << "Current Bitcoin price (USD): $" << price << endl;
      } catch (const std::exception &e) {
        cerr << "Error parsing JSON: " << e.what() << endl;
      }
    } else {
      cerr << "Failed to fetch data: " << curl_easy_strerror(res) << endl;
    }
  } else {
    cerr << "Failed to initialize CURL" << endl;
  }
  return 0;
}
// To compile: g++ main5.cpp -o main5 -lcurl -I/path/to/json/include
// Download nlohmann/json.hpp from https://github.com/nlohmann/json and place it
// in your include path.