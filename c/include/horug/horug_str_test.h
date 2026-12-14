/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_STR_TESTER_H
    #define HORUG_STR_TESTER_H





/* Including required headers. */

#include "horug_elem/horug_unit.h"
#include "horug_elem/horug_state.h"
#include "horug_log/horug_log_ll.h"

#include <stdbool.h>            // To direct debug requests specifically










/* Passes a string through HORUG byte processor to check where it stops. */

horug_state *horug_str_test(
    horug target_horug,             // Target HORUG
    char *symbols[],                // Array of strings
    int total_sym,                  // Total number of strings
    horug_log_ll *log_tape,         // Log tape linked list
    bool debug                      // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif