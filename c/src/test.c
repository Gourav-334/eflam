/* Including required headers. */

#include "../include/eflam_horug.h"
#include "../include/eflam_utils.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>





/* Main function for testing. */

int main(int argc, char *argv[])
{
    /* Code to be tested. */

    horug my_horug = {.start_state=-1, .total_states=0, .states=NULL};
    char *filepaths[] = {"eflam_codes/print.eflam"};
    horug_create(&my_horug, filepaths, 1, false);

    char **symbols = NULL;


/* AVOIDATION (OPEN) */
    FILE *fptr = fopen("eflam_codes/mylang.lng", "r");
    char *fstream = NULL; int size = 0, i=0;
    while (!feof(fptr)) {char_to_str_pump(&fstream, fgetc(fptr), &size, false);}
    char_serial(fstream, &symbols, false);
/* AVOIDATION (CLOSE) */

    horug_log_ll record = {.head=NULL, .tail=NULL, .total_nodes=0};
    horug_str_test(my_horug, symbols, size, &record, false);

    horug_log_node *trav = record.head;
    free(fstream); size = 0;



    for (int i=0; i<(record.total_nodes)-1; i++)
    {
        if (!strcmp(trav->trans_state, "store_str"))
        {
            char_to_str_pump(&fstream, trav->sym[0], &size, false);
        }
        else if (!strcmp(trav->trans_state, "print(\"\")"))
        {
            printf(">>> %s\n", fstream);
            free(fstream); size = 0;
        }

        trav = trav -> next;
    }




    





    /* Returning normal status. */

    return 0;
}