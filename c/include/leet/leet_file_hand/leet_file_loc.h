/* Guard macros to avoid multiple inclusions. */

#ifndef LEET_FILE_LOC_H
    #define LEET_FILE_LOC_H





/* Including required headers. */

#include <stdbool.h>            // To use boolean return types










/* Checks if all the provided files exist. */

bool leet_locate_file(
    char *filepaths[],      // Every filepaths
    int total_files,        // Total number of files
    bool debug              // Debugging mode (ON/OFF)
);










/* Closing guard macros. */

#endif