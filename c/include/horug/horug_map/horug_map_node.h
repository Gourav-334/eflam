/* Guard macros to avoid multiple inclusions. */

#ifndef HORUG_MAP_NODE_H
    #define HORUG_MAP_NODE_H










/* Node that contains a HORUG mapping. */

typedef struct horug_map_node {
    char *sym;                  // Symbol string
    int trans;                  // Transition state index
    struct horug_map_node *next;         // Pointer to next node
} horug_map_node;










/* Closing guard macros. */

#endif