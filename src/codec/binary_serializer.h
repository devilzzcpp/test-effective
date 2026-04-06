#pragma once

#include "../model/list_node.h"

#include <string>

void serializeListToBinary(const ListView& list, const std::string& outputPath);
ListView deserializeListFromBinary(const std::string& inputPath);
