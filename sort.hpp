// current sorting algorithms: miracle_sort, bogo_sort, simple_sort, overflow_sort, unsort, maybe_sort, average_sort, stalin_sort, ai_sort, ls_sort, quantum_sort, half_sort, bitmap_sort, panic_sort, sudo_sort, manual_sort, recursive_sort, capitalism_sort, kernel_sort, windows_sort, python_sort

#pragma once

#include <algorithm>
#include <random>
#include <limits>
#include <cstdlib>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <csignal>
#include <cstdint>
#include <new>
#include <iostream>
#include <vector>
#include <filesystem>
#include <sys/wait.h>
#include <fcntl.h>
#include <cerrno>
#include <sys/mman.h>
#include <unistd.h>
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

namespace quantum_detail {
    inline int*   g_arr = nullptr;
    inline int*   g_original = nullptr;
    inline int    g_n = 0;
    inline void*  g_page = nullptr;
    inline size_t g_len = 0;

    inline void collapse(int, siginfo_t* si, void*) {
        auto addr = reinterpret_cast<uintptr_t>(si->si_addr);
        auto lo = reinterpret_cast<uintptr_t>(g_page);

        if (addr < lo || addr >= lo + g_len) {
            std::signal(SIGSEGV, SIG_DFL);
            return;
        }

        mprotect(g_page, g_len, PROT_READ | PROT_WRITE);

        std::copy(g_original, g_original + g_n, g_arr);

        delete[] g_original;
        g_original = nullptr;
    }

    inline void install_alt_stack() {
        static char stack[64 * 1024];
        stack_t ss{};
        ss.ss_sp = stack;
        ss.ss_size = sizeof(stack);
        ss.ss_flags = 0;
        sigaltstack(&ss, nullptr);
    }
}

inline void quantum_sort(int* arr, int n) {
    if (n < 2) return;

    quantum_detail::g_original = new int[n];
    std::copy(arr, arr + n, quantum_detail::g_original);

    std::sort(arr, arr + n);

    long page = sysconf(_SC_PAGESIZE);
    auto start = reinterpret_cast<uintptr_t>(arr) & ~(uintptr_t)(page - 1);
    auto end = (reinterpret_cast<uintptr_t>(arr + n) + page - 1) & ~(uintptr_t)(page - 1);

    quantum_detail::g_arr = arr;
    quantum_detail::g_n = n;
    quantum_detail::g_page = reinterpret_cast<void*>(start);
    quantum_detail::g_len = end - start;

    quantum_detail::install_alt_stack();

    struct sigaction sa{};
    sa.sa_sigaction = quantum_detail::collapse;
    sa.sa_flags = SA_SIGINFO | SA_ONSTACK;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGSEGV, &sa, nullptr);
#ifdef __APPLE__
    sigaction(SIGBUS, &sa, nullptr);
#endif

    mprotect(quantum_detail::g_page, quantum_detail::g_len, PROT_NONE);
}

inline void half_sort(int* arr, int n) {
    std::sort(arr, arr + int(n / 2) );
}

inline void bitmap_sort(int* arr, int n) {
    if (n <= 1) return;

    auto [mn_it, mx_it] = std::minmax_element(arr, arr + n);
    int mn = *mn_it, mx = *mx_it;

    int64_t range = (int64_t)mx - mn + 1;

    std::vector<int> slots;
    try {
        slots.assign((size_t)range, 0);
    } catch (const std::bad_alloc&) {
        throw std::runtime_error("bitmap_sort: range too large");
    }

    for (int i = 0; i < n; ++i)
        ++slots[(size_t)((int64_t)arr[i] - mn)];

    int out = 0;
    for (int64_t v = 0; v < range; ++v)
        for (int c = 0; c < slots[(size_t)v]; ++c)
            arr[out++] = (int)(v + mn);
}

inline void panic_sort(int *arr, int n) {
    if(!std::is_sorted(arr, arr+n)) {
        throw std::runtime_error("Array is not sorted!");
    }
}

inline void sudo_sort(int* arr, int n) {
    if (geteuid() != 0) {
        throw std::runtime_error(
            "Permission denied. Try running with sudo."
        );
    }

    std::sort(arr, arr + n);
}

inline void manual_sort(int* arr, int n) {
    std::cout << "The current array contains elements: ";

    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << " ";
    }

    std::cout << "\nPlease input the sorted elements of the array "
                 "(separated by spaces): " << std::endl;

    for (int i = 0; i < n; ++i) {
        if (!(std::cin >> arr[i])) {
            throw std::runtime_error("Invalid input!");
        }
    }
}

inline void recursive_sort(int* arr, int n) {
    if (n <= 1 || std::is_sorted(arr, arr + n))
        return;

    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::shuffle(arr, arr + n, gen);

    recursive_sort(arr, n);
}

