/* Including required headers */

#include "../../../include/horug/horug_func/horug_trans_state_insp.h"
#include "../../../include/horug/horug_map/horug_add_trans.h"

#include <stdio.h>          // To get access to basic I/O functions
#include <stdlib.h>         // To manage dynamically allocated memory
#include <string.h>         // To copy & measure length of string










/* Checks if a transition state exists or need to be created. */

bool horug_trans_state_insp(
    horug *target_horug, int cur_state_index,
    char *trans_state_name, int *total_sym,
    bool debug
)
{
    /* Variables & constants */

    char *file = "horug_trans_state_insp.c";
    bool exists = false;                    // Indicates if a state already exists or not.
    void *alloc_ret = NULL;                 // Allocation return value checker.
    int trans_state_index;                  // Relative index of transition state.
    horug_state *cur_state_addr = (target_horug -> states) + cur_state_index;
    horug_state *trans_state_addr = NULL;





    /* Copying data for future references. */

    for (int i=0; i<target_horug->total_states; i++)
    {
        /* If state is found already existing in HORUG. */

        if (!strcmp(((target_horug->states)+i)->name, trans_state_name))
        {
            trans_state_index = i;

            if (debug==true)
            {
                printf("STAT (%s):%d :: State \"%s\" already exists.\n", file, __LINE__, trans_state_name);
            }

            exists = true;
            break;
        }
        else if (debug==true)
        {
            printf("OK (%s):%d :: State \"%s\" not found yet on [%d] attempts.\n", file, __LINE__, trans_state_name, i);
        }
    }





    /* Proceeding as per whether the state exists or not. */

    if (exists==false)
    {
        /* Checking if its first state in HORUG or not. */

        if (target_horug->total_states==0)
        {
            /* Creating the first state. */

            target_horug -> states = malloc(sizeof(horug_state));


            /* Sending debugging information. */

            if (target_horug->states==NULL)
            {
                printf("ERROR (%s):%d :: Memory allocation failed for first state \"%s\"!\n", file, __LINE__, trans_state_name);
                
                return false;
            }
            else if (debug==true)
            {
                printf("OK (%s):%d :: Memory allocation successful for first state \"%s\".\n", file, __LINE__, trans_state_name);
            }
        }
        else
        {
            /* Extending the number of states. */

            alloc_ret = realloc(
                target_horug->states,
                (size_t)((target_horug->total_states)+1)*sizeof(horug_state)
            );


            /* Sending debugging information. */

            if (alloc_ret==NULL)
            {
                printf("ERROR (%s):%d :: Memory allocation failed for new state \"%s\"!\n", file, __LINE__, trans_state_name);

                return false;
            }
            else
            {
                /* Making sure that `target_horug->states` reflects new address. */

                target_horug -> states = alloc_ret;       // Ultimate NIGHTMARE!
                cur_state_addr = (target_horug -> states) + cur_state_index;


                if (debug==true)
                {
                    printf("OK (%s):%d :: Memory allocation successful for new state \"%s\".\n", file, __LINE__, trans_state_name);
                }
            }
        }



        /* Setting up the state with attributes. */

        (target_horug -> total_states)++;     // Incrementing total state counts
        trans_state_index = (target_horug -> total_states) - 1;
        trans_state_addr = (target_horug -> states) + trans_state_index;



        /* Giving name to the new state. */

        trans_state_addr -> name = malloc(sizeof(char)*(size_t)(strlen(trans_state_name)+1));

        if (trans_state_addr->name==NULL)
        {
            printf("ERROR (%s):%d :: Memory allocation failed for state name \"%s\"!\n", file, __LINE__, trans_state_name);

            return false;
        }
        else if (debug==true)
        {
            printf("OK (%s):%d :: Memory allocation successful for state name \"%s\".\n", file, __LINE__, trans_state_name);
        }

        strncpy(trans_state_addr->name, trans_state_name, (size_t)(strlen(trans_state_name)+1));



        /* Setting up state type. */

        trans_state_addr -> type[START_STATE] = 0;
        trans_state_addr -> type[ACCEPT_STATE] = 0;



        /* Setting pointers initially to NULL. */

        trans_state_addr -> map.head = NULL;
        trans_state_addr -> map.tail = NULL;
        trans_state_addr -> map.total_nodes = 0;
        trans_state_addr -> else_trans = -1;
        trans_state_addr -> total_trans = 0;
    }





    /* Allocating memory to append index to transitioning state. */

    horug_add_trans(
        &(cur_state_addr->map),
        trans_state_index,
        (cur_state_addr->total_trans)-(*total_sym),
        (cur_state_addr->total_trans)-1,
        debug
    );


    /* Incrementing number of transitions. */

    *total_sym = 0;



    /* Final debug information. */

    if (debug==true)
    {
        printf("STAT (%s):%d :: total_trans=%d\n", file, __LINE__, cur_state_addr->total_trans);
    }



    

    /* Returning TRUE for successful execution. */

    return true;
}