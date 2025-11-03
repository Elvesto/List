#ifndef LIST_H_
#define LIST_H_

#include <stdint.h>
#include <stddef.h>

// FIXME huina
#define CHECK_LIST(list) \
err = ListVerify(list); \
if (err) { return err; }

#define FREE(ptr) do { free(ptr); ptr = NULL; } while(0)

#define MAX(a, b) (a) < (b) ? (b) : (a)

#define REPORT_AND_RETURN(a) do { \
    err = a; \
    if (err) {\
        printf("%s\n", errorToString(err));\
        printf("file:line - %s:%d, func - %s\n", __FILE__, __LINE__, __FUNCTION__); \
        return err;\
        } \
} while (0)

typedef int64_t Index_t;
typedef int64_t Value_t;

const Value_t POISON = 0xFADED;
const Index_t MIN_CAPACITY = 6;
const Index_t FAKE_ELEM_IDX = 0;
const Index_t POISON_IDX = -1;

// FIXME int -> typedef list_value_t
// NOTE int -> typedef list_index_t
struct Element {
    Value_t data;
    Index_t next;
    Index_t prev;
};

struct List {
    Index_t capacity; // FIXME size_t
    Index_t freeElemIndex; // FIXME free elem index
    Element* elements;
};

enum ListError {
    OK,
    NULL_PTR,
    ALLOCATION_ERROR,
    DIMENSION_ERROR,
    OUT_OF_RANGE,
    FILE_DUMP_ERROR,
    LINKED_ERROR,
};

ListError openDumpFile();

ListError ListInit(List* list, Index_t capacity);

ListError ListDestroy(List* list);

ListError ListInsertAfter(List* list, Value_t element, Index_t num, Index_t* index);

ListError ListDeleteAt(List* list, Index_t num); // FIXME delete at

ListError ListVerify(List* list);

int ListDump(List* list);

ListError ListResize(List* list, Index_t newCap);

ListError closeDumpFile();

const char* errorToString(ListError err);

#endif // LIST_H_ //  FIXME не забываем