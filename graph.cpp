#include "graph.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "list.h"

int GraphCreate(List* list, char* dotName) {
    // FIXME assert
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


    char str[100] = {};
    sprintf(str, "dot -Tpng %s -o images/graph%d.png", dotName, counter++);

    fclose(dotFile);

    system(str); // FIXME const тмя файла

    return 0;
}

int createNode(List* list, FILE* f) {
    assert(list);
    assert(f);

    for (int i = 0; i < (int)list->capacity; i++) {
        fprintf(f, "\tnode%d [label=\"Element %d\\n data %d\\n next %d\\n prev %d\"];\n", i, i, (list->elements[i]).data, (list->elements[i]).next, (list->elements[i]).prev);
    }
    fprintf(f, "\tfree [label=\"Element Free\\n data %d\"];\n", list->freeElemIndex);

    fprintf(f, "\n\n");

    return 0;
}

int createConnection(List* list, FILE* f) {
    assert(list);
    assert(f);

    for (int i = 0; i < (int)list->capacity - 1; i++) {
        fprintf(f, "\tnode%d -> node%d [style=invis];\n", i, i+1);
    }

    for (int i = 0; i < (int)list->capacity; i++) {
        fprintf(f, "\tnode%d -> node%d [color=blue];\n", i, list->elements[i].next);
    }
    fprintf(f, "\tfree -> node%d [color=red];\n", list->freeElemIndex);

    fprintf(f, "\n\n");

    for (int i = 0; i < (int)list->capacity; i++) {
        if (list->elements[i].prev != -1) {
                fprintf(f, "\tnode%d -> node%d [color=green];\n", i, list->elements[i].prev);
        }
    }

    return 0;
}