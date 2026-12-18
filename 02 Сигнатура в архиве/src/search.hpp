#pragma once

#include <cstddef>
#include <filesystem>
#include <string_view>
#include <vector>

namespace sigscan {

std::vector<std::size_t> findAll(std::string_view haystack, std::string_view needle);

std::vector<std::size_t> findAllInFile(const std::filesystem::path& path, std::string_view sig,
                                        std::size_t blockSize = 65536);

}
