/* Setting guards to avoid multiple inclusions. */

#ifndef HORUG_UNIT_H
    #define HORUG_UNIT_H





/* List of included headers. */

#include "horug_unit.h"

#include <stdbool.h>        // For using `bool` keyword.










/* Structure representing whole HORUG, enclosing its states. */

typedef struct horug {
    int start_state;                        // Index of initial/start state of the HORUG
    int total_states;                       // Number of states that the HORUG contains
    struct horug_state *states;               // Array of states that HORUG encloses
} horug;










/* Closing guard macros. */

#endif