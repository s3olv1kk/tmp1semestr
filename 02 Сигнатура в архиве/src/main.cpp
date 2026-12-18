#include "scanner.hpp"

#include "pathutil.hpp"

#include <chrono>
#include <fstream>
#include <set>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

void printUsage(const std::string& prog) {
    std::cout <<
        "sigscan - поиск сигнатуры в файлах и ZIP-архивах (включая вложенные).\n"
        "\n"
        "Использование:\n"
        "  " << prog << " <path> [options]\n"
        "\n"
        "Аргументы:\n"
        "  <path>          файл, каталог или ZIP-архив для сканирования.\n"
        "\n"
        "Опции:\n"
        "  --sig <s>       сигнатура (по умолчанию: TMP{VIRUS}); также --sig=<s>.\n"
        "  --db <file>     база UTF-8, формат строк имя=образец. Вместо --sig.\n"
        "  --depth <n>     максимальное число уровней архивов (по умолчанию: 3); также --depth=<n>.\n"
        "  --report <f>    записать результаты в CSV-файл f; также --report=<f>.\n"
        "  --list          список файлов и размеров (для ZIP также сжатый размер).\n"
        "  -h, --help      эта справка.\n"
        "\n"
        "Коды возврата:\n"
        "  0 - сигнатура не найдена; 1 - найдена; 2 - ошибка (аргументы/путь).\n"
        "\n"
        "Формат строк результата (консоль и отчёт): <path>;<offset1> <offset2> ...\n";
}

bool parseInt(const std::string& s, int& out) {
    try {
        size_t pos = 0;
        int v = std::stoi(s, &pos);
        if (pos != s.size()) return false;
        out = v;
        return true;
    } catch (...) {
        return false;
    }
}

