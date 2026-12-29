/* Including required headers. */

#include "../../../include/leet/leet_file_hand/leet_file_load.h"
#include "../../../include/utils/char_to_str_pump.h"

#include <stdio.h>              // For standard I/O operations
#include <string.h>             // For string operations
#include <stdlib.h>             // For dynamic memory allocations










/* Loads all the files into a common string. */

bool leet_load_file(char *filepaths[], int total_files, char **fstream, bool debug)
{
    /* Variables & constants */

    char *file = "leet_file_load.c";
    char c;
    int str_size = 0;
    FILE *fptr = NULL;
    size_t fsize = 0;
    bool preocc = false;





    /* Checking if the destination string is free. */

    if (*fstream!=NULL)
    {
        preocc = true;
        str_size = (int)strlen(*fstream);

        if (debug==true)
        {
            printf(
                "WARN (%s):(%d) :: Supplied string already points to something.\n",
                file, __LINE__
            );
        }
    }





    /* Inspection loop */

    for (int i=0; i<total_files; i++)
    {
        /* Accessing the file in read mode. */

        fptr = fopen(filepaths[i], "r");
        fseek(fptr, 0, SEEK_END);

        fsize += (size_t)ftell(fptr);       // Updating total string size



        /* If the file initially contains no content. */

        if (i==0 && preocc==false) {*fstream = malloc(sizeof(char)*fsize);}
        else {*fstream = realloc(*fstream, sizeof(char)*fsize);}


        /* Handling allocation failure (if any). */

        if (*fstream==NULL)
        {
            printf("ERROR (%s):(%d) :: Allocation failure for fstream!\n", file, __LINE__);

            return false;
        }
        else if (debug==true)
        {
            printf("OK (%s):(%d) :: Memory allocated for fstream.\n", file, __LINE__);
        }





        /* Fetching file's contents to the string. */

        fseek(fptr, 0, SEEK_SET);
        c = fgetc(fptr);

        while (true)
        {
            char_to_str_pump(fstream, c, &str_size, debug);
            c = fgetc(fptr);

            if (feof(fptr)) {break;}
        }


        /* Closing the file safely & nullifying. */

        fclose(fptr); fptr = NULL;
    }





    /* Returning after successful operation. */

    return true;
}