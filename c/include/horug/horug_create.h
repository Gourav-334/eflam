/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_CREATE_H
    #define HORUG_CREATE_H





/* Including required headers. */

#include "horug_elem/horug_unit.h"

#include <stdbool.h>        // For using boolean parameters in function.










/* Used for loading contents of target EFLAM files into the buffer. */

bool horug_create(
    horug *target_horug,        // Target HORUG for loading the language.
    char *filepaths[],      // Array of file paths passed linearly.
    int file_count,         // Total number of files connected to connector file.
    bool debug              // Debugging option for getting runtime information.
);










/* Closing guard macros. */

#endif