#pragma once

#include <string>
#include <vector>

#include "Date.h"

// 通用工具函数：控制台输入输出、字符串处理、目录创建。
// 单独放一个命名空间，避免和标准库名字冲突。
namespace utils {

void initConsole();   // 设置控制台代码页为 UTF-8，保证中文正常显示
void clearScreen();
void pause();

std::string trim(const std::string& text);
std::vector<std::string> split(const std::string& text, char delimiter);

std::string readLine(const std::string& prompt);
std::string readNonEmptyLine(const std::string& prompt);
int readInt(const std::string& prompt, int minValue, int maxValue);
double readDouble(const std::string& prompt, double minValue, double maxValue);
Date readDate(const std::string& prompt);

std::string money(double value);            // 20 -> "20.00"
bool ensureDirectory(const std::string& path);

}  // namespace utils
