# HYBRID OF REGULAR & UNRESTRICTED GRAMMAR



## 1. About


A strong computation model that combines simplicity of the mathematical DFA (*Deterministic Finite Automata*) model, and the power of **Turing complete** host languages like *C*, *Rust*, *Python*, etc. It makes a hybrid approach to bring a very unconventional power to an apparently simple syntax on the surface, but communicating with a *Level-0* language beneath.



## 2. Implementation


### 2.1 <u>HORUG State (Structure)</u>:

```c
// horug/horug_ops/horug_units.h
/* Structure from which created instances represent unit state. */

typedef struct horug_state {
    char *name;                             // States where the current state makes transition to
    bool type[TOTAL_TYPES];                 // Tells if the state is accept state or not
    horug_map_ll map;                         // Symbols to state transition map
    int else_trans;                        // Index of ELSE transition symbol
    int total_trans;                        // Number of transitions current state makes
} horug_state;
```


### 2.2 <u>HORUG (Structure)</u>:

```c
// horug/horug_ops/horug_units.h
/* Structure representing whole HORUG, enclosing its states. */

typedef struct horug {
    int start_state;                        // Index of initial/start state of the HORUG
    int total_states;                       // Number of states that the HORUG contains
    struct horug_state *states;               // Array of states that HORUG encloses
} horug;
```


### 2.3 <u>Create HORUG</u>:

```c
// utils/horug_create.c
/* Used for loading contents of target EFLAM files into the buffer. */

bool horug_create(
    horug *target_horug,        // Target HORUG for loading the language.
    char *filepaths[],      // Array of file paths passed linearly.
    int file_count,         // Total number of files connected to connector file.
    bool debug              // Debugging option for getting runtime information.
);
```

1. As per the number of files, in loop, load a filestream into buffer.
2. Pass the buffer & target HORUG into the HORUG state machine.
3. Repeat.


### 2.4 <u>HORUG Byte Processor (Function)</u>:

```c
// horug/horug_engine/horug_byte_proc.h
/* Checks the HORUG as per user given rules. */

int horug_byte_proc(
    horug *target_horug,            // Address to target HORUG structure
    char *filepath,             // Name of the particular file/ its path
    char *fstream,              // Pointer to fstream containing HORUG rules
    bool debug                  // Tells if debugging logs are required
);
```

1. Initialize from start state.
2. Read each symbol one-by-one in sequence.
3. From current state, if transition is possible for the current symbol, then move to the next state.
4. If not, return `-1`.


### 2.5 <u>HORUG Special State Character Decoder</u>:

```c
// horug/horug_func/horug_spl_state_char.c
/* Used for decoding certain special characters in strings. */

char horug_spl_state_char(
    char spl_char,          // Special character found
    bool debug              // Debugging mode (ON/OFF)
);
```

1. If special character is `\\`, return `\\`.
2. Else if special character is `'`, return `\'`.
3. Else if special character is `n`, return `\n`.
4. Else if special character is `t`, return `\t`.
5. Else if special character is `b`, return `\b`.
6. Else if special character is `a`, return `\a`.
7. Else return whatever the character is.


### 2.6 <u>HORUG Special Symbol Character Decoder</u>:

```c
// horug/horug_func/horug_spl_sym_char.c
/* Used for decoding certain special characters in symbols. */

char horug_spl_sym_char(
    char spl_char,          // Special character found
    bool debug              // Debugging mode (ON/OFF)
);
```

1. If special character is `\\`, return `\\`.
2. Else if special character is `$`, return `$`.
3. Else if special character is `n`, return `\n`.
4. Else if special character is `t`, return `\t`.
5. Else if special character is `b`, return `\b`.
6. Else if special character is `a`, return `\a`.
7. Else return whatever the character is.


### 2.7 <u>HORUG Current State Inspector</u>:

```c
// horug/horug_func/horug_cur_state_insp.c
/* Used for creating a state if it doesn't exist yet. */

bool horug_cur_state_insp(
    horug *target_horug,                            // Target HORUG machine
    char *cur_state_name,                       // Current state name
    int *cur_state_index,                       // Relative index of current state
    bool debug                                  // Debugging mode (ON/OFF)
);
```

