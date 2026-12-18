#include "scanner.hpp"

#include "pathutil.hpp"
#include "search.hpp"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <iostream>
#include <stdexcept>

#include "miniz.h"

namespace sigscan {
namespace {

constexpr std::uint64_t kMaxUncompPerEntry = 256ull << 20;

struct ReaderGuard {
    mz_zip_archive& archive;
    explicit ReaderGuard(mz_zip_archive& z) noexcept : archive(z) {}
    ReaderGuard(const ReaderGuard&) = delete;
    ReaderGuard& operator=(const ReaderGuard&) = delete;
    ~ReaderGuard() { mz_zip_reader_end(&archive); }
};

bool looksLikeZip(const char* data, std::size_t size) {
    return size >= 4 &&
           (unsigned char)data[0] == 0x50 && (unsigned char)data[1] == 0x4B &&
           (unsigned char)data[2] == 0x03 && (unsigned char)data[3] == 0x04;
}

}

Scanner::Scanner(std::size_t blockSize, bool list) : m_list(list), m_blockSize(blockSize ? blockSize : 65536) {}

std::vector<Hit> Scanner::scanPath(const std::filesystem::path& path, const std::string& sig, int maxDepth) {
    namespace fs = std::filesystem;
    if (maxDepth < 1) maxDepth = 1;

    std::error_code ec;
    if (!fs::exists(path, ec)) throw std::runtime_error("path not found: " + displayPath(path));

    std::vector<Hit> hits;
    if (fs::is_directory(path, ec)) {

        std::vector<fs::path> files;
        fs::recursive_directory_iterator it(path, fs::directory_options::skip_permission_denied, ec);
        fs::recursive_directory_iterator end;
        for (; it != end && !ec; it.increment(ec)) {
            std::error_code tec;
            if (it->is_regular_file(tec) && !tec) files.push_back(it->path());
        }
        if (ec) { ++m_errors; std::cerr << "error: " << ec.message() << "\n"; }
        std::sort(files.begin(), files.end());
        for (const auto& f : files) {
            std::string rel = genericDisplay(f.lexically_relative(path));
            if (m_list) {
                std::error_code err;
                auto bytes = fs::file_size(f, err);
                if (err) { ++m_errors; continue; }
                ++m_filesChecked;
                m_total += bytes;
                std::cout << rel << "\t" << bytes << "\n";
            } else scanOneFile(rel, f, sig, maxDepth, hits);
        }
    } else if (fs::is_regular_file(path, ec)) {

        scanOneFile("", path, sig, maxDepth, hits);
    } else {
        throw std::runtime_error("path is neither a file nor a directory: " + displayPath(path));
    }
    if (m_list) std::cout << "Files: " << m_filesChecked << ", bytes: " << m_total << "\n";
    return hits;
}

void Scanner::scanOneFile(const std::string& label, const std::filesystem::path& diskPath,
                          const std::string& sig, int maxDepth, std::vector<Hit>& hits) {

    std::FILE* f = fopenRB(diskPath);
    if (!f) {
        std::cerr << "error: cannot open file: " << displayPath(diskPath) << "\n";
        ++m_errors;
        return;
    }
    unsigned char head[4] = {0, 0, 0, 0};
    std::size_t got = std::fread(head, 1, 4, f);
    std::fclose(f);

    if (got == 4 && looksLikeZip((const char*)head, 4)) {

        const std::string u8path = displayPath(diskPath);
        mz_zip_archive zip;
        std::memset(&zip, 0, sizeof(zip));
        if (!mz_zip_reader_init_file(&zip, u8path.c_str(), 0)) {
            std::cerr << "error: cannot open archive: " << displayPath(diskPath) << "\n";
            ++m_errors;
            return;
        }
        ReaderGuard guard(zip);
        processEntries(zip, label.empty() ? displayPath(diskPath.filename()) : label, sig, /*level=*/1, maxDepth, hits);
    } else {

        try {
            if (m_list) {
                m_total = std::filesystem::file_size(diskPath);
                std::cout << displayPath(diskPath) << "\t" << m_total << "\n";
                ++m_filesChecked;
                return;
            }
            auto offs = findAllInFile(diskPath, sig, m_blockSize);
            ++m_filesChecked;
            if (!offs.empty()) hits.push_back(Hit{label.empty() ? displayPath(diskPath) : label, offs});
        } catch (const std::exception& e) {
            std::cerr << "error: cannot scan file: " << displayPath(diskPath) << " (" << e.what() << ")\n";
            ++m_errors;
        }
    }
}

void Scanner::processEntries(mz_zip_archive& zip, const std::string& prefix, const std::string& sig,
                             int level, int maxDepth, std::vector<Hit>& hits) {
    mz_uint n = mz_zip_reader_get_num_files(&zip);
    for (mz_uint i = 0; i < n; ++i) {
        if (mz_zip_reader_is_file_a_directory(&zip, i)) continue;

        const mz_uint length = mz_zip_reader_get_filename(&zip, i, nullptr, 0);
        if (!length) { ++m_errors; continue; }
        std::string entryName(length, '\0');
        if (mz_zip_reader_get_filename(&zip, i, entryName.data(), length) != length) {
            ++m_errors;
            continue;
        }
        entryName.resize(length - 1);
        if (entryName.empty()) entryName = "entry_" + std::to_string(i);

        std::string label = prefix.empty() ? entryName : prefix + "!" + entryName;

        if (mz_zip_reader_is_file_encrypted(&zip, i)) {
            std::cerr << "warning: encrypted file skipped: " << label << "\n";
            ++m_errors;
            continue;
        }

        mz_zip_archive_file_stat st;
        std::memset(&st, 0, sizeof(st));
        if (!mz_zip_reader_file_stat(&zip, i, &st)) {
            std::cerr << "error: cannot stat entry: " << label << "\n";
            ++m_errors;
            continue;
        }

        if (m_list) {
            std::cout << label << "\t" << st.m_uncomp_size << "\t" << st.m_comp_size << "\n";
            m_total += st.m_uncomp_size;
            ++m_filesChecked;
            continue;
        }
        if ((std::uint64_t)st.m_uncomp_size > kMaxUncompPerEntry) {
            std::cerr << "warning: zip-bomb protection, entry skipped: " << label
                      << " (uncompressed size " << st.m_uncomp_size << ")\n";
            ++m_errors;
            continue;
        }

        std::vector<char> data((std::size_t)st.m_uncomp_size);
        if (!data.empty()) {
            if (!mz_zip_reader_extract_to_mem_no_alloc(&zip, i, data.data(), data.size(), 0, NULL, 0)) {
                std::cerr << "error: cannot extract entry: " << label << "\n";
                ++m_errors;
                continue;
            }
        }

        ++m_filesChecked;
        auto offs = findAll(std::string_view(data.data(), data.size()), std::string_view(sig));
        if (!offs.empty()) hits.push_back(Hit{label, offs});

        if (level < maxDepth && looksLikeZip(data.data(), data.size())) {
            mz_zip_archive inner;
            std::memset(&inner, 0, sizeof(inner));

            if (!mz_zip_reader_init_mem(&inner, data.data(), data.size(), 0)) {
                std::cerr << "error: cannot open nested archive: " << label << "\n";
                ++m_errors;
                continue;
            }
            ReaderGuard guard(inner);
            processEntries(inner, label, sig, level + 1, maxDepth, hits);
        }
    }
}

}