int run(const std::vector<std::string>& args, const std::vector<std::wstring>& wargs) {
    std::string sig = "TMP{VIRUS}";
    int depth = 3;
    bool list = false, explicitSig = false;
    std::filesystem::path db;
    bool help = false;
    bool tooMany = false;
    std::filesystem::path target;
    std::filesystem::path reportPath;

    const std::string prog = args.empty() ? "sigscan" : args[0];

    auto pathAt = [&](size_t i, size_t narrowPos) -> std::filesystem::path {
#ifdef _WIN32
        if (!wargs.empty()) return std::filesystem::path(wargs[i].substr(narrowPos));
#endif
        return std::filesystem::path(args[i].substr(narrowPos));
    };

    for (size_t i = 1; i < args.size(); ++i) {
        const std::string& a = args[i];
        if (a == "--db") {
            if (++i >= args.size() || args[i].empty()) { std::cerr << "error: missing database\n"; return 2; }
            db=pathAt(i,0);
        } else if (a == "--list") list = true;
        else if (a == "-h" || a == "--help") {
            help = true;
        } else if (a == "--sig") {
            if (++i >= args.size()) { std::cerr << "error: option --sig requires a value\n"; return 2; }
            explicitSig=true; sig = args[i];
        } else if (a.rfind("--sig=", 0) == 0) {
            explicitSig=true; sig = a.substr(6);
        } else if (a == "--depth") {
            if (++i >= args.size()) { std::cerr << "error: option --depth requires a value\n"; return 2; }
            if (!parseInt(args[i], depth)) { std::cerr << "error: --depth requires an integer\n"; return 2; }
        } else if (a.rfind("--depth=", 0) == 0) {
            if (!parseInt(a.substr(8), depth)) { std::cerr << "error: --depth requires an integer\n"; return 2; }
        } else if (a == "--report") {
            if (++i >= args.size()) { std::cerr << "error: option --report requires a value\n"; return 2; }
            reportPath = pathAt(i, 0);
        } else if (a.rfind("--report=", 0) == 0) {
            reportPath = pathAt(i, 9);
        } else if (!a.empty() && a[0] == '-') {
            std::cerr << "error: unknown option: " << a << "\n";
            printUsage(prog);
            return 2;
        } else if (target.empty()) {
            target = pathAt(i, 0);
        } else {
            tooMany = true;
        }
    }

    if (help) { printUsage(prog); return 0; }
    if (tooMany || target.empty()) {
        if (tooMany) std::cerr << "error: too many arguments\n";
        else std::cerr << "error: no path specified\n";
        printUsage(prog);
        return 2;
    }
    if (sig.empty()) {
        std::cerr << "error: empty signature\n";
        return 2;
    }

    if (depth < 1 || depth > 64) { std::cerr << "error: depth must be 1..64\n"; return 2; }
    if (!reportPath.empty()) {
        std::error_code ec;
        if (std::filesystem::equivalent(target, reportPath, ec)) {
            std::cerr << "error: report would overwrite input\n"; return 2;
        }
    }
    std::vector<std::pair<std::string,std::string>> patterns;
    if (db.empty()) patterns.emplace_back("",sig);
    else {
        std::error_code ec;
        if (explicitSig || list || (!reportPath.empty() && std::filesystem::equivalent(db,reportPath,ec))) {
            std::cerr<<"error: conflicting options for --db\n"; return 2;
        }
        std::ifstream input(db,std::ios::binary);
        if (!input) { std::cerr<<"error: cannot open database\n"; return 2; }
        std::set<std::string> names;
        std::string row;
        int n=0;
        while (std::getline(input,row)) {
            ++n;
            if (n==1 && row.rfind("\xEF\xBB\xBF",0)==0) row.erase(0,3);
            if (!row.empty() && row.back()=='\r') row.pop_back();
            if (row.empty() || row[0]=='#') continue;
            const auto eq=row.find('=');
            auto name=row.substr(0,eq);
            if (eq==std::string::npos || eq==0 || eq+1==row.size() ||
                name.find(';')!=std::string::npos || !names.insert(name).second) {
                std::cerr<<"error: invalid database row "<<n<<"\n"; return 2;
            }
            patterns.emplace_back(name,row.substr(eq+1));
        }
        if (input.bad() || patterns.empty()) { std::cerr<<"error: bad database\n"; return 2; }
    }
    const auto t0=std::chrono::steady_clock::now();
    std::vector<std::string> lines;
    std::set<std::string> matched;
    std::size_t totalHits=0,files=0,errors=0;
    try {

        for (const auto& entry:patterns) {
            sigscan::Scanner scanner(65536,list);
            auto hits=scanner.scanPath(target,entry.second,depth);
            if (list) return scanner.errors() ? 2 : 0;
            if (scanner.filesChecked()>files) files=scanner.filesChecked();
            if (scanner.errors()>errors) errors=scanner.errors();
            for (const auto& item:hits) {
                std::string line=item.path+";";
                if (!db.empty()) line+=entry.first+";";
                for (std::size_t i=0;i<item.offsets.size();++i) {
                    if (i) line+=' ';
                    line+=std::to_string(item.offsets[i]);
                }
                lines.push_back(line);
                matched.insert(item.path);
                totalHits+=item.offsets.size();
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << "\n";
        return 2;
    }
    auto ms=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-t0).count();
    for (const auto& l : lines) std::cout << l << "\n";

    std::cout << "--- scan statistics ---\n"
              << "files checked: " << files << "\n"
              << "infected files: " << matched.size() << "\n"
              << "total hits: " << totalHits << "\n"
              << "errors: " << errors << "\n"
              << "scan time: " << ms << " ms\n";

    if (!reportPath.empty()) {
        std::FILE* f = sigscan::fopenWB(reportPath);
        if (!f) {
            std::cerr << "error: cannot write report: " << sigscan::displayPath(reportPath) << "\n";
            return 2;
        } else {
            for (const auto& l : lines) {
                std::fwrite(l.data(), 1, l.size(), f);
                std::putc('\n', f);
            }
            bool bad = std::ferror(f) != 0;
            if (std::fclose(f) != 0 || bad) {
                std::cerr << "error: failed writing report: " << sigscan::displayPath(reportPath) << "\n";
                return 2;
            }
        }
    }

    if (!matched.empty()) return 1;
    return errors > 0 ? 2 : 0;
}

}

#ifdef _WIN32
int wmain(int argc, wchar_t** argvw) {
    SetConsoleOutputCP(CP_UTF8);
    std::vector<std::string> args;
    std::vector<std::wstring> wargs;
    args.reserve((size_t)argc);
    wargs.reserve((size_t)argc);
    for (int i = 0; i < argc; ++i) {
        wargs.emplace_back(argvw[i]);
        args.push_back(sigscan::toUtf8(wargs.back()));
    }
    return run(args, wargs);
}
#else
int main(int argc, char** argv) {
    std::vector<std::string> args;
    std::vector<std::wstring> noW;
    for (int i = 0; i < argc; ++i) args.emplace_back(argv[i]);
    return run(args, noW);
}
#endif
