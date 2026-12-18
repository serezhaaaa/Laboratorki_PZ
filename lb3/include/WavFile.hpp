#pragma once
#include <cstdint>
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>

int16_t clamp(int v);

bool read_wav(const std::string& path, std::vector<int16_t>& data, uint32_t& rate);
bool write_wav(const std::string& path, const std::vector<int16_t>& data, uint32_t rate);
