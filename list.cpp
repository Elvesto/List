#include "list.h"

#include <stdio.h>
#include <malloc.h>

#include "graph.h"

static const char* dumpFileName = "dump.html"; // FIXME fileName -> куда бля

static FILE* dump = NULL; // FIXME

int openDumpFile() {
    dump = fopen(dumpFileName, "w");
    if (dump == NULL) {
        fprintf(stderr, "FILE NO OPEN\n");
        return -1;
    }
    return 0;
}

ListError ListInit(List* list, uint64_t capacity) {
    if (list == NULL) {
        return NULL_PTR;
    }

    list->leftKanar = KANAR;
    list->rightKanar = KANAR;
    list->freeElemIndex = 1;
    list->capacity = MAX(MIN_CAPACITY, capacity); // FIXME если маленький capacity то выставлять каклй то минимальный размер, например 16

    list->elements = (Element*)calloc(list->capacity, sizeof(Element));
    if (list->elements == NULL) { // FIXME может быть стоит выставить тогда capacity = 0
        list->capacity = 0;
        return ALLOCATION_ERROR;
    }

    list->elements[FAKE_ELEM_IDX].data = 0; // FIXME const FakeElemIdx = 0
    list->elements[FAKE_ELEM_IDX].next = 0;
    list->elements[FAKE_ELEM_IDX].prev = 0;

    for (uint64_t i = 1; i < list->capacity - 1; i++) {
        list->elements[i].next = (int)i + 1;
        list->elements[i].prev = -1;
    }
    list->elements[list->capacity - 1].prev = -1;
    list->elements[list->capacity - 1].next = 0;
    
    ListError err = OK;
    CHECK_LIST(list);
    return OK;
}

ListError ListDestroy(List* list) {
    ListError err = OK;
    CHECK_LIST(list);

    FREE(list->elements); // FIXME макрос FREE(ptr) free(ptr); ptr = NULL
    list->capacity = 0;
    list->leftKanar = 0;
    list->rightKanar = 0;
    list->freeElemIndex = -1;
    
    return OK;
}

ListError ListInsertAfter(List* list, int element, uint64_t num, uint64_t* index) {
    ListError err = OK;
    CHECK_LIST(list);

    if (num >= list->capacity) {
        return OUT_OF_RANGE;
    }

    if (list->freeElemIndex == 0) {
            err = ListResize(list, list->capacity * 2);
            if (err) {
                return err;
            }
    }
    int newFree = list->elements[list->freeElemIndex].next;
    int newIndex = list->freeElemIndex;
    int tempNext = list->elements[num].next;                // Запоминаю следующую связь элемента после которого хочу вставить                  |
    /*if (tempNext == list->elements[list->freeElemIndex]) {
        tempNext = 0;
    }*/
    list->elements[newIndex].data = element;            // Заполняю в свободную ячейку элемент                                              |
    list->elements[newIndex].prev = (int)num;                // Prev вставляемого элемента ссылается на текущий                                  |
    list->elements[newIndex].next = tempNext;               // Next вставляемого элемента ссылается на следующий после текущего                 |

    list->elements[num].next = newIndex;                // Next текущего элемента ссылается на вставляемый элемент                          |
    if (tempNext != 0)
        list->elements[tempNext].prev = newIndex;                          // prev следующего элемента ссылается на индекс нового элемента                     |       Ебал рот я это писать

    list->freeElemIndex = newFree;                                 // Свободный элемент меняется на следующий                                          |

    if (index) *index = (uint64_t)newIndex;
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

ListError ListDeleteAt(List* list, uint64_t num) {
    ListError err = OK;
    CHECK_LIST(list);

    list->elements[num].data = POISON;
    list->elements[list->elements[num].prev].next = list->elements[num].next;
    list->elements[list->elements[num].next].prev = list->elements[num].prev;
    list->elements[num].prev = -1;
    list->elements[num].next = list->freeElemIndex;
    list->freeElemIndex = (int)num;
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

    if (list->leftKanar != KANAR || list->rightKanar != KANAR) {
        return INTEGRITY_ERROR;
    }

    if (list->capacity == (uint64_t)-1) {
        return DIMENSION_ERROR;
    }

    return OK;
}

int ListDump(List* list, ListError err) {
    if (list == NULL) {
        fprintf(stderr, "NULLPTR was passed to the dump\n");
        return -1;
    }
    static int counter = 1;

    fprintf(dump, "<pre>\n");
    fprintf(dump, "<h3> DUMP LIST №%d </h3>\n", counter);
    fprintf(dump, "LIST [%p]\n", list);
    char str[32] = {};
    sprintf(str, "graphs/graph%d.gv", counter);
    GraphCreate(list, str);
    fprintf(dump, "<img src=images/graph%d.png>\n", counter);
    counter++;
    return 0;
}

ListError ListResize(List* list, uint64_t newCap) {
    ListError err = OK;
    CHECK_LIST(list);
    
    if (newCap <= list->capacity) {
        printf("Пошел нахуй!\n");
        return OK;
    }

    Element* temp = (Element*)realloc(list->elements, newCap * sizeof(Element));
    if (temp == NULL) {
        ///ListDestroy(list); // FIXME ээээ бляяя
        return ALLOCATION_ERROR;
    }
    list->elements = temp;
    
    for (uint64_t i = list->capacity; i < newCap - 1; i++) {
        list->elements[i].next = (int)i + 1;
        list->elements[i].prev = -1;
        list->elements[i].data = 0;
    }

    list->elements[newCap - 1].next = list->freeElemIndex;
    list->elements[newCap - 1].prev = -1;
    list->freeElemIndex = (int)list->capacity;  
    list->capacity = newCap; // FIXME если не выделилось то не обновлять

    CHECK_LIST(list);
    return OK;
}

int closeDumpFile() {
    if (dump != NULL) {
        fclose(dump);
    }
    return 0;
}