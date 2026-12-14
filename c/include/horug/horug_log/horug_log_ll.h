/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_LOG_LL_H
    #define HORUG_LOG_LL_H





/* Including required headers. */

#include "horug_log_node.h"










/* Represents the whole log linked list metadata structure. */

typedef struct horug_log_ll {
    horug_log_node *head;           // Pointer to the first node in log
    horug_log_node *tail;           // Pointer to last created node in log
    int total_nodes;                // Total number of nodes in log
} horug_log_ll;










/* Closing guard macros. */

#endif