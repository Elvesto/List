#include <stdio.h>

#include "list.h"
#include "graph.h"

int main() {
    if (openDumpFile() != 0) {
        fprintf(stderr, "OPEN DUMP FILE ERROR\n");
        return -1;
    }

    List list = {};
    ListError err = {};
    uint64_t index = 0;
    err = ListInit(&list, 6);
    ERR_OR_LIVE(err);
    ListDump(&list);
    
    err = ListInsertAfter(&list, 42, 0, &index);
    ERR_OR_LIVE(err);
    ListDump(&list);
    
    err = ListInsertAfter(&list, 43, 1, &index);
    ERR_OR_LIVE(err);
    ListDump(&list);

    err = ListInsertAfter(&list, 44, 2, &index);
    ListDump(&list);
    ERR_OR_LIVE(err);

    err = ListDeleteAt(&list, 3);
    ListDump(&list);
    ERR_OR_LIVE(err);
    err = ListInsertAfter(&list, 42, 0, &index);
    ERR_OR_LIVE(err);
    ListDump(&list);
    err = ListInsertAfter(&list, 42, 0, &index);
    ERR_OR_LIVE(err);
    ListDump(&list);
    err = ListInsertAfter(&list, 42, 0, &index);
    ERR_OR_LIVE(err);
    ListDump(&list);
    err = ListInsertAfter(&list, 42, 0, &index);
    ERR_OR_LIVE(err);
    ListDump(&list);
    err = ListInsertAfter(&list, 42, 0, &index);
    ERR_OR_LIVE(err);
    ListDump(&list);

    ListDestroy(&list);
    closeDumpFile();
    return 0;
}