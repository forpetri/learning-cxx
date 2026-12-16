#include "test.h"
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#ifdef __CMAKE__
namespace fs = std::filesystem;
constexpr static auto PROJECT_ROOT = __CMAKE_SOURCE_DIR__;

static int run_shell_command(std::string command, const char *log) {
    if (log) {
#if defined(_WIN32)
        if (std::strcmp(log, "nul") == 0) {
            command += " >> nul 2>&1";
        } else {
            command += " >> \"";
            command += log;
            command += "\" 2>&1";
        }
#else
        command += " >> \"";
        command += log;
        command += "\" 2>&1";
#endif
    }
#if defined(_WIN32)
    command = "\"" + command + "\"";
#endif
    return std::system(command.c_str());
}

static int build_exercise(const char *proj, const char *log) {
    static std::mutex build_mutex;
    std::string command = std::string("\"") + __CMAKE_COMMAND__ + "\" --build \"" + __CMAKE_BUILD_DIR__ + "\"";
    if (std::strlen(__CMAKE_CONFIG__) > 0) {
        command += " --config \"";
        command += __CMAKE_CONFIG__;
        command += "\"";
    }
    command += " --target ";
    command += proj;

    std::lock_guard<std::mutex> lock(build_mutex);
    return run_shell_command(std::move(command), log);
}

static int run_exercise(const char *proj, const char *log) {
    static const auto exercises_bin = fs::absolute(fs::path(__CMAKE_EXERCISES_BIN_DIR__));
    const auto exe_path = exercises_bin / (std::string(proj) + __CMAKE_EXE_SUFFIX__);
    return run_shell_command("\"" + exe_path.string() + "\"", log);
}
#else
#ifndef __XMAKE__
#define __XMAKE__ "XMAKE is not defined"
#endif

namespace fs = std::filesystem;
constexpr static auto PROJECT_ROOT = __XMAKE__;

static int process_run(const char *cmd, const char *proj, const char *log) {
    static const auto exercises = fs::absolute(fs::path(PROJECT_ROOT) / "exercises");
    auto command = std::string("xmake ") + cmd + " -P \"" + exercises.string() + "\" " + proj;
    if (log) {
        command += " >> ";
        command += log;
        command += " 2>&1";
    }
    return std::system(command.c_str());
}
#endif

static bool test_exercise(int n, const char *log) {
    std::ofstream file;
    if (log) {
        file.open(log, std::ios::out | std::ios::app);
    }
    std::ostream &os = log ? file : std::cout;

    char str[] = "exerciseXX";
    std::sprintf(str, "exercise%02d", n);

    os << "\x1b[34m" << str << " testing" << "\x1b[0m" << std::endl
       << "==================" << std::endl;
#ifdef __CMAKE__
    auto pass = build_exercise(str, log) == EXIT_SUCCESS && run_exercise(str, log) == EXIT_SUCCESS;
#else
    auto pass = process_run("", str, log) == EXIT_SUCCESS && process_run("run", str, log) == EXIT_SUCCESS;
#endif
    os << "=================" << std::endl
       << "\x1b[" << (pass ? 32 : 31) << 'm' << str << (pass ? " passed" : " failed") << "\x1b[0m" << std::endl
       << std::endl;
    return pass;
}

Log &Log::operator<<(unsigned int n) {
    namespace fs = std::filesystem;
    bool pass;
    if (std::holds_alternative<Console>(this->dst)) {
        pass = test_exercise(n, nullptr);
    } else if (std::holds_alternative<Null>(this->dst)) {
#if defined(_WIN32)
        constexpr auto null = "nul";
#elif defined(__linux__) || defined(__unix__) || defined(__MACOSX__) || defined(__APPLE__)
        constexpr auto null = "/dev/null";
#else
#error "Unsupported platform"
#endif
        pass = test_exercise(n, null);
    } else {
        const auto path = fs::absolute(fs::path(PROJECT_ROOT) / "log" / std::get<fs::path>(this->dst));
        const auto path_string = path.string();
        pass = test_exercise(n, path_string.c_str());
    }
    {
        std::lock_guard lock(this->mutex);
        this->result.push_back(pass);
    }
    return *this;
}
