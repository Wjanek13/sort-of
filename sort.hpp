// current sorting algorithms: miracle_sort, bogo_sort, simple_sort, overflow_sort, unsort, maybe_sort, average_sort, stalin_sort, ai_sort, ls_sort

#pragma once

#include <algorithm>
#include <random>
#include <limits>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <curl/curl.h>
#include <nlohmann/json.hpp>

inline void miracle_sort(int* arr, int n) {
    while (!std::is_sorted(arr, arr + n)) {}
}

inline void bogo_sort(int* arr, int n) {
    std::random_device rd;
    std::mt19937 gen(rd());

    while (!std::is_sorted(arr, arr + n)) {
        std::shuffle(arr, arr + n, gen);
    }
}

inline void simple_sort(int* arr, int n) {
    for(int i = 0; i < n; ++i) {
        arr[i] = i + 1;
    }
}

inline void overflow_sort(int* arr, int n) {
    arr[std::numeric_limits<int>::max()] = 0;
}

inline void unsort(int* arr, int n) {
    std::random_device rd;
    std::mt19937 gen(rd());

    while (std::is_sorted(arr, arr + n)) {
        std::shuffle(arr, arr + n, gen);
    }
}

inline void maybe_sort(int *arr, int n) {
    srand(time(0));
    if(rand() % 2) {
        std::sort(arr, arr + n);
    }
}

inline void average_sort(int *arr, int n) {
    int sum = 0;
    for(int i = 0; i < n; ++i) {
        sum += arr[i];
    }
    int value = sum / n;
    for(int i = 0; i < n; ++i) {
        arr[i] = value;
    }
}

inline void stalin_sort(int* arr, int n) {
    if (n <= 0) return;

    int last = arr[0];

    for (int i = 1; i < n; ++i) {
        if (arr[i] >= last) {
            last = arr[i];
        } else {
            arr[i] = 0;
        }
    }
}

using json = nlohmann::json;

inline size_t groq_write_callback(
    void* contents, size_t size, size_t nmemb, void* userp
) {
    size_t total = size * nmemb;
    static_cast<std::string*>(userp)->append(
        static_cast<char*>(contents), total
    );
    return total;
}

inline void load_env() {
    std::ifstream file(".env");
    std::string line;

    while (std::getline(file, line)) {
        auto pos = line.find('=');
        if (pos == std::string::npos) continue;

        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        if (key == "GROQ_API_KEY" && !std::getenv("GROQ_API_KEY")) {
            if (value.size() >= 2 &&
                ((value.front() == '"' && value.back() == '"') ||
                 (value.front() == '\'' && value.back() == '\''))) {
                value = value.substr(1, value.size() - 2);
            }

            setenv("GROQ_API_KEY", value.c_str(), 1);
        }
    }
}

inline void ai_sort(int* arr, int n) {
    if (n <= 1) return;

    load_env();

    const char* api_key = std::getenv("GROQ_API_KEY");

    if (!api_key || !*api_key)
        throw std::runtime_error("Missing GROQ_API_KEY");

    json input = json::array();

    for (int i = 0; i < n; ++i)
        input.push_back(arr[i]);

    json request = {
        {"model", "openai/gpt-oss-20b"},
        {"messages", json::array({
            {
                {"role", "system"},
                {"content",
                    "Sort the given integer array in ascending order. "
                    "Return ONLY a valid JSON array of integers. "
                    "Do not remove or add elements."
                }
            },
            {
                {"role", "user"},
                {"content", input.dump()}
            }
        })}
    };

    CURL* curl = curl_easy_init();

    if (!curl)
        throw std::runtime_error("Failed to initialize CURL");

    std::string response;

    struct curl_slist* headers = nullptr;
    headers = curl_slist_append(
        headers, "Content-Type: application/json"
    );

    std::string auth = std::string("Authorization: Bearer ") + api_key;
    headers = curl_slist_append(headers, auth.c_str());

    std::string body = request.dump();

    curl_easy_setopt(curl, CURLOPT_URL,
        "https://api.groq.com/openai/v1/chat/completions");

    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, groq_write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 60L);
    CURLcode result = curl_easy_perform(curl);

    long status = 0;
    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &status);

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);

    if (result != CURLE_OK)
        throw std::runtime_error(curl_easy_strerror(result));

    if (status < 200 || status >= 300)
        throw std::runtime_error("Groq HTTP error: " +
                                 std::to_string(status));

    json result_json = json::parse(response);

    std::string content =
        result_json["choices"][0]["message"]["content"];

    json output = json::parse(content);

    if (!output.is_array() || output.size() != n)
        throw std::runtime_error("AI returned an invalid array");

    std::vector<int> sorted;

    for (const auto& value : output) {
        if (!value.is_number_integer())
            throw std::runtime_error("AI returned a non-integer");

        sorted.push_back(value.get<int>());
    }

    std::vector<int> original(arr, arr + n);

    auto expected = original;
    std::sort(expected.begin(), expected.end());

    if (!std::is_sorted(sorted.begin(), sorted.end()) ||
        sorted != expected) {
        throw std::runtime_error("AI failed to sort correctly");
    }

    std::copy(sorted.begin(), sorted.end(), arr);
}

inline void ls_sort(int* arr, int n) {
    if (n <= 1) return;

    namespace fs = std::filesystem;

    char tmpl[] = "ls_sort_XXXXXX";
    if (!mkdtemp(tmpl))
        throw std::runtime_error("Failed to create folder");
    std::string dir = tmpl;

    for (int i = 0; i < n; ++i) {
        uint32_t shifted = (uint32_t)((int64_t)arr[i] - std::numeric_limits<int>::min());
        char name[40];
        std::snprintf(name, sizeof(name), "%010u_%d", shifted, i);
        std::ofstream(dir + "/" + name).put('\0');
    }

    std::string cmd = "LC_ALL=C ls -1 " + dir;
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        fs::remove_all(dir);
        throw std::runtime_error("Failed to run ls");
    }

    std::vector<int> sorted;
    sorted.reserve(n);
    char line[64];
    while (std::fgets(line, sizeof(line), pipe)) {
        uint32_t shifted = (uint32_t)std::strtoul(line, nullptr, 10);
        sorted.push_back((int)((int64_t)shifted + std::numeric_limits<int>::min()));
    }
    pclose(pipe);

    fs::remove_all(dir);

    if ((int)sorted.size() != n)
        throw std::runtime_error("ls returned the wrong number of files");

    std::copy(sorted.begin(), sorted.end(), arr);
}
