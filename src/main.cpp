#include <iostream>
#include <string>

#include "codec/binary_serializer.h"
#include "core/list_builder.h"
#include "input/text_parser.h"
#include "utils/list_utils.h"

int main(int argc, char* argv[]) {
    const std::string inputPath  = (argc >= 2) ? argv[1] : "inlet.in";
    const std::string outputPath = (argc >= 3) ? argv[2] : "outlet.out";

    try {
        //парсинг текстового файла
        const auto parsed = parseTextInputFile(inputPath);
        std::cout << "Nodes read: " << parsed.size() << '\n';

        //построение списка
        auto list = buildListFromParsed(parsed);

        //сериализация
        serializeListToBinary(list, outputPath);
        std::cout << "Serialized to: " << outputPath << '\n';

        //Round-trip проверка
        auto restored = deserializeListFromBinary(outputPath);
        if (!areListsEquivalent(list, restored)) {
            std::cerr << "Round-trip check FAILED\n";
            freeList(restored);
            freeList(list);
            return 1;
        }
        std::cout << "Round-trip OK\n";

        freeList(restored);
        freeList(list);
        return 0;

    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << '\n';
        return 1;
    }
}