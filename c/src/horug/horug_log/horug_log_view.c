/* Including required headers. */

#include "../../../include/horug/horug_log/horug_log_view.h"

#include <stdio.h>              // To use NULL










/* Views all the logs and their fields serially. */

void horug_log_view(horug_log_ll target_log)
{
    /* Variables & constants */

    horug_log_node *trav = target_log.head;





    /* Opening decorators. */

    printf("\n-------------------------------------------------------------------\n");


    /* Traversing across every node in log. */

    for (int i=0; i<target_log.total_nodes; i++)
    {
        if (trav->cur_state!=NULL) printf("Current state: %s\n", trav->cur_state);
        printf("Type (start): %d\n", trav->type[START_STATE]);
        printf("Type (accept): %d\n", trav->type[ACCEPT_STATE]);
        if (trav->sym!=NULL) printf("Symbol passed: %s\n", trav->sym);
        if (trav->trans_state!=NULL) printf("Transitioned to: %s\n", trav->trans_state);
        printf("Next state address: %p\n\n", trav->next);

        trav = trav -> next;
    }


    /* Opening decorators. */

    printf("-------------------------------------------------------------------\n\n");
}