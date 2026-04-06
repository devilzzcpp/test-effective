#include "binary_serializer.h"

#include <stdexcept>

void serializeListToBinary(const ListView& list, const std::string& outputPath) {
    (void)list;
    (void)outputPath;
    throw std::runtime_error("serializeListToBinary: not implemented yet");
}

ListView deserializeListFromBinary(const std::string& inputPath) {
    (void)inputPath;
    throw std::runtime_error("deserializeListFromBinary: not implemented yet");
}
