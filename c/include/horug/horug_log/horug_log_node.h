/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_LOG_NODE_H
    #define HORUG_LOG_NODE_H





/* Including required headers. */

#include "../horug_elem/horug_state.h"










/* Represents a particular log linked list node. */

typedef struct horug_log_node {
    char *cur_state;                    // Current state name
    bool type[TOTAL_TYPES];             // Attributes of the current state
    char *sym;                          // Symbol it just read
    char *trans_state;                  // State it is transisting to (name)
    struct horug_log_node *next;        // Address to next HORUG log node
} horug_log_node;










/* Closing guard macros. */

#endif