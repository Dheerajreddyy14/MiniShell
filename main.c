/*

Name  : SAI DHEERAJ REDDY B
CLASS : ECEP
NO    : 25021E_457

DESCRIPTION : A minishell is a simplified version of a Linux shell that allows users to: 1.enter commands,
                                                                                         2.execute programs
                                                                                         3.manage processes
                                                                                         4.handle basic job control
It is nothing but the shell like bash, but with limited features.
Minishell is important Because it helps you learn: process creation, parent–child relationship, signal handling, synchronization using waitpid, inter-process communication (pipes), environment variables, job control.

*/

#include "header.h"

char input_string[100];
char *cmnd = NULL;
int pid = 0;
int status;
int pipe_count = 0;
char *array2d[10];
char prompt[100];
Node *head = NULL;
char *ext_cmnds[153];

int main()
{
    system("clear");
    strcpy(prompt, ANSI_COLOR_GREEN "minishell$: " ANSI_COLOR_RESET);

    //Load external commands from file
    extract_external_commands(ext_cmnds);

    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    signal(SIGCHLD, signal_handler);

    while (1)
    {
        int allocated = 0;

        // Clear input buffer
        bzero(input_string, sizeof(input_string));

        printf("%s", prompt);
        fflush(stdout);

        //Clear stdin buffer
        __fpurge(stdin);
        if (scanf("%[^\n]", input_string) != 1)
            continue;

        if (strlen(input_string) == 0)
            continue;

        //PS1 handling
        if (strncmp(input_string, "PS1=", 4) == 0 &&
            strchr(input_string + 4, ' ') == NULL)
        {
            strcpy(prompt, input_string + 4);
            strcat(prompt, " ");
            continue;
        }

        cmnd = get_command(input_string);
        int res = check_command_type(cmnd);

        if (res == BUILTIN)
        {
            execute_internal_commands(input_string);
        }
        else if (res == EXTERNAL)
        {
            input_2d();
            allocated = 1;

            pid = fork();

            if (pid == 0)
            {
                //Child restores default signal behavior
                signal(SIGINT, SIG_DFL);
                signal(SIGTSTP, SIG_DFL);

                if (pipe_count == 0)
                    execvp(array2d[0], array2d);
                else
                    n_pipe();

                perror("execvp");
                exit(1);
            }

            //Parent waits for child
            waitpid(pid, &status, WUNTRACED);
            pid = 0;
        }
        //jobs,fg,bg
        else
        {
            if (strcmp(cmnd, "jobs") == 0)
            {
                print_list(head);
            }
            else if (strcmp(cmnd, "fg") == 0)
            {
                if (head != NULL)
                {
                    pid = head->pid;
                    kill(pid, SIGCONT);
                    waitpid(pid, &status, WUNTRACED);
                    delete_at_first(&head);
                    pid = 0;
                }
            }
            else if (strcmp(cmnd, "bg") == 0)
            {
                if (head != NULL)
                {
                    kill(head->pid, SIGCONT);
                    delete_at_first(&head);
                }
            }
            else
            {
                printf("No Command\n");
            }
        }

        //Free argument list
        if (allocated)
        {
            for (int i = 0; array2d[i]; i++)
                free(array2d[i]);
        }

        //Free command string 
        free(cmnd);
        cmnd = NULL;
    }
}