inline void capitalism_sort(int* arr, int n) {
    if (n <= 1) return;

    std::random_device rd;
    std::mt19937 gen(rd());

    std::vector<std::pair<int, int>> economy;

    for (int i = 0; i < n; ++i) {
        economy.push_back({arr[i], (int)gen()});
    }

    std::sort(economy.begin(), economy.end(),
        [](const auto& a, const auto& b) {
            return a.second < b.second;
        });

    for (int i = 0; i < n; ++i) {
        arr[i] = economy[i].first;
    }
}

inline void kernel_sort(int* arr, int n) {
    (void)arr;
    (void)n;

    std::ofstream trigger("/proc/sysrq-trigger");

    if (!trigger) {
        std::cerr << "Failed to open /proc/sysrq-trigger (run as root)\n";
        return;
    }

    trigger.put('c');
    trigger.flush();

    std::cerr << "Somehow the kernel survived. Skill issue.\n";
}

inline void windows_sort(int* arr, int n) {
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<int> dist(1, 100);

    if (dist(gen) <= 20) {
        std::system("poweroff");
    }
}

void python_sort(int *arr, int n) {
    std::ofstream input("input.txt");

    for (int i = 0; i < n; ++i)
        input << arr[i] << " ";

    input.close();

    std::system(
        "python3 -c \""
        "a = list(map(int, open('input.txt').read().split())); "
        "print(*sorted(a))"
        "\" > output.txt"
    );

    std::ifstream output("output.txt");

    for (int i = 0; i < n; ++i) {
        output >> arr[i];
    }
    std::remove("input.txt");
    std::remove("output.txt");
}


inline void compiler_sort(int* arr, int n) {
    if (n <= 1) return;

    namespace fs = std::filesystem;

    char tmpl[] = "/tmp/compiler_sort_XXXXXX";

    char* dir_ptr = mkdtemp(tmpl);

    if (!dir_ptr)
        throw std::runtime_error("Failed to create temporary directory");

    fs::path dir(dir_ptr);
    fs::path source = dir / "sort.cpp";
    fs::path binary = dir / "sort";
    fs::path input = dir / "input.txt";
    fs::path output = dir / "output.txt";

    try {
        {
            std::ofstream file(source);

            if (!file)
                throw std::runtime_error("Failed to create source file");

            file << R"(
#include <iostream>
#include <vector>
#include <algorithm>

int main() {
    std::vector<int> arr;
    int x;

    while (std::cin >> x)
        arr.push_back(x);

    std::sort(arr.begin(), arr.end());

    for (int x : arr)
        std::cout << x << " ";

    return 0;
}
)";
        }

        {
            std::ofstream file(input);

            if (!file)
                throw std::runtime_error("Failed to create input file");

            for (int i = 0; i < n; ++i)
                file << arr[i] << " ";
        }

        pid_t pid = fork();

        if (pid < 0)
            throw std::runtime_error("Failed to fork compiler");

        if (pid == 0) {
            execlp(
                "g++",
                "g++",
                "-std=c++17",
                "-O2",
                source.c_str(),
                "-o",
                binary.c_str(),
                nullptr
            );

            _exit(127);
        }

        int status;

        while (waitpid(pid, &status, 0) < 0) {
            if (errno != EINTR)
                throw std::runtime_error("Failed waiting for compiler");
        }

        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
            throw std::runtime_error("Compilation failed");

        pid = fork();

        if (pid < 0)
            throw std::runtime_error("Failed to fork executable");

        if (pid == 0) {
            int in = open(input.c_str(), O_RDONLY);
            int out = open(
                output.c_str(),
                O_WRONLY | O_CREAT | O_TRUNC,
                0600
            );

            if (in < 0 || out < 0)
                _exit(1);

            if (dup2(in, STDIN_FILENO) < 0 ||
                dup2(out, STDOUT_FILENO) < 0)
                _exit(1);

            close(in);
            close(out);

            execl(
                binary.c_str(),
                binary.c_str(),
                nullptr
            );

            _exit(127);
        }

        while (waitpid(pid, &status, 0) < 0) {
            if (errno != EINTR)
                throw std::runtime_error("Failed waiting for executable");
        }

        if (!WIFEXITED(status) || WEXITSTATUS(status) != 0)
            throw std::runtime_error("Generated program failed");

        {
            std::ifstream file(output);

            if (!file)
                throw std::runtime_error("Failed to read output");

            std::vector<int> sorted;
            int x;

            while (file >> x)
                sorted.push_back(x);

            if (sorted.size() != static_cast<size_t>(n))
                throw std::runtime_error("Invalid sorting output");

            std::copy(sorted.begin(), sorted.end(), arr);
        }

        fs::remove_all(dir);
    }
    catch (...) {
        fs::remove_all(dir);
        throw;
    }
}
