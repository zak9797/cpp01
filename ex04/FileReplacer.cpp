#include "FileReplacer.hpp"
#include <fstream>
#include <sstream>

FileReplacer::FileReplacer(const std::string& filename, const std::string& s1, const std::string& s2)
    : _filename(filename), _s1(s1), _s2(s2), _error("") {}

static std::string replaceAll(const std::string& text, const std::string& s1, const std::string& s2) {
    if (s1.empty()) return text;
    std::string result;
    size_t pos = 0, prev = 0;
    while ((pos = text.find(s1, prev)) != std::string::npos) {
        result.append(text, prev, pos - prev);
        result.append(s2);
        prev = pos + s1.length();
    }
    result.append(text, prev, std::string::npos);
    return result;
}

bool FileReplacer::process() {
    std::ifstream infile(_filename.c_str());
    if (!infile) {
        _error = "Error: Cannot open input file.";
        return false;
    }
    std::ostringstream buffer;
    buffer << infile.rdbuf();
    std::string content = buffer.str();
    infile.close();

    std::string replaced = replaceAll(content, _s1, _s2);
    std::ofstream outfile((_filename + ".replace").c_str());
    if (!outfile) {
        _error = "Error: Cannot open output file.";
        return false;
    }
    outfile << replaced;
    outfile.close();
    return true;
}

std::string FileReplacer::getError() const {
    return _error;
}
