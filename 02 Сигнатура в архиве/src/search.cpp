#include "search.hpp"

#include "pathutil.hpp"

#include <algorithm>
#include <cstdio>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <vector>

namespace sigscan {

std::vector<std::size_t> findAll(std::string_view haystack, std::string_view needle) {
    std::vector<std::size_t> offsets;
    if (needle.empty() || haystack.size() < needle.size()) return offsets;

    std::boyer_moore_horspool_searcher searcher(needle.begin(), needle.end());

    auto it = haystack.begin();
    const auto end = haystack.end();
    while (it != end) {
        auto found = std::search(it, end, searcher);
        if (found == end) break;
        offsets.push_back(static_cast<std::size_t>(found - haystack.begin()));
        it = found + 1;
    }
    return offsets;
}

std::vector<std::size_t> findAllInFile(const std::filesystem::path& path, std::string_view sig,
                                        std::size_t blockSize) {
    if (blockSize == 0) blockSize = 65536;
    const std::size_t m = sig.size();
    std::vector<std::size_t> offsets;
    if (m == 0) return offsets;

    std::FILE* in = fopenRB(path);
    if (!in) throw std::runtime_error("не удалось открыть файл: " + displayPath(path));

    const std::size_t overlap = m - 1;
    std::vector<char> carry;
    std::vector<char> chunk(blockSize);
    std::size_t filePos = 0;

    while (true) {
        const std::size_t got = std::fread(chunk.data(), 1, blockSize, in);
        if (got == 0) {
            const bool bad = std::ferror(in) != 0;
            std::fclose(in);
            if (bad) throw std::runtime_error("не удалось прочитать файл: " + displayPath(path));
            break;
        }
        const std::size_t n = got;

        const std::size_t windowBase = filePos - carry.size();
        std::vector<char> window;
        window.reserve(carry.size() + n);
        window.insert(window.end(), carry.begin(), carry.end());
        window.insert(window.end(), chunk.begin(),
                     chunk.begin() + static_cast<std::ptrdiff_t>(n));

        for (std::size_t o : findAll(std::string_view(window.data(), window.size()), sig))
            offsets.push_back(windowBase + o);

        filePos += n;
        const std::size_t keep = overlap < window.size() ? overlap : window.size();
        carry.assign(window.end() - static_cast<std::ptrdiff_t>(keep), window.end());
    }
    return offsets;
}

}
