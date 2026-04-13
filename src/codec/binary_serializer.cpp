#include "binary_serializer.h"
#include "binary_format.h"
#include "../core/list_builder.h"
#include "../utils/list_utils.h"

#include <fstream>
#include <stdexcept>
#include <unordered_map>
#include <vector>

//писать uint32_t как 4 байта в бинарном виде
static void writeU32(std::ostream& out, uint32_t v) {
    out.write(reinterpret_cast<const char*>(&v), sizeof(v));
    if (!out) throw std::runtime_error("write error (uint32)");
}

//писать int32_t как 4 байта в бинарном виде
static void writeI32(std::ostream& out, int32_t v) {
    out.write(reinterpret_cast<const char*>(&v), sizeof(v));
    if (!out) throw std::runtime_error("write error (int32)");
}

//читать uint32_t из бинарного потока
static uint32_t readU32(std::istream& in, const char* field) {
    uint32_t v = 0;
    in.read(reinterpret_cast<char*>(&v), sizeof(v));
    if (!in) throw std::runtime_error(std::string("read error: ") + field);
    return v;
}

//читать int32_t из бинарного потока
static int32_t readI32(std::istream& in, const char* field) {
    int32_t v = 0;
    in.read(reinterpret_cast<char*>(&v), sizeof(v));
    if (!in) throw std::runtime_error(std::string("read error: ") + field);
    return v;
}


void serializeListToBinary(const ListView& list, const std::string& outputPath) {
    std::ofstream out(outputPath, std::ios::binary);
    if (!out) {
        throw std::runtime_error("cannot open output file: " + outputPath);
    }

    //заголовок
    out.write(binary_format::MAGIC, sizeof(binary_format::MAGIC));
    writeU32(out, binary_format::VERSION);
    writeU32(out, static_cast<uint32_t>(list.count));

    if (list.count == 0) return;

    const auto nodes = collectNodesInOrder(list);

    //map node* -> index для rand
    std::unordered_map<const ListNode*, uint32_t> ptrToIdx;
    ptrToIdx.reserve(nodes.size());
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        ptrToIdx[nodes[i]] = static_cast<uint32_t>(i);
    }

    //записываем узлы
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        const ListNode* node = nodes[i];
        const uint32_t dataLen = static_cast<uint32_t>(node->data.size());
        writeU32(out, dataLen);
        if (dataLen > 0) {
            out.write(node->data.data(), dataLen);
            if (!out) throw std::runtime_error("write error (data)");
        }
        const int32_t randIdx = (node->rand == nullptr)
            ? -1
            : static_cast<int32_t>(ptrToIdx.at(node->rand));
        writeI32(out, randIdx);
    }
}


ListView deserializeListFromBinary(const std::string& inputPath) {
    std::ifstream in(inputPath, std::ios::binary);
    if (!in) {
        throw std::runtime_error("cannot open binary file: " + inputPath);
    }

    //проверяем magic
    char magic[4]{};
    in.read(magic, sizeof(magic));
    if (!in) throw std::runtime_error("read error: magic");
    if (magic[0] != binary_format::MAGIC[0] ||
        magic[1] != binary_format::MAGIC[1] ||
        magic[2] != binary_format::MAGIC[2] ||
        magic[3] != binary_format::MAGIC[3]) {
        throw std::runtime_error("invalid file format (bad magic)");
    }

    const uint32_t version = readU32(in, "version");
    if (version != binary_format::VERSION) {
        throw std::runtime_error(
            "unsupported version: " + std::to_string(version));
    }

    const uint32_t count = readU32(in, "count");
    if (count == 0) return ListView{};

    //читаем записи в промежуточный массив
    std::vector<ParsedNode> parsed(count);
    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t dataLen = readU32(in, "dataLen");
        if (dataLen > binary_format::MAX_DATA_LEN) {
            throw std::runtime_error(
                "node " + std::to_string(i) + ": data length exceeds limit");
        }
        parsed[i].data.resize(dataLen);
        if (dataLen > 0) {
            in.read(parsed[i].data.data(), dataLen);
            if (!in) throw std::runtime_error("read error: data at node " + std::to_string(i));
        }
        parsed[i].randIndex = readI32(in, "randIndex");
    }

    //строим список тем же builder
    return buildListFromParsed(parsed);
}
