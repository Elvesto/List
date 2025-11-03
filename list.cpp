#include "list.h"

#include <stdio.h>
#include <malloc.h>

#include "graph.h"

static const char* dumpFileName = "dump.html"; // FIXME fileName -> куда бля

static FILE* dump = NULL; // FIXME

ListError openDumpFile() {
    dump = fopen(dumpFileName, "w");
    if (dump == NULL) {
        fprintf(stderr, "FILE NO OPEN\n");
        return FILE_DUMP_ERROR;
    }

    return OK;
}

ListError ListInit(List* list, Index_t capacity) {
    if (list == NULL) {
        return NULL_PTR;
    }

    ListError err = OK;
    err = openDumpFile();
    if (err) { return err;}

    list->freeElemIndex = 1;
    list->capacity = MAX(MIN_CAPACITY, capacity); // FIXME если маленький capacity то выставлять каклй то минимальный размер, например 16

    list->elements = (Element*)calloc((uint64_t)list->capacity, sizeof(Element));
    if (list->elements == NULL) { // FIXME может быть стоит выставить тогда capacity = 0
        list->capacity = -1;
        return ALLOCATION_ERROR;
    }

    list->elements[FAKE_ELEM_IDX].data = FAKE_ELEM_IDX; // FIXME const FakeElemIdx = 0
    list->elements[FAKE_ELEM_IDX].next = FAKE_ELEM_IDX;
    list->elements[FAKE_ELEM_IDX].prev = FAKE_ELEM_IDX;

    for (Index_t i = 1; i < list->capacity - 1; i++) {
        list->elements[i].next = i + 1;
        list->elements[i].prev = POISON_IDX;
    }
    list->elements[list->capacity - 1].prev = POISON_IDX;
    list->elements[list->capacity - 1].next = FAKE_ELEM_IDX;

    CHECK_LIST(list);
    return OK;
}

ListError ListDestroy(List* list) {
    ListError err = OK;
    CHECK_LIST(list);

    FREE(list->elements); // FIXME макрос FREE(ptr) free(ptr); ptr = NULL
    list->capacity = -1;
    list->freeElemIndex = POISON_IDX;

    err = closeDumpFile();
    
    return OK;
}

ListError ListInsertAfter(List* list, Value_t element, Index_t num, Index_t* index) {
    ListError err = OK;
    CHECK_LIST(list);

    if (num >= list->capacity) {
        return OUT_OF_RANGE;
    }

    if (list->freeElemIndex == 0) {
        err = ListResize(list, list->capacity * 2);
        if (err) { return err; }
    }
    Index_t newFree = list->elements[list->freeElemIndex].next;
    Index_t newIndex = list->freeElemIndex;
    Index_t tempNext = list->elements[num].next;                    // Запоминаю следующую связь элемента после которого хочу вставить                  |
    list->elements[newIndex].data = element;                        // Заполняю в свободную ячейку элемент                                              |
    list->elements[newIndex].prev = num;                            // Prev вставляемого элемента ссылается на текущий                                  |
    list->elements[newIndex].next = tempNext;                       // Next вставляемого элемента ссылается на следующий после текущего                 |
                                                                    //
    list->elements[num].next = newIndex;                            // Next текущего элемента ссылается на вставляемый элемент                          |
    if (tempNext != FAKE_ELEM_IDX) {
        list->elements[tempNext].prev = newIndex;                   // prev следующего элемента ссылается на индекс нового элемента                     |       Ебал рот я это писать
    } else {
        list->elements[FAKE_ELEM_IDX].prev = newIndex;
    }

    list->freeElemIndex = newFree;                                  // Свободный элемент меняется на следующий                                          |

    if (index) { *index = newIndex; } 
    CHECK_LIST(list);

    // printf("DEBUG: Inserted at %d\n", list->elements[num].next);
    // for (int i = 0; i < list->capacity; i++) {
    //     printf("[%d] data=%d next=%d prev=%d\n",
    //         i, list->elements[i].data,
    //         list->elements[i].next,
    //         list->elements[i].prev);
    // }

    return OK;
} 