1. Check if the current state already exists in HORUG.
2. If existing:
    3. Don't make a new state & continue with existing one.
4. Else if not existing:
    5. Create it & add to the record of HORUG.
    6. Set all the initial attributes to this new state.


### 2.8 <u>HORUG State Type Inspector</u>:

```c
// horug/horug_func/horug_state_type_insp.c
/* Used for checking if the state types are valid, and add valid ones. */

bool horug_state_type_insp(
    horug *target_horug,                        // Target HORUG
    int cur_state_index,                    // Relative index of current state
    char *type,                             // String showing state type
    bool debug                              // Debugging mode (ON/OFF)
);
```

1. Check the passed string through series of state types:
    2. Check against `S` (meaning ACCEPT).
    3. Check against `A` (meaning ACCEPT).
    4. Otherwise throw error.


### 2.9 <u>HORUG Symbol Pump Inspector</u>:

```c
// horug/horug_func/horug_sym_pump_insp.c
/* Used for checking if a supplied symbol already exists & adding if not. */

bool horug_sym_pump_insp(
    horug *target_horug,                        // Target HORUG
    int cur_state_index,                    // Relative index of current state
    char *sym,                              // String representing symbol
    int *total_sym,                         // Count of total symbols for the transition
    bool debug                              // Debugging mode (ON/OFF)
);
```

1. Check from the array of symbols of current state if it contains the supplied symbol.
2. If yes, give user error that the symbol is already mentioned for the state.
3. If not, pump it to the array of symbols for the state.


### 2.10 <u>HORUG Transition State Inspector</u>:

```c
// horug/horug_func/horug_trans_state_insp.c
/* Checks if a transition state exists or needs to be created. */

bool horug_trans_state_insp(
    horug *target_horug,                    // Target HORUG
    int cur_state_index,                // Relative index of current state
    char *trans_state_name,             // Name of transition state
    int *total_sym,                     // Total symbols to be pushed
    bool debug                          // Debugging mode (ON/OFF)
);
```

1. Check if the transition state already exists or not in HORUG.
2. If yes, just take its address as reference for modifications.
3. Else if not, create it and fill its details accordingly.
4. And then connect it to the current state's transition list as per number of symbols supplied.


### 2.11 <u>HORUG Other Symbol Inspector</u>:

```c
// horug/horug_func/horug_other_sym_insp.c
/* Sets transition to a state for the remaining symbols. */

bool horug_other_sym_insp (
    horug *target_horug,                    // Target HORUG
    int cur_state_index,                // Relative index of current state
    char *trans_state_name,             // Name of transition state
    bool debug                          // Debugging mode (ON/OFF)
);
```

1. Check if an ELSE transition already exists.
    2. If yes, throw error stating that there can't be multiple ELSE transitions.
    3. Else if not, check if the state already exists.
        4. If not existing, create it.
        5. And then add its address as ELSE transition for current state.


### 2.12 <u>HORUG Stop State Feedback</u>:

```c
// horug/horug_func/horug_stop_state_feed.c
/* Tells at which state the byte processor stopped. */

void horug_stop_state_feed(
    int stop_state,             // Stop state for byte processor
    char *filepath,             // File path for particular file
    int row,                    // Row value of the file
    int column,                 // Column value of the file,
    bool debug                  // Debugging mode (ON/OFF)
);
```

- NOTE: State feedbacks might vary as per EFLAM version.


### 2.13 <u>HORUG String Tester</u>:

```c
// horug/horug_str_test.c
/* Passes a string through HORUG byte processor to check where it stops. */

horug_state *horug_str_test(
    horug target_horug,             // Target HORUG
    char *symbols[],                // Array of strings
    int total_sym,                  // Total number of strings
    horug_log_ll *log_tape,         // Log tape linked list
    bool debug                      // Debugging mode (ON/OFF)
);
```

1. Give an error if there is no START state for the HORUG.
2. Make a new node and fill it with START state's details.
3. Begin parsing from the START state.
4. Move from one state to another based on the corresponding address to the string in transition list.
5. If none of the strings in transition list matches to current string & there is no ELSE transition, return this DUMP state.
6. Whichever state the transition is being made, add it to current log node's field, and make new to fill it with details.
7. Keep doing it until exhaust of all the strings.
8. Return the address of stop state at last.


