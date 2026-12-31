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


### 4.2 <u>LEET Byte Processor</u>:

```horg
$start$ {'S','A'} | (' ','\n','\t')$start$, ('#')$comment$, (@)$unknown-1$,
    ('E','e')$E$, ('D','d')$D$;

$comment$ {'A'} | ('\n')$start$, (@)$comment$;

$E$ | ('N','n')$EN$, (@)$unknown-2$;
$EN$ | ('V','v')$ENV$, (@)$unknown-3$;
$ENV$ | (' ','\n','\t')$ENV$, ('$')$ENV_open$, (@)$unknown-4$;

$ENV_open$ | ('\')$ENV_slash$, ('$')$ENV_close$, (@)$ENV_name$;
$ENV_slash$ | (@)$ENV_name$;
$ENV_name$ | ('\\')$ENV_slash$, (@)$ENV_name$;
$ENV_close$ | (' ','\n','\t')$ENV_close$, ('=')$ENV_assign$, (@)$unknown-5$;

$ENV_assign$ | (' ','\n','\t')$ENV_assign$, ('\'')$ENV_def_open$, (@)$unknown-6$;
$ENV_def_open$ | ('\'')$unknown$, ('(')$ENV_type_init$, ('\\')$ENV_def_slash$, (@)$ENV_receive$;
$ENV_def_slash$ | (@)$ENV_receive$;
$ENV_type_init$ | ('S','s')$ENV_type_S$, ('?')$ENV_type_?$, ('E','e')$error-1$, (@)$unknown-7$;
$ENV_type_S$ | (')')$ENV_typed_init$, (@)$unknown-8$;
$ENV_type_?$ | (')')$ENV_typed_mid$, (@)$unknown-9$;
$ENV_typed_init$ | ('(')$ENV_type_mid$, ('\\')$ENV_def_slash$, (@)$ENV_receive$;
$ENV_typed_mid$ | ('(')$ENV_type_mid$, ('\\')$ENV_def_slash$, (@)$ENV_receive$;
$ENV_type_mid$ | ('S','s')$error-2$, ('?')$ENV_type_?$, ('E','e')$ENV_type_E$, (@)$unknown-7$;
$ENV_type_E$ | (')')$ENV_type_end$, (@)$unknown-10$;
$ENV_type_end$ | ('\'')$ENV_def_close$, (@)$error-3$;
$ENV_def_close$ | (' ','\n','\t')$ENV_def_close$, (';')$start$;
$ENV_receive$ | ('\\')$ENV__def_slash$, ('(')$ENV_type_mid$ (@)$ENV_receive$;

$D$ | ('E','e')$DE$, (@)$unknown-11$;
$DE$ | ('L','l')$DEL$, (@)$unknown-12$;
$DEL_open$ | ('\')$DEL_slash$, ('$')$DEL_close$, (@)$DEL_name$;
$DEL_slash$ | (@)$DEL_name$;
$DEL_name$ | ('\\')$DEL_slash$, (@)$DEL_name$;
$DEL_close$ | (' ','\n','\t')$DEL_close$, ('=')$DEL_assign$, (@)$unknown-13$;

$DEL_assign$ | (' ','\n','\t')$DEL_assign$, ('{')$set_open$, (@)$unknown-14$;
$set_open$ | (' ','\n','\t')$set_open$, ('\'')$DEL_def_open$, (@)$unknown-15$;
$DEL_def_open$ | ('\'')$unknown$, ('\\')$DEL_def_slash$, (@)$DEL_receieve$;
$DEL_def_slash$ | (@)$DEL_receive$;
$DEL_receive$ | ('\\')$DEL_def_slash$, ('\'')$DEL_def_close$, (@)$DEL_receieve$;
$DEL_def_close$ | (' ','\n','\t')$DEL_def_close$, ('.')$DEL_type$, (@)$unknown-16$;
$DEL_type$ | (' ','\n','\t')$DEL_def_close$, ('E','e')$DEL_type_E$, ('I','i')$DEL_type_I$, (@)$unknown$;
$DEL_type_E$ | (' ','\n','\t')$DEL_type_E$, (',')$DEL_next$, ('}')$set_close$;
$DEL_type_I$ | (' ','\n','\t')$DEL_type_I$, (',')$DEL_next$, ('}')$set_close$;
$DEL_next$ | (' ','\n','\t')$DEL_next$, ('\'')$DEL_def_open$, (@)$unknown-15$;
$set_close$ | (' ','\n','\t')$set_close$, (';')$start$;
```

---