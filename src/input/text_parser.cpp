#include "text_parser.h"

#include <fstream>
#include <stdexcept>
#include <string>

static constexpr std::size_t MAX_NODES    = 1'000'000;
static constexpr std::size_t MAX_DATA_LEN = 1000;

//парсит одну строку формата "<data>;<rand_index>".
//разделитель — последний ';', чтобы ';' мог быть внутри data.
static ParsedNode parseLine(const std::string& line, std::size_t lineNum) {
    const auto sep = line.rfind(';');
    if (sep == std::string::npos) {
        throw std::runtime_error(
            "line " + std::to_string(lineNum) + ": missing ';' separator");
    }

    std::string data = line.substr(0, sep);
    if (data.size() > MAX_DATA_LEN) {
        throw std::runtime_error(
            "line " + std::to_string(lineNum) + ": data exceeds 1000 characters");
    }

    const std::string tail = line.substr(sep + 1);
    if (tail.empty()) {
        throw std::runtime_error(
            "line " + std::to_string(lineNum) + ": rand_index is missing");
    }

    std::size_t pos = 0;
    int32_t randIndex = 0;
    try {
        const long long val = std::stoll(tail, &pos);
        if (pos != tail.size()) {
            throw std::invalid_argument("trailing chars");
        }
        if (val < -1 || val > static_cast<long long>(MAX_NODES - 1)) {
            throw std::out_of_range("value out of range");
        }
        randIndex = static_cast<int32_t>(val);
    } catch (const std::invalid_argument&) {
        throw std::runtime_error(
            "line " + std::to_string(lineNum) + ": rand_index is not a number");
    } catch (const std::out_of_range&) {
        throw std::runtime_error(
            "line " + std::to_string(lineNum) + ": rand_index out of range");
    }

    return ParsedNode{std::move(data), randIndex};
}

std::vector<ParsedNode> parseTextInputFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) {
        throw std::runtime_error("cannot open input file: " + path);
    }

    std::vector<ParsedNode> result;
    std::string line;
    std::size_t lineNum = 0;

    while (std::getline(file, line)) {
        ++lineNum;

        //нормализация \r\n (Windows)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        //пропускаем пустые строки
        if (line.empty()) {
            continue;
        }

        if (result.size() >= MAX_NODES) {
            throw std::runtime_error("exceeded maximum node count (10^6)");
        }

        result.push_back(parseLine(line, lineNum));
    }

    return result;
}