### 2.14 <u>HORUG Machine Viewer</u>:

```c
// horug/horug_machine_view.c
/* Views the complete HORUG at a given instant. */

void horug_machine_view(
    horug target_horug             // Target HORUG
);
```

1. First display the total number of transitions for HORUG.
2. Then display the name of START state.
3. For every state of HORUG, list the transitions in format of `[INDEX] SYMBOL -> STATE`.
4. Then display the ELSE state transition.


### 2.15 <u>HORUG Map Node (Structure)</u>:

```c
// horug/horug_map/horug_map_node.h
/* Node that contains a HORUG mapping. */

typedef struct horug_map_node {
    char *sym;                  // Symbol string
    int trans;                  // Transition state index
    horug_map_node *next;       // Pointer to next node
} horug_map_node;
```


### 2.16 <u>HORUG Map Linked List (Structure)</u>:

```c
// horug/horug_map/horug_map_ll.h
/* Linked list that maps HORUG transitions. */

typedef struct horug_map_ll {
    horug_map_node *head;         // Pointer to head of linked list
    horug_map_node *tail;         // Pointer to tail of linked list
    int total_nodes;            // Total count of nodes
} horug_map_ll;
```


### 2.17 <u>HORUG Add Symbol</u>

```c
// horug/horug_map/horug_add_sym.c
/* Adds a node with symbol to the HORUG map. */

horug_map_node *horug_add_sym(
    horug_map_ll *map,            // Address to HORUG map linked list
    char *sym,                  // Symbol string to add
    bool debug                  // Debugging mode (ON/OFF)
);
```

1. Check if any node exists or not.
    2. If not, create first node & place the symbol in it.
    3. Else if existing, create a node and place symbol in it before connecting it to last node.
4. Return the address to newly created node now.


### 2.18 <u>HORUG Map Viewer</u>:

```c
// horug/horug_map/horug_map_view.c
/* Used for viewing everything that the map contains. */

bool horug_map_view(
    horug_map_ll map              // The linked list map containing transitions
);
```

1. Match the count, head, and tail to know if data was corrupted.
2. If there are no nodes in the map, say it.
3. Otherwise display the symbol and transition index that every node contains.


### 2.19 <u>HORUG Add Transition</u>:

```c
// horug/horug_map/horug_add_trans.c
/* Used for adding index of a transition state to map's node. */

horug_map_node *horug_add_trans(
    horug_map_ll *map,            // The linked list map containing transitions
    int trans,                  // Transition state index to fill nodes with
    int trans_start,            // Start point to fill with transition state index
    int trans_finish,           // Finish point to fill with transition state index
    bool debug                  // Debugging mode (ON/OFF)
);
```

1. Check if the start & finish point go out of bound as per available number of nodes, or mismatch in order.
    2. If yes, display error.
    3. If not, continue with flow.
4. Traverse to the node from where to start.
5. Fill every node from there to finish with the index.


### 2.20 <u>HORUG Eraser</u>:

```c
// horug/horug_eraser.c
/* Erases everything related to the particular HORUG. */

horug *horug_erase(
    horug *target_horug,            // Target HORUG
    bool debug                  // Debugging mode (ON/OFF)
);
```

1. For every state in HORUG:
    2. For every transition's map node:
        3. Copy address to next node to a buffer pointer.
        4. Free the current node.
        5. Move to next node using the buffer pointer.
    6. Then free all members inside the state.
    7. Free the state.
8. Free all the members inside the HORUG.
9. Free the HORUG itself.


### 2.21 <u>HORUG Log Node (Structure)</u>:

```c
// horug/horug_log/horug_log_node.h
/* Represents a particular log linked list node. */

typedef struct horug_log_node {
    char *cur_state;                    // Current state name
    bool type[TOTAL_TYPES];             // Attributes of the current state
    char *sym;                          // Symbol it just read
    char *trans_state;                  // State it is transisting to (name)
    struct horug_log_node *next;        // Address to next HORUG log node
} horug_log_node;
```


### 2.22 <u>HORUG Log Linked List (Structure)</u>:

