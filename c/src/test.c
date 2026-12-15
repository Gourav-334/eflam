/* Including required headers. */

#include "../include/eflam_horug.h"
#include "../include/eflam_utils.h"

#include <stdio.h>





/* Main function for testing. */

int main(int argc, char *argv[])
{
    /* Code to be tested. */

    horug my_horug = {.start_state=-1, .total_states=0, .states=NULL};
    char *filepaths[] = {"eflam_codes/print.eflam"};
    horug_create(&my_horug, filepaths, 1, false);

    FILE *fptr = fopen("eflam_codes/mylang.lng", "r");
    char *fstream = NULL; int size = 0, i=0;
    
    while (!feof(fptr)) {char_to_str_pump(&fstream, fgetc(fptr), &size, false);}

    char **symbols = NULL;
    char_serial(fstream, &symbols, false);

    horug_log_ll record = {.head=NULL, .tail=NULL, .total_nodes=0};

    horug_str_test(my_horug, symbols, size, &record, true);
    horug_log_view(record);




    





    /* Returning normal status. */

    return 0;
}