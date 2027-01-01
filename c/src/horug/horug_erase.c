/* Including required headers. */

#include "../../include/horug/horug_erase.h"
#include "../../include/horug/horug_map/horug_map_view.h"

#include <stdio.h>              // To access basic I/O functions
#include <stdlib.h>             // To free memory using pointers










/* Erases everything related to the particular HORUG. */

horug *horug_erase(horug *target_horug, bool debug)
{
    /* Variables & constants */

    char *file = "horug_erase.c";
    horug_map_node *cur=NULL, *next=NULL;





    /* Freeing everything within every state. */

    for (int i=0; i<target_horug->total_states; i++)
    {
        cur = ((target_horug -> states) + i) -> map.head;
        

        if (debug==true)
        {
            printf(
                "STAT (%s):%d :: Freeing memory for state \"%s\" (%d transitions).\n",
                file, __LINE__, ((target_horug->states)+i)->name, ((target_horug->states)+i)->total_trans
            );
        }



        /* Freeing everything within every map node. */

        for (int j=0; j<((target_horug->states)+i)->total_trans; j++)
        {
            /* Freeing members and setting next node. */

            next = cur -> next;


            if (debug==true)
            {
                printf(
                    "STAT (%s):%d :: Reviewing transition state \"%s\":next=%p.\n",
                    file, __LINE__, cur->sym, cur->next
                );
            }


            if (cur->sym!=NULL) {free(cur->sym); cur->sym = NULL;}
            free(cur); cur = NULL;

            cur = next;
        }



        /* Freeing pointer members inside this state. */

        if (((target_horug->states)+i)->name!=NULL)
        {
            free(((target_horug->states)+i)->name);
            ((target_horug->states)+i)->name = NULL;
        }
    }



    /* Freeing pointer members inside the HORUG. */

    if (target_horug->states!=NULL)
    {
        free(target_horug->states);
        target_horug->states = NULL;
    }
    target_horug -> total_states = 0;





    /* Returning address of target HORUG. */

    return target_horug;
}