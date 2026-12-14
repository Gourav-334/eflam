/* Guard macros to avoid multiple inclusion. */

#ifndef HORUG_OTHER_SYM_INSP_H
    #define HORUG_OTHER_SYM_INSP_H





/* Including required headers. */

#include "../horug_elem/horug_state.h"
#include "../horug_elem/horug_unit.h"

#include <stdbool.h>                // To use boolean return type in functions










/* Sets transition to a state for the remaining symbols. */

bool horug_other_sym_insp (
    horug *target_horug,                    // Target HORUG
    int cur_state_index,                // Relative index of current state
    char *trans_state_name,             // Name of transition state
    bool debug                          // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif