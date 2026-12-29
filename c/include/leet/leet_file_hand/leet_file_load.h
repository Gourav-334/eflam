/* Guard macros to avoid multiple inclusions. */

#ifndef LEET_FILE_LOAD_H
    #define LEET_FILE_LOAD_H





/* Including required headers. */

#include <stdbool.h>        // For boolean return type










/* Loads all the files into a common string. */

bool leet_load_file(
    char *filepaths[],      // Every filepaths
    int total_files,        // Total number of files
    char **fstream,         // File stream container
    bool debug              // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif