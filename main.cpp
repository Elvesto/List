#include <stdio.h>

#include "list.h"
#include "graph.h"

int main() {
    ListError err = {};

    List list = {};
    Index_t index = 0;

    REPORT_AND_RETURN(ListInit(&list, 6));
    ListDump(&list);    
    
    REPORT_AND_RETURN(ListInsertAfter(&list, 42, 0, &index));
    ListDump(&list);
    

    REPORT_AND_RETURN(ListInsertAfter(&list, 43, 1, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListInsertAfter(&list, 44, 2, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListDeleteAt(&list, 3));
    ListDump(&list);
    
    REPORT_AND_RETURN(ListInsertAfter(&list, 42, 0, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListInsertAfter(&list, 42, 0, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListInsertAfter(&list, 42, 0, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListInsertAfter(&list, 42, 0, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListInsertAfter(&list, 42, 0, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListDeleteAt(&list, 1));
    ListDump(&list);

    ListDestroy(&list);

    return 0;
}