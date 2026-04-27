#include <stdio.h>
#include <malloc.h>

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
    

    REPORT_AND_RETURN(ListInsertAfter(&list, 7, 1, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListInsertAfter(&list, 6, 2, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListDeleteAt(&list, 3));
    ListDump(&list);
    
    REPORT_AND_RETURN(ListInsertAfter(&list, 5, 0, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListInsertAfter(&list, 4, 0, &index));
    ListDump(&list);

    REPORT_AND_RETURN(ListInsertAfter(&list, 3, 0, &index));
    ListDump(&list);

    // REPORT_AND_RETURN(ListInsertAfter(&list, 2, 0, &index));
    // ListDump(&list);

    // REPORT_AND_RETURN(ListInsertAfter(&list, 1, 0, &index));
    // ListDump(&list);

    // REPORT_AND_RETURN(ListDeleteAt(&list, 1));
    // ListDump(&list);

    Linearization(&list);
    ListDump(&list);

    

    ListDestroy(&list);

    return 0;
}