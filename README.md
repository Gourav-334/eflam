[![XERJ Corpus Hub contributor](https://hub.xerj.org/contributors/Gourav-334/badge.svg)](https://hub.xerj.org/contributors/Gourav-334)

# Embeddable Formal Languages and Automata Models


## 1. Introduction

- EFLAM (*Embeddable Formal Languages & Automata Models*) is an embeddable library implementing the core computational models of formal language theory, aiming to support most of the major programming languages.
- It provides reusable implementations of hybrig **Deterministic** and **Non-Deterministic Finite Automata (DFA/NFA)**, **Pushdown Automata (PDA)**, **Context-Free Grammars (CFG)**, **Turing Machines (TM)**, **Mealy's Machine**, **Moore's Machine** and related algorithms.
- Designed with modularity, portability, and extensibility in mind, EFLAM serves as a foundation for building compilers, interpreters, parsers, lexical analyzers, language-processing tools, educational software, and research prototypes.
- The project emphasizes clean APIs, reusable components, and faithful implementations of the theoretical models that underpin modern programming languages and compiler construction.


## 2. General Directory Structure

```
(ANY PROGRAMMING LANGUAGE)
|
├── horug/
│   ├── horug_elem/
|   |   ├── horug_state
|   |   └── horug_unit
|   |
|   ├── horug_engine/
|   |   ├── horug_byte_proc
|   |   └── horug_stop_state_feed
|   |
│   ├── horug_func/
|   |   ├── horug_cur_state_insp
|   |   ├── horug_other_sym_insp
|   |   ├── horug_spl_state_char
|   |   ├── horug_spl_sym_char
|   |   ├── horug_state_type_insp
|   |   ├── horug_sym_pump_insp
|   |   └── horug_trans_state_insp
|   |
│   ├── horug_map/
|   |   ├── horug_add_sym
|   |   ├── horug_add_trans
|   |   ├── horug_map_ll
|   |   ├── horug_map_node
|   |   └── horug_map_view
|   |
|   ├── horug_create
|   ├── horug_erase
|   ├── horug_machine_view
|   └── horug_str_test
|
├── utils/
│   ├── sym_tape/
|   |   ├── add_cell_to_tape
|   |   ├── sym_tape_cell
|   |   ├── sym_tape_ll
|   |   └── sym_tape_view
|   |
|   ├── char_to_str_pump
|   └── str_to_arr_pump
|
├── test
└── main
```


## 3. Manuals

Manuals are provided in `docs/` directory of each language, like for manual guiding through *EFLAM* usage in **C** would be found at `c/docs/c_man.md` or as `c/docs/c_man.pdf`. And as another example, for **Java** it would be found at and as `java/docs/java_man.md` or as `java/docs/java_man.pdf`.

---
