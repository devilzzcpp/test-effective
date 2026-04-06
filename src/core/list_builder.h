#pragma once

#include "../input/parsed_node.h"
#include "../model/list_node.h"

#include <vector>

ListView buildListFromParsed(const std::vector<ParsedNode>& parsedNodes);
