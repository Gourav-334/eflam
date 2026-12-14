/* Guard macros to avoid multiple inclusion. */

#ifndef HORUG_ADD_SYM_H
    #define HORUG_ADD_SYM_H





/* Including required headers. */

#include "horug_map_ll.h"
#include "horug_map_node.h"

#include <stdbool.h>            // To enable debugging options










/* Adds a node with symbol to the HORUG map. */

horug_map_node *horug_add_sym(
    horug_map_ll *map,            // Address to HORUG map linked list
    char *sym,                  // Symbol string to add
    bool debug                  // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif