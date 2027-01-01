/* Including required headers. */

#include "../../include/horug/horug_str_test.h"
#include "../../include/horug/horug_log/horug_log_clean.h"

#include <stdio.h>              // To get access to basic I/O functions
#include <string.h>             // To compare string against each other
#include <stdlib.h>             // To allocate memory for logging purpose










/* Passes a string through HORUG byte processor to check where it stops. */

horug_state *horug_str_test(horug target_horug, char *symbols[], int total_sym, horug_log_ll *log_tape, bool debug)
{
    /* Variables & constants */

    char *file = "horug_str_test.c";
    horug_state *cur_state_addr = NULL;
    horug_state *next_state_addr = NULL;
    horug_map_node *trav = NULL;





    /* Checking if a START state even exists or not. */

    if (target_horug.start_state<0)
    {
        printf("ERROR (%s):%d :: HORUG at %p does not contain a start state!\n", file, __LINE__, (void*)&target_horug);
        horug_log_clean(log_tape, debug);

        return NULL;
    }
    else if (debug==true)
    {
        printf("OK (%s):%d :: For HORUG at %p, start state \"%s\" exists.\n", file, __LINE__, (void*)&target_horug, (target_horug.states + target_horug.start_state)->name);
    }



    /* Setting start state as initial state. */

    cur_state_addr = (target_horug.states) + (target_horug.start_state);





    /* Checking if logs are empty or apparently filled up. */

    if (log_tape->head!=NULL)
    {
        if (debug==true)
        {
            printf("WARN (%s):%d :: HORUG log tape apparently contains data, will append.\n", file, __LINE__);
        }



        /* Appending node to the tail. */
        // TAIL'S NEXT

        log_tape -> tail -> next = malloc(sizeof(horug_log_node));

        if (log_tape->tail->next==NULL)
        {
            printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->next\n", file, __LINE__);
            horug_log_clean(log_tape, debug);

            return NULL;
        }
        else if (debug==true)
        {
            printf("OK (%s):%d :: Allocation for log_tape->tail->next successful.\n", file, __LINE__);
        }

        log_tape -> tail = log_tape -> tail -> next;


        // TAIL'S CURRENT STATE

        log_tape -> tail -> cur_state = malloc(
            (size_t)(strlen(cur_state_addr->name)+1)*sizeof(char)
        );

        if (log_tape->tail->cur_state==NULL)
        {
            printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->cur_state\n", file, __LINE__);
            horug_log_clean(log_tape, debug);

            return NULL;
        }
        else if (debug==true)
        {
            printf("OK (%s):%d :: Allocation for log_tape->tail->cur_state successful.\n", file, __LINE__);
        }

        strcpy(log_tape->tail->cur_state, cur_state_addr->name);


        log_tape -> tail -> type[START_STATE] = cur_state_addr -> type[START_STATE];
        log_tape -> tail -> type[ACCEPT_STATE] = cur_state_addr -> type[ACCEPT_STATE];
        log_tape -> tail -> sym = NULL;
        log_tape -> tail -> trans_state = NULL;
        log_tape -> tail -> next = NULL;

        (log_tape -> total_nodes)++;
    }
    else if (log_tape->head==NULL)
    {
        if (debug==true)
        {
            printf("STAT (%s):%d :: HORUG log tape is apparently fresh.\n", file, __LINE__);
        }



        /* Adding first node to tail. */
        // TAIL ITSELF

        log_tape -> tail = malloc(sizeof(horug_log_node));

        if (log_tape->tail==NULL)
        {
            printf("ERROR (%s):%d :: Failed allocation for log_tape->tail\n", file, __LINE__);
            horug_log_clean(log_tape, debug);

            return NULL;
        }
        else if (debug==true)
        {
            printf("OK (%s):%d :: Allocation for log_tape->tail successful.\n", file, __LINE__);
        }


        // TAIL'S CURRENT STATE

        log_tape -> tail -> cur_state = malloc(
            (size_t)(strlen(cur_state_addr->name)+1)*sizeof(char)
        );

        if (log_tape->tail->cur_state==NULL)
        {
            printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->cur_state\n", file, __LINE__);
            horug_log_clean(log_tape, debug);

            return NULL;
        }
        else if (debug==true)
        {
            printf("OK (%s):%d :: Allocation for log_tape->tail->cur_state successful.\n", file, __LINE__);
        }

        strcpy(log_tape->tail->cur_state, cur_state_addr->name);


        // TAIL'S TYPES, SYMBOL, TRANSITION STATE, NEXT

        log_tape -> tail -> type[START_STATE] = cur_state_addr -> type[START_STATE];
        log_tape -> tail -> type[ACCEPT_STATE] = cur_state_addr -> type[ACCEPT_STATE];
        log_tape -> tail -> sym = NULL;
        log_tape -> tail -> trans_state = NULL;
        log_tape -> tail -> next = NULL;

        (log_tape -> total_nodes)++;


        log_tape -> head = log_tape -> tail;
    }





    /* State transition loop. */

    for (int i=0; i<total_sym; i++)
    {
        trav = cur_state_addr -> map.head;      // Starting search from first transition



        /* Traversing through every transition from current state. */

        for (int j=0; j<cur_state_addr->total_trans; j++)
        {
            if (!strcmp(symbols[i], trav->sym))
            {
                /* Getting address of next state. */

                next_state_addr = (target_horug.states) + (trav -> trans);



                /* Updating log with transition information. */
                // TAIL'S SYMBOL

                log_tape -> tail -> sym = malloc((size_t)(strlen(symbols[i])+1)*sizeof(char));

                if (log_tape->tail->sym==NULL)
                {
                    printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->sym\n", file, __LINE__);
                    horug_log_clean(log_tape, debug);

                    return NULL;
                }
                else if (debug==true)
                {
                    printf("OK (%s):%d :: Allocation for log_tape->tail->sym successful.\n", file, __LINE__);
                }

                strcpy(log_tape->tail->sym, symbols[i]);


                // TAIL'S TRANSITION STATE

                log_tape -> tail -> trans_state = malloc((size_t)(strlen(next_state_addr->name)+1)*sizeof(char));

                if (log_tape->tail->trans_state==NULL)
                {
                    printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->trans_state\n", file, __LINE__);
                    horug_log_clean(log_tape, debug);

                    return NULL;
                }
                else if (debug==true)
                {
                    printf("OK (%s):%d :: Allocation for log_tape->tail->trans_state successful.\n", file, __LINE__);
                }

                strcpy(log_tape->tail->trans_state, next_state_addr->name);


                // TAIL'S NEXT

                log_tape -> tail -> next = malloc(sizeof(horug_log_node));

                if (log_tape->tail->next==NULL)
                {
                    printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->next\n", file, __LINE__);
                    horug_log_clean(log_tape, debug);

                    return NULL;
                }
                else if (debug==true)
                {
                    printf("OK (%s):%d :: Allocation for log_tape->tail->next successful.\n", file, __LINE__);
                }

                log_tape -> tail = log_tape -> tail -> next;


                // NEW TAIL'S CURRENT STATE

                log_tape -> tail -> cur_state = malloc(
                    (size_t)(strlen(next_state_addr->name)+1)*sizeof(char)
                );

                if (log_tape->tail->cur_state==NULL)
                {
                    printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->cur_state\n", file, __LINE__);
                    horug_log_clean(log_tape, debug);

                    return NULL;
                }
                else if (debug==true)
                {
                    printf("OK (%s):%d :: Allocation for log_tape->tail->cur_state successful.\n", file, __LINE__);
                }

                strcpy(log_tape->tail->cur_state, next_state_addr->name);


                log_tape -> tail -> type[START_STATE] = next_state_addr -> type[START_STATE];
                log_tape -> tail -> type[ACCEPT_STATE] = next_state_addr -> type[ACCEPT_STATE];
                log_tape -> tail -> sym = NULL;
                log_tape -> tail -> trans_state = NULL;
                log_tape -> tail -> next = NULL;

                (log_tape -> total_nodes)++;



                if (debug==true)
                {
                    printf(
                        "STAT (%s):%d :: From \"%s\" to \"%s\" (with \"%s\")\n",
                        file, __LINE__, cur_state_addr->name, next_state_addr->name, symbols[i]
                    );
                }


                cur_state_addr = next_state_addr;

                break;
            }
            else if (j==(cur_state_addr->total_trans)-1)
            {
                /* Checking whether ELSE state is mentioned or not. */

                if (cur_state_addr->else_trans<0)
                {
                    if (debug==true)
                    {
                        printf("STAT (%s):%d :: State \"%s\" is a dump state.\n", file, __LINE__, cur_state_addr->name);
                    }

                    return cur_state_addr;
                }
                else
                {
                    next_state_addr = (target_horug.states) + (cur_state_addr -> else_trans);



                    /* Updating log with transition information. */
                    // TAIL'S SYMBOL

                    log_tape -> tail -> sym = malloc((size_t)(strlen(symbols[i])+1)*sizeof(char));

                    if (log_tape->tail->sym==NULL)
                    {
                        printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->sym\n", file, __LINE__);
                        horug_log_clean(log_tape, debug);

                        return NULL;
                    }
                    else if (debug==true)
                    {
                        printf("OK (%s):%d :: Allocation for log_tape->tail->sym successful.\n", file, __LINE__);
                    }

                    strcpy(log_tape->tail->sym, symbols[i]);


                    // TAIL'S TRANSITION STATE

                    log_tape -> tail -> trans_state = malloc((size_t)(strlen(next_state_addr->name)+1)*sizeof(char));

                    if (log_tape->tail->trans_state==NULL)
                    {
                        printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->trans_state\n", file, __LINE__);
                        horug_log_clean(log_tape, debug);

                        return NULL;
                    }
                    else if (debug==true)
                    {
                        printf("OK (%s):%d :: Allocation for log_tape->tail->trans_state successful.\n", file, __LINE__);
                    }

                    strcpy(log_tape->tail->trans_state, next_state_addr->name);


                    // TAIL'S NEXT

                    log_tape -> tail -> next = malloc(sizeof(horug_log_node));

                    if (log_tape->tail->next==NULL)
                    {
                        printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->next\n", file, __LINE__);
                        horug_log_clean(log_tape, debug);

                        return NULL;
                    }
                    else if (debug==true)
                    {
                        printf("OK (%s):%d :: Allocation for log_tape->tail->next successful.\n", file, __LINE__);
                    }

                    log_tape -> tail = log_tape -> tail -> next;


                    // NEW TAIL'S CURRENT STATE

                    log_tape -> tail -> cur_state = malloc(
                        (size_t)(strlen(next_state_addr->name)+1)*sizeof(char)
                    );

                    if (log_tape->tail->cur_state==NULL)
                    {
                        printf("ERROR (%s):%d :: Failed allocation for log_tape->tail->cur_state\n", file, __LINE__);
                        horug_log_clean(log_tape, debug);
                        
                        return NULL;
                    }
                    else if (debug==true)
                    {
                        printf("OK (%s):%d :: Allocation for log_tape->tail->cur_state successful.\n", file, __LINE__);
                    }

                    strcpy(log_tape->tail->cur_state, next_state_addr->name);


                    log_tape -> tail -> type[START_STATE] = next_state_addr -> type[START_STATE];
                    log_tape -> tail -> type[ACCEPT_STATE] = next_state_addr -> type[ACCEPT_STATE];
                    log_tape -> tail -> sym = NULL;
                    log_tape -> tail -> trans_state = NULL;
                    log_tape -> tail -> next = NULL;

                    (log_tape -> total_nodes)++;



                    if (debug==true)
                    {
                        printf(
                            "STAT (%s):%d :: From \"%s\" to \"%s\" (with \"%s\")\n",
                            file, __LINE__, cur_state_addr->name, next_state_addr->name, symbols[i]
                        );
                    }

                    cur_state_addr = next_state_addr;
                }
            }


            trav = trav -> next;
        }
    }





    /* Displaying final state in case debug mode is on. */

    if (debug==true)
    {
        printf("STAT (%s):%d :: Final State = \"%s\"\n", file, __LINE__, cur_state_addr->name);
    }





    /* Returning the address of stop state. */

    return cur_state_addr;
}