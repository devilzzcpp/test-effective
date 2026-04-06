#pragma once

#include "parsed_node.h"

#include <string>
#include <vector>

std::vector<ParsedNode> parseTextInputFile(const std::string& path);
