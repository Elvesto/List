#ifndef GRAPH_H_
#define GRAPH_H_

#include <stdio.h>

#include "list.h"

// static const char* outGraph = "images/graph.png";
const unsigned SIZE_STR_COMPILE_COMMAND = 128;

int GraphCreate(List* list, char* graphName);

int createNode(List* list, FILE* f);

int createConnection(List* list, FILE* f);

#endif // GRAPH_H_