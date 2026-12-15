/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_LOG_VIEW_H
    #define HORUG_LOG_VIEW_H





/* Including required headers. */

#include "horug_log_ll.h"










/* Views all the logs and their fields serially. */

void horug_log_view(
    horug_log_ll *target_log        // Address to particular log to view
);










/* Closing guard macros. */

#endif