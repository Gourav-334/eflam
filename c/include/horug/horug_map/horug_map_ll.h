/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_MAP_LL_H
    #define HORUG_MAP_LL_H





/* Including required headers. */

#include "horug_map_node.h"










/* Linked list that maps HORUG transitions. */

typedef struct horug_map_ll {
    horug_map_node *head;         // Pointer to head of linked list
    horug_map_node *tail;         // Pointer to tail of linked list
    int total_nodes;              // Total count of nodes
} horug_map_ll;










/* Closing guard macros. */

#endif