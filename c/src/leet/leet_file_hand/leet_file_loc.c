/* Including required headers. */

#include "../../../include/leet/leet_file_hand/leet_file_loc.h"

#include <stdio.h>          // For file operations & printing










/* Checks if all the provided files exist. */

bool leet_locate_file(char *filepaths[], int total_files, bool debug)
{
    /* Variables & constants */

    char *file = "leet_file_loc.c";
    bool exists = true;
    FILE *fptr = NULL;





    /* Inspection loop */

    for (int i=0; i<total_files; i++)
    {
        /* Accessing the path. */

        fptr = fopen(filepaths[i], "r");


        /* Providing feedback to user. */

        if (fptr==NULL)
        {
            printf("ERROR (%s):(%d) :: Path %s doesn\'t exist!\n", file, __LINE__, filepaths[i]);

            exists = false;
        }
        else if (debug==true)
        {
            printf("OK (%s):(%d) :: Path %s exists.\n", file, __LINE__, filepaths[i]);
        }


        /* Closing the file & nullifying it safely. */

        if (fptr!=NULL) {fclose(fptr);}
        
        fptr = NULL;
    }



    /* Returning result */

    return exists;
}