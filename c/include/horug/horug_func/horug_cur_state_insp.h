/* Including guards to avoid multiple inclusions. */

#ifndef HORUG_CUR_STATE_INSP_H
    #define HORUG_CUR_STATE_INSP_H





#include "../horug_elem/horug_unit.h"
#include "../horug_elem/horug_state.h"

#include <stdbool.h>        // To allow using boolean return type.










/* Used for creating a state if it doesn't exist yet. */

bool horug_cur_state_insp(
    horug *target_horug,                            // Target HORUG machine
    char *cur_state_name,                       // Current state name
    int *cur_state_index,                       // Relative index of current state
    bool debug                                  // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif