/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_ERASE_H
    #define HORUG_ERASE_H





/* Including required headers. */

#include "horug_elem/horug_unit.h"
#include "horug_elem/horug_state.h"
#include "horug_map/horug_map_ll.h"
#include "horug_map/horug_map_node.h"










/* Erases everything related to the particular HORUG. */

horug *horug_erase(
    horug *target_horug,            // Target HORUG
    bool debug                  // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif