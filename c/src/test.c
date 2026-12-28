/* Including required headers. */

#include "../include/leet/leet_file_hand/leet_file_loc.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>





/* Main function for testing. */

int main(int argc, char *argv[])
{
    /* Code to be tested. */

    char *filepaths[] = {
        "eflam_codes/mylang.horg",
        "eflam_codes/print_lex.leet",
        "eflam_codes/print_parse.horg"
    };


    bool output = leet_locate_file(filepaths, 3, false);
    printf("{%d}\n", output);




    





    /* Returning normal status. */

    return 0;
}