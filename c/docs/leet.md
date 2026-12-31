# LOCK-ENABLED ENVIRONMENT TOKENIZER



## 1. Vision


### 1.1 <u>About</u>:

***LEET (Lock-Enabled Environment Tokenizer)*** is a lexer maker, where user can define how the language is like by defining different environments. Environments are places where the rules for delimeters change. For example, strings and general texts apply different rules in many programming languages.


### 1.2 <u>Syntax</u>

```leet
# Code to extract lexemes from a Python's print & comments.

ENV $general$ = '(S)(?)(E)';
ENV $string$ = '"(?)"';
ENV $comment$ = '#(?)\n';

DEL $gen_del$ = {' '.e, '\n'.i, '\t'.e};
DEL $str_del$ = {'"'.i};

LOCK $general$ WITH $gen_del$;
LOCK $string$ WITH $str_del$;
LOCK $comment$ AS WHOLE.e;

PRIOR $string$ > $comment$ > $general$;
```



## 2. General Design


## 2.1 <u>Flow Procedure</u>:

- **Input Files:** Filepaths are passed as input.
- **File Locator:** Existence of every passed file is checked.
- **File Loader:** Contents of all files are loaded as single string (separated by `\n`).
- **Byte Processor:** String is passed to the byte processor for extraction.
- **Structure Formation:** Extractions are stored in appropriate data structures.
- **Final Checks:** Checking integrity of structures.


## 2.2 <u>Structure Formation</u>:

- Different structures to store *environments*, *delimiters*, and *priority* order.
- Single structure joining *environments*, *delimiters*, and *priority*.
- *Environment* structures must reflect their name, and mentioned extraction pattern.
- *Delimiter* structures must contain the series of symbols and their inclusivity.
- *Priority* structure must contain the name of *environment* and their ranking.



## 3. Filesystem Plan


```
├── leet_file_hand/
|   ├── leet_file_loc
|   └── leet_file_load
|
├── leet_engine/
|   ├── leet_byte_proc
|   └── leet_stop_state_feed
|
├── leet_structs/
|   ├── leet_env/
|   |   ├── leet_env_ll
|   |   └── leet_env_node
|   |
|   ├── leet_del/
|   |   ├── leet_del_ll
|   |   └── leet_del_node
|   |
|   ├── leet_prior/
|   |   ├── leet_prior_ll
|   |   └── leet_prior_node
|   |
|   └── leet_lexer
|
├── leet_creater
└── leet_tokenizer
```



## 4. Implementation


### 4.1 <u>LEET File Locator</u>:

```h
/* Checks if all the provided files exist. */

bool leet_locate_file(
    char *filepaths[],      // Every filepaths
    int total_files,        // Total number of files
    bool debug              // Debugging mode (ON/OFF)
);
```

1. Go through the list of given filepaths one-by-one.
2. Check if they exist (considering the path is relative to executable).
3. After going through all the files, operation is successful only if all the files exist.


### 4.2 <u>LEET File Loader</u>:

```h
/* Loads all the files into a common string. */

bool leet_load_file(
    char *filepaths[],      // Every filepaths
    int total_files,        // Total number of files
    char **fstream,         // File stream container
    bool debug              // Debugging mode (ON/OFF)
);
```

1. Check if the file stream is currently active/used.
2. Go through the list of given filepaths one-by-one.
3. Allocate memory to store what the current file requires & append the content.


### 4.3 <u>LEET Byte Processor</u>:

```horg
$gen_start$ | (' ','\t','\n')$gen_start$,
    ('#')$comment$,
    (@)$token$,
    ('$')$id_start$,
    ('=',';','.','{','}')$del_include$;

$comment$ | (@)$comment$, ('\n')$gen_start$;
$token$ | (' ','\t','\n')$gen_start$, (@)$token$;

$id$ | (@)$token$, ('\\')$id_special$, ('$')$id_error$;
$id_special$ | (@)$token$;
$token$ | (@)$token$, ('\\')$id_special$, ('$')$gen_start$;

$val$ | (@)$token$, ('\\')$val_special$, ('\'')$val_error$;
$val_special$ | (@)$token$;
$token$ | (@)$token$, ('\\')$val_special$, ('\'')$gen_start$;
```

---