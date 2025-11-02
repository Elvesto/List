#ifndef LIST_H_
#define LIST_H_

#include <stdint.h>
#include <stddef.h>

// FIXME huina
#define CHECK_LIST(list) \
err = ListVerify(list); \
if (err) { return err; }

#define FREE(ptr) free(ptr); ptr = NULL;

#define MAX(a, b) (a) < (b) ? (b) : (a)

#define ERR_OR_LIVE(a) if (a) {return a;}

const uint64_t KANAR = 0xDADA;
const uint64_t POISON = 0xFADED;
const uint64_t MIN_CAPACITY = 6;
const int FAKE_ELEM_IDX = 0;

typedef int Index_t;
typedef int Value_t;

// FIXME int -> typedef list_value_t
// NOTE int -> typedef list_index_t
struct Element {
    Value_t data;
    Index_t next;
    Index_t prev;
};

struct List {
    int leftKanar;
    uint64_t capacity; // FIXME size_t
    int freeElemIndex; // FIXME free elem index
    Element* elements;
    int rightKanar;
};

enum ListError {
    OK,
    NULL_PTR,
    ALLOCATION_ERROR,
    INTEGRITY_ERROR,
    DIMENSION_ERROR,
    OUT_OF_RANGE,

};

int openDumpFile();

ListError ListInit(List* list, uint64_t capacity);

ListError ListDestroy(List* list);

ListError ListInsertAfter(List* list, int element, uint64_t num, uint64_t* index);

ListError ListDeleteAt(List* list, uint64_t num); // FIXME delete at

ListError ListVerify(List* list);

int ListDump(List* list, ListError err = OK);

ListError ListResize(List* list, uint64_t newCap);

int closeDumpFile();

#endif // LIST_H_ //  FIXME не забываем