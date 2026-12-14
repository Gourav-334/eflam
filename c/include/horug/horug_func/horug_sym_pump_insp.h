/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_SYM_PUMP_INSP_H
    #define HORUG_SYM_PUMP_INSP_H





/* Including required headers. */

#include "../horug_elem/horug_state.h"
#include "../horug_elem/horug_unit.h"

#include <stdbool.h>            // To use boolean return type.










/* Used for checking if a supplied symbol already exists & adding if not. */

bool horug_sym_pump_insp(
    horug *target_horug,                        // Target HORUG
    int cur_state_index,                    // Relative index of current state
    char *sym,                              // String representing symbol
    int *total_sym,                         // Count of total symbols for the transition
    bool debug                              // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif