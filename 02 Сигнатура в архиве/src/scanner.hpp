#pragma once

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include "miniz.h"

namespace sigscan {

struct Hit {
    std::string path;
    std::vector<std::size_t> offsets;
};

class Scanner {
public:
    explicit Scanner(std::size_t blockSize = 65536, bool list = false);

    std::vector<Hit> scanPath(const std::filesystem::path& path, const std::string& sig, int maxDepth);

    std::size_t filesChecked() const { return m_filesChecked; }
    std::size_t errors() const { return m_errors; }

private:
    void scanOneFile(const std::string& label, const std::filesystem::path& diskPath,
                     const std::string& sig, int maxDepth, std::vector<Hit>& hits);
    void processEntries(mz_zip_archive& zip, const std::string& prefix, const std::string& sig,
                        int level, int maxDepth, std::vector<Hit>& hits);

    bool m_list;
    std::uintmax_t m_total = 0;
    std::size_t m_blockSize;
    std::size_t m_filesChecked = 0;
    std::size_t m_errors = 0;
};

}