```c
// horug/horug_log/horug_log_ll.h
/* Represents the whole log linked list metadata structure. */

typedef struct horug_log_ll {
    horug_log_node *head;           // Pointer to the first node in log
    horug_log_node *tail;           // Pointer to last created node in log
    int total_nodes;                // Total number of nodes in log
} horug_log_ll;
```


### 2.23 <u>HORUG Log Viewer</u>:

```c
// horug/horug_log/horug_log_view.h
/* Views all the logs and their fields serially. */

void horug_log_view(
    horug_log_ll target_log         // Address to particular log to view
);
```

1. Start from the head for as many times as the number of nodes are.
2. Keep decorator/separater before and after the texts.
3. View every field (current state, type, symbol, transition state, address of next node).


### 2.24 <u>HORUG Log Cleaner</u>:

```c
// horug/horug_log/horug_log_clean.h
/* Cleans the entire log in case of a failure. */

void horug_log_clean(
    horug_log_ll *target_log,       // Address to particular log to clear
    bool debug                      // Debugging mode (ON/OFF)
);
```

1. For every node present fully or partially, free members which point to something.



## 3. Test Cases & Benchmarks


### 3.1 <u>Print</u>:

```eflam
# A basic HORUG that accepts `print("STRING")` codes.

$0${'S','A'} | (' ','\n','\t')$0$, ('print')$1$, (@)$-1$;
$1$ | (' ','\t')$1$, ('(')$2$, (@)$-2$;
$2$ | (' ','\t')$2$, ('"')$3$, (@)$-3$;
$3$ | ('"')$4$, (@)$3$;
$4$ | (' ','\t')$4$, (')')$5$, (@)$-4$;
$5${'A'} | ('\n')$0$, (' ','\t')$5$, (@)$-5$;
```



## 4. Special Notes


### 4.1 <u>Bootstrapped EFLAM HORUG</u>:

```eflam
# Bootstrapped code for EFLAM.

$0${'S','A'} | (' ','\n','\t')$0$, ('#')$1$, ('$')$2$, (@)$-1$;
$1${'A'} | ('\n')$0$, (@)$1$;
$2$ | (@)$3$, ('\\')$4$, ('$')$-2$;
$3$ | (@)$3$, ('\\')$4$, ('$')$5$;
$4$ | (@)$3$;
$5$ | (';')$0$, (' ','\n','\t')$5$, ('{')$6$, ('|')$13$, (@)$-3$;
$6$ | (' ','\n','\t')$6$, ('\'')$7$, ('}')$11$, (@)$-4$;
$7$ | (@)$8$, ('\\')$9$, ('\'')$-5$;
$8$ | (@)$8$, ('\\')$9$, ('\'')$10$;
$9$ | (@)$8$;
$10$ | (',')$6$, (' ','\n','\t')$10$, ('}')$11$, (@)$-6$;
$11$ | (';')$0$, (' ','\n','\t')$11$, ('|')$13$, (@)$-7$;
$12$ | (' ','\n','\t')$12$, (')')$25$, (@)$-8$;
$13$ | (' ','\n','\t')$13$, ('(')$14$, (@)$-9$;
$14$ | ('@')$12$, (' ','\n','\t')$14$, ('\'')$15$, (@)$-10$;
$15$ | (@)$16$, ('\\')$17$;
$16$ | (@)$16$, ('\\')$17$, ('\'')$18$;
$17$ | (@)$17$;
$18$ | (' ','\n','\t')$18$, (',')$19$, (')')$20$, (@)$-11$;
$19$ | ('\'')$15$, (' ','\n','\t')$19$, (@)$-12$;
$20$ | (' ','\n','\t')$20$, ('$')$21$, (@)$-13$;
$21$ | (@)$22$, ('\\')$23$;
$22$ | (@)$22$, ('\\')$23$, ('$')$24$;
$23$ | (@)$22$;
$24$ | (';')$0$, (',')$13$, (' ','\n','\t')$24$, (@)$-14$;
$25$ | (' ','\n','\t')$25$, ('$')$26$, (@)$-13$;
$26$ | (@)$27$, ('\\')$28$;
$27$ | (@)$27$, ('\\')$28$, ('$')$29$;
$28$ | (@)$27$;
$29$ | (';')$0$, (',')$13$, (' ','\n','\t')$29$, (@)$-14$;
```

---