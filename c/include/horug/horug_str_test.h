/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_STR_TESTER_H
    #define HORUG_STR_TESTER_H





/* Including required headers. */

#include "horug_elem/horug_unit.h"
#include "horug_elem/horug_state.h"

#include <stdbool.h>            // To direct debug requests specifically










/* Passes a string through HORUG byte processor to check where it stops. */

horug_state *horug_str_test(
    horug target_horug,                 // Target HORUG
    char *symbols[],                // Array of strings
    int total_sym,                  // Total number of strings
    bool debug                      // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif