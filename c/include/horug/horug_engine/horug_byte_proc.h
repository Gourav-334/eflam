/* Setting guards to avoid multiple inclusions. */

#ifndef HORUG_MACHINE_H
    #define HORUG_MACHINE_H

#define CANCEL_STATE -999





/* List of included headers. */

#include "../horug_elem/horug_unit.h"

#include <stdbool.h>        // For using `bool` keyword.










/* Checks the HORUG as per user given rules. */

int horug_byte_proc(
    horug *target_horug,            // Address to target HORUG structure
    char *filepath,             // Name of the particular file/ its path
    char *fstream,              // Pointer to fstream containing HORUG rules
    bool debug                  // Tells if debugging logs are required
);










/* Closing guard macros. */

#endif