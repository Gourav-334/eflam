/* Including required headers. */

#include "../include/leet/leet_file_hand/leet_file_load.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>





/* Main function for testing. */

int main(int argc, char *argv[])
{
    /* Code to be tested. */

    char *filepaths[] = {
        "eflam_codes/mylang.grv",
        "eflam_codes/print_lex.leet",
        "eflam_codes/print_parse.horg"
    };
    char *fstream = NULL;


    bool output = leet_load_file(filepaths, 3, &fstream, false);
    printf("{%d}\n", output);
    printf("[%s]\n", fstream);




    





    /* Returning normal status. */

    return 0;
}