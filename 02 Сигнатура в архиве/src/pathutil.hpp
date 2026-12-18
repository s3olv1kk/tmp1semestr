#pragma once

#include <cstdio>
#include <filesystem>
#include <string>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

namespace sigscan {

inline std::string toUtf8(const std::wstring& s) {
    if (s.empty()) return {};
    int n = WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0, nullptr, nullptr);
    std::string out((size_t)n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, s.c_str(), (int)s.size(), out.data(), n, nullptr, nullptr);
    return out;
}

inline std::string displayPath(const std::filesystem::path& p) { return toUtf8(p.wstring()); }

inline std::string genericDisplay(const std::filesystem::path& p) {
    std::wstring w = p.wstring();
    for (auto& c : w) if (c == L'\\') c = L'/';
    return toUtf8(w);
}

inline std::FILE* fopenRB(const std::filesystem::path& p) {
    std::FILE* f = nullptr;
    const std::wstring w = p.wstring();
    if (_wfopen_s(&f, w.c_str(), L"rb") != 0) return nullptr;
    return f;
}

inline std::FILE* fopenWB(const std::filesystem::path& p) {
    std::FILE* f = nullptr;
    const std::wstring w = p.wstring();
    if (_wfopen_s(&f, w.c_str(), L"wb") != 0) return nullptr;
    return f;
}

}
#else
namespace sigscan {

inline std::string toUtf8(const std::string& s) { return s; }
inline std::string displayPath(const std::filesystem::path& p) { return p.string(); }
inline std::string genericDisplay(const std::filesystem::path& p) { return p.generic_string(); }
inline std::FILE* fopenRB(const std::filesystem::path& p) { return std::fopen(p.string().c_str(), "rb"); }
inline std::FILE* fopenWB(const std::filesystem::path& p) { return std::fopen(p.string().c_str(), "wb"); }

}
#endif
