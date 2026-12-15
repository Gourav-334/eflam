cmake_minimum_required(VERSION 3.10)
project(eflam C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED True)

add_executable(test
    ../../src/test.c

    ../../src/horug/horug_engine/horug_byte_proc.c
    ../../src/horug/horug_engine/horug_stop_state_feed.c
    ../../src/horug/horug_func/horug_cur_state_insp.c
    ../../src/horug/horug_func/horug_other_sym_insp.c
    ../../src/horug/horug_func/horug_spl_state_char.c
    ../../src/horug/horug_func/horug_spl_sym_char.c
    ../../src/horug/horug_func/horug_state_type_insp.c
    ../../src/horug/horug_func/horug_sym_pump_insp.c
    ../../src/horug/horug_func/horug_trans_state_insp.c
    ../../src/horug/horug_log/horug_log_view.c
    ../../src/horug/horug_map/horug_add_sym.c
    ../../src/horug/horug_map/horug_add_trans.c
    ../../src/horug/horug_map/horug_map_view.c
    ../../src/horug/horug_create.c
    ../../src/horug/horug_erase.c
    ../../src/horug/horug_machine_view.c
    ../../src/horug/horug_str_test.c

    ../../src/utils/sym_tape/add_cell_to_tape.c
    ../../src/utils/sym_tape/sym_tape_view.c
    ../../src/utils/sym_tape/sym_tape_to_str_arr.c
    ../../src/utils/char_to_str_pump.c
    ../../src/utils/char_serial.c
)