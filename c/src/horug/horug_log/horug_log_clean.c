/* Including required headers. */

#include "../../../include/horug/horug_log/horug_log_clean.h"










/* Cleans the entire log in case of a failure. */

void horug_log_clean(horug_log_ll *target_log, bool debug)
{
    /* Variables & constants */

    char *file = "horug_log_clean.c";
    horug_log_node *trav = target_log -> head;
    horug_log_node *prev = NULL;





    /* Clearing contents in head (if any). */

    if (target_log->head!=NULL)
    {
        if (debug==true)
            printf("STAT (%s):%d :: Freeing HEAD node at %p\n", file, __LINE__);


        if (trav->cur_state!=NULL) free(trav->cur_state);
        if (trav->sym!=NULL) free(trav->sym);
        if (trav->trans_state!=NULL) free(trav->trans_state);

        prev = trav;
        trav = trav -> next;
        free(prev);
    }



    /* Cleaning middle nodes. */

    while (trav!=NULL)
    {
        if (debug==true)
            printf("STAT (%s):%d :: Freeing MID node at %p\n", file, __LINE__);
        

        if (trav->cur_state!=NULL) free(trav->cur_state);
        if (trav->sym!=NULL) free(trav->sym);
        if (trav->trans_state!=NULL) free(trav->trans_state);

        prev = trav;
        trav = trav -> next;
        free(prev);
    }

    trav = target_log -> tail;



    /* Clearing contents of tail (if any). */

    if (target_log->tail!=NULL)
    {
        if (debug==true)
            printf("STAT (%s):%d :: Freeing TAIL node at %p\n", file, __LINE__);
        

        if (trav->cur_state!=NULL) free(trav->cur_state);
        if (trav->sym!=NULL) free(trav->sym);
        if (trav->trans_state!=NULL) free(trav->trans_state);

        prev = trav;
        trav = trav -> next;
        free(prev);
    }





    /* Resetting the count. */

    target_log -> total_nodes = 0;
}