/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_LOG_CLEAN_H
    #define HORUG_LOG_CLEAN_H





/* Including required headers. */

#include "horug_log_ll.h"

#include <stdio.h>          // For debug logs
#include <stdbool.h>        // For debugging purposes










/* Cleans the entire log in case of a failure. */

void horug_log_clean(
    horug_log_ll *target_log,       // Address to particular log to clear
    bool debug                      // Debugging mode (ON/OFF)
);










/* ClLosing guard macros. */

#endif