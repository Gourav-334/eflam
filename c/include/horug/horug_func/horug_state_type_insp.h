/* Guard macros to avoid multiple inclusion. */

#ifndef HORUG_STATE_TYPE_INSP_H
    #define HORUG_STATE_TYPE_INSP_H





/* Including required headers. */

#include "../horug_elem/horug_state.h"
#include "../horug_elem/horug_unit.h"

#include <stdbool.h>            // To return boolean results for functions.










/* Used for checking if the state types are valid, and add valid ones. */

bool horug_state_type_insp(
    horug *target_horug,                        // Target HORUG
    int cur_state_index,                    // Relative index of current state
    char *type,                             // String showing state type
    bool debug                              // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif