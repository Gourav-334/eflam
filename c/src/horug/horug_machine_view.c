/* Including required headers. */

#include "../../include/horug/horug_machine_view.h"
#include "../../include/horug/horug_elem/horug_state.h"
#include "../../include/horug/horug_map/horug_map_node.h"
#include "../../include/horug/horug_map/horug_map_ll.h"

#include <stdio.h>              // To access basic I/O functions










/* Views the complete HORUG at a given instant. */

void horug_machine_view(horug target_horug)
{
    /* Variables & constants */

    char *file = "horug_machine_viewer.c";
    char *model = "Deterministic Finite Automata (HORUG)";
    horug_state *cur_state_addr = NULL;
    horug_map_node *trav = NULL;





    /* Displaying start state & total number of transitions from HORUG. */

    printf("\n--------------------------------------------------------------\n");


    printf("Model = %s\n", model);
    printf("Address = %p\n", &target_horug);
    printf("Total states = %d\n", target_horug.total_states);


    if (target_horug.total_states==0)
    {
        printf("--------------------------------------------------------------\n\n");
        return;
    }


    if (target_horug.start_state<0)
    {
        printf(
            "ERROR (%s):%d :: HORUG machine doesn\'t contain any START state!\n",
            file, __LINE__
        );
        printf("--------------------------------------------------------------\n\n");
    }
    else
    {
        printf("Start state = \"%s\"\n\n", (target_horug.states + target_horug.start_state)->name);
    }





    /* Displaying transitions for each state. */

    for (int i=0; i<target_horug.total_states; i++)
    {
        cur_state_addr = target_horug.states + i;
        trav = cur_state_addr -> map.head;


        printf("State name = \"%s\"\n", cur_state_addr->name);
        printf("Total transitions = %d\n", cur_state_addr->total_trans);
        
        if (cur_state_addr->else_trans>=0)
        {
            printf("ELSE transition = \"%s\"\n", ((target_horug.states)+(cur_state_addr->else_trans))->name);
        }



        /* Every transition that the state contains. */

        for (int j=0; j<cur_state_addr->total_trans; j++)
        {
            printf(
                "[%d]\"%s\" -> \"%s\"\n",
                j, trav->sym, ((target_horug.states)+(trav->trans))->name
            );

            trav = trav -> next;
        }

        printf("\n");
    }





    /* Closing decoration for clarity. */

    printf("--------------------------------------------------------------\n\n");
}