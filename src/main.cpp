#include <iostream>
#include <string>

#include "codec/binary_serializer.h"
#include "core/list_builder.h"
#include "input/text_parser.h"
#include "utils/list_utils.h"

int main(int argc, char* argv[]) {
    const std::string inputPath = (argc >= 2) ? argv[1] : "inlet.in";
    const std::string outputPath = (argc >= 3) ? argv[2] : "outlet.out";

    try {
        const auto parsed = parseTextInputFile(inputPath);
        auto list = buildListFromParsed(parsed);

        serializeListToBinary(list, outputPath);
        std::cout << "Serialized successfully: " << outputPath << '\n';

        freeList(list);
        return 0;
    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }
}