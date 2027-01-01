gcc -c ../src/horug/horug_engine/horug_byte_proc.c -o ../obj/horug_byte_proc.o
gcc -c ../src/horug/horug_engine/horug_stop_state_feed.c -o ../obj/horug_stop_state_feed.o
gcc -c ../src/horug/horug_func/horug_cur_state_insp.c -o ../obj/horug_cur_state_insp.o
gcc -c ../src/horug/horug_func/horug_other_sym_insp.c -o ../obj/horug_other_sym_insp.o
gcc -c ../src/horug/horug_func/horug_spl_state_char.c -o ../obj/horug_spl_state_char.o
gcc -c ../src/horug/horug_func/horug_spl_sym_char.c -o ../obj/horug_spl_sym_char.o
gcc -c ../src/horug/horug_func/horug_state_type_insp.c -o ../obj/horug_state_type_insp.o
gcc -c ../src/horug/horug_func/horug_sym_pump_insp.c -o ../obj/horug_sym_pump_insp.o
gcc -c ../src/horug/horug_func/horug_trans_state_insp.c -o ../obj/horug_trans_state_insp.o
gcc -c ../src/horug/horug_log/horug_log_view.c -o ../obj/horug_log_view.o
gcc -c ../src/horug/horug_log/horug_log_clean.c -o ../obj/horug_log_clean.o
gcc -c ../src/horug/horug_map/horug_add_sym.c -o ../obj/horug_add_sym.o
gcc -c ../src/horug/horug_map/horug_add_trans.c -o ../obj/horug_add_trans.o
gcc -c ../src/horug/horug_map/horug_map_view.c -o ../obj/horug_map_view.o
gcc -c ../src/horug/horug_create.c -o ../obj/horug_create.o
gcc -c ../src/horug/horug_machine_view.c -o ../obj/horug_machine_view.o
gcc -c ../src/horug/horug_str_test.c -o ../obj/horug_str_test.o
gcc -c ../src/horug/horug_erase.c -o ../obj/horug_erase.o

gcc -c ../src/utils/char_to_str_pump.c -o ../obj/char_to_str_pump.o
gcc -c ../src/utils/char_serial.c -o ../obj/char_serial.o

ar rcs ../lib/libhorug.a ../obj/horug_byte_proc.o ../obj/horug_stop_state_feed.o ../obj/horug_cur_state_insp.o ../obj/horug_other_sym_insp.o ../obj/horug_spl_state_char.o ../obj/horug_spl_sym_char.o ../obj/horug_state_type_insp.o ../obj/horug_sym_pump_insp.o ../obj/horug_trans_state_insp.o ../obj/horug_add_sym.o ../obj/horug_add_trans.o ../obj/horug_map_view.o ../obj/horug_create.o ../obj/horug_machine_view.o ../obj/horug_str_test.o ../obj/char_to_str_pump.o ../obj/char_serial.o ../obj/horug_erase.o ../obj/horug_log_view.o ../obj/horug_log_clean.o