ListError ListDeleteAt(List* list, Index_t num) {
    ListError err = OK;
    CHECK_LIST(list);

    list->elements[num].data = POISON;
    list->elements[list->elements[num].prev].next = list->elements[num].next;
    list->elements[list->elements[num].next].prev = list->elements[num].prev;
    list->elements[num].prev = POISON_IDX;
    list->elements[num].next = list->freeElemIndex;
    list->freeElemIndex = num;
    // list->freeEl;
    // list->freeEl = num;

    CHECK_LIST(list);
    return OK;
}

ListError ListVerify(List* list) {
    if (list == NULL) {
        return NULL_PTR;
    }

    if (list->elements == NULL) {
        return ALLOCATION_ERROR;
    }

    if (list->capacity == -1) {
        return DIMENSION_ERROR;
    }

    for (Index_t i = 1; i < list->capacity - 1; i++) {
        Index_t next = list->elements[i].next;
        if (next > list->capacity) {
            return OUT_OF_RANGE;
        }
    }

    return OK;
}

int ListDump(List* list) {
    if (list == NULL) {
        fprintf(stderr, "NULLPTR was passed to the dump\n");
        return -1;
    }
    static int counter = 1;

    fprintf(dump, "<pre>\n");
    fprintf(dump, "<h3> DUMP LIST №%d </h3>\n", counter);
    // fprintf(dump, "LIST [%p]\n", list);
    fprintf(dump, "LIST [%p] data [%p]\n", list, list->elements);
    fprintf(dump, "FREE ELEMENT INDEX - %ld\n", list->freeElemIndex);

    char str[32] = {};
    sprintf(str, "graphs/graph%d.gv", counter);
    GraphCreate(list, str);
    fprintf(dump, "<img src=images/graph%d.png>\n", counter);
    counter++;

    return 0;
}

ListError ListResize(List* list, Index_t newCap) {
    ListError err = OK;
    CHECK_LIST(list);
    
    if (newCap <= list->capacity) {
        printf("Пошел нахуй!\n");
        return OK;
    }

    Element* temp = (Element*)realloc(list->elements, (uint64_t)newCap * sizeof(Element));
    if (temp == NULL) {
        ///ListDestroy(list); // FIXME ээээ бляяя
        return ALLOCATION_ERROR;
    }
    list->elements = temp;

    for (Index_t i = list->capacity; i < newCap - 1; i++) {
        list->elements[i].next = i + 1;
        list->elements[i].prev = POISON_IDX;
        list->elements[i].data = POISON;
    }

    list->elements[newCap - 1].next = list->freeElemIndex;
    list->elements[newCap - 1].prev = POISON_IDX;

    list->freeElemIndex = list->capacity;  
    list->capacity = newCap; // FIXME если не выделилось то не обновлять

    CHECK_LIST(list);
    return OK;
}

ListError closeDumpFile() {
    if (dump != NULL) {
        fclose(dump);
    }

    return OK;
}

const char* errorToString(ListError err) {
    switch(err) {
        case OK:                                return "OK";
        case NULL_PTR:                          return "NULL POINTER has been passed";
        case ALLOCATION_ERROR:                  return "MEMORY ALLOCATION WAS NOT PERFORMED";
        case DIMENSION_ERROR:                   return "ERROR RELATED TO LIST SIZE(CAPCITY)";
        case OUT_OF_RANGE:                      return "ATTEMPT TO ACCESS A NON-EXISTENT ADDRESS";
        case FILE_DUMP_ERROR:                   return "FILE DID NOT OPEN";
        case LINKED_ERROR:                      return "CONNECTIONS DONT MATCH";
        default:                                return "разраб что-то не пофиксил";
    }
}