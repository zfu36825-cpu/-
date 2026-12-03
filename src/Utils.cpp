#include "Utils.h"

#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#endif

namespace utils {

void initConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void pause() {
    std::cout << "\n按回车键继续...";
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cin.clear();
    }
}

std::string trim(const std::string& text) {
    std::size_t begin = 0;
    while (begin < text.size() &&
           (text[begin] == ' ' || text[begin] == '\t' ||
            text[begin] == '\r' || text[begin] == '\n')) {
        ++begin;
    }
    std::size_t end = text.size();
    while (end > begin &&
           (text[end - 1] == ' ' || text[end - 1] == '\t' ||
            text[end - 1] == '\r' || text[end - 1] == '\n')) {
        --end;
    }
    return text.substr(begin, end - begin);
}

std::vector<std::string> split(const std::string& text, char delimiter) {
    std::vector<std::string> parts;
    std::string current;
    for (char ch : text) {
        if (ch == delimiter) {
            parts.push_back(current);
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    parts.push_back(current);
    return parts;
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        // 标准输入被关闭（Ctrl+Z、重定向文件读完）时直接退出，
        // 否则会在输入循环里空转。
        std::cout << "\n输入已结束，程序退出。\n";
        std::exit(0);
    }
    return trim(line);
}

std::string readNonEmptyLine(const std::string& prompt) {
    while (true) {
        std::string value = readLine(prompt);
        if (!value.empty()) {
            return value;
        }
        std::cout << "输入不能为空，请重新输入。\n";
    }
}

int readInt(const std::string& prompt, int minValue, int maxValue) {
    while (true) {
        const std::string text = readLine(prompt);
        if (text.empty()) {
            continue;
        }
        char* end = nullptr;
        const long value = std::strtol(text.c_str(), &end, 10);
        if (end != nullptr && *end == '\0' && value >= minValue && value <= maxValue) {
            return static_cast<int>(value);
        }
        std::cout << "输入无效，请输入 " << minValue << " 到 " << maxValue
                  << " 之间的整数。\n";
    }
}

double readDouble(const std::string& prompt, double minValue, double maxValue) {
    while (true) {
        const std::string text = readLine(prompt);
        if (text.empty()) {
            continue;
        }
        char* end = nullptr;
        const double value = std::strtod(text.c_str(), &end);
        if (end != nullptr && *end == '\0' && value >= minValue && value <= maxValue) {
            return value;
        }
        std::cout << "输入无效，请输入 " << minValue << " 到 " << maxValue
                  << " 之间的数字。\n";
    }
}

Date readDate(const std::string& prompt) {
    while (true) {
        const std::string text = readLine(prompt);
        const Date date = Date::fromString(text);
        if (Date::isValid(date.year(), date.month(), date.day()) &&
            date.year() != 1970) {
            return date;
        }
        std::cout << "日期格式错误，请按 2026-11-23 的格式输入。\n";
    }
}

std::string money(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

bool ensureDirectory(const std::string& path) {
    if (path.empty()) {
        return false;
    }
#ifdef _WIN32
    const int result = _mkdir(path.c_str());
#else
    const int result = mkdir(path.c_str(), 0755);
#endif
    // 0 表示创建成功，-1 可能表示目录已存在，都视为可用。
    return result == 0 || result == -1;
}

}  // namespace utils
