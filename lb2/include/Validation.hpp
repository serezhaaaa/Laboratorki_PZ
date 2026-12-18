#pragma once
#include <string>

bool isValidColor(const std::string& color);
bool isValidFileName(const std::string& name);

std::string ensureSvgExtension(const std::string&);

int readInt(const std::string& prompt, int min, int max);
double readDouble(const std::string& prompt, double min, double max);
std::string readString(const std::string& prompt);
std::string readColor(const std::string& prompt);
std::string readFileName(const std::string& prompt);