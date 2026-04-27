#include "graph.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "list.h"

int GraphCreate(List* list, char* dotName) {
    // ХУЙНЯ, ПЕРЕДЕЛЫВАЙ assert
    assert(list);
    assert(list->elements);
    assert(dotName);

    static int counter = 1;

    FILE* dotFile = fopen(dotName, "w");
    if (dotFile == NULL) {
        fprintf(stderr, "Graph not created\n");
        return -1;
    }

    fprintf(dotFile, "digraph gh {\n");
    fprintf(dotFile, "graph [rankdir=LR];\n");
    
    createNode(list, dotFile);

    createConnection(list, dotFile);

    fprintf(dotFile, "}\n");

    fclose(dotFile);

    char dotCompileStr[SIZE_STR_COMPILE_COMMAND] = {};
    snprintf(dotCompileStr, SIZE_STR_COMPILE_COMMAND, "dot -Tpng %s -o images/graph%d.png", dotName, counter++);

    system(dotCompileStr); // ХУЙНЯ, ПЕРЕДЕЛЫВАЙ const тмя файла

    return 0;
}

int createNode(List* list, FILE* graphFile) {
    assert(list);
    assert(graphFile);

    for (Index_t i = 0; i < list->capacity; i++) {
        fprintf(graphFile, "\tnode%ld [label=\"Element %ld\\n ", i, i);
        if (list->elements[i].prev == -1) {
            fprintf
            (
                graphFile, 
                "next %ld\\n\"];\n", 
                (list->elements[i]).next
            );
        } else {
            fprintf
            (
                graphFile, 
                "data %ld\\n next %ld\\n prev %ld\"];\n", 
                (list->elements[i]).data, (list->elements[i]).next, (list->elements[i]).prev
            );
        }
    }
    fprintf(graphFile, "\tfree [label=\"Element Free\\n data %ld\"];\n", list->freeElemIndex);

    fprintf(graphFile, "\n\n");

    return 0;
}

int createConnection(List* list, FILE* f) {
    assert(list);
    assert(f);

    for (Index_t i = 0; i < list->capacity - 1; i++) {
        fprintf(f, "\tnode%ld -> node%ld [style=invis];\n", i, i+1);
    }

    for (Index_t i = 0; i < list->capacity; i++) {
        fprintf(f, "\tnode%ld -> node%ld [color=blue];\n", i, list->elements[i].next);
    }
    fprintf(f, "\tfree -> node%ld [color=red];\n", list->freeElemIndex);

    fprintf(f, "\n\n");

    for (Index_t i = 0; i < list->capacity; i++) {
        if (list->elements[i].prev != -1) {
                fprintf(f, "\tnode%ld -> node%ld [color=green];\n", i, list->elements[i].prev);
        }
    }

    return 0;
}