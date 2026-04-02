#include "header.h"

//Built in Commands
char *builtins[] = {
    "echo","printf","read","cd","pwd","pushd","popd","dirs","let","eval",
    "set","unset","export","declare","typeset","readonly","getopts","source",
    "exit","exec","shopt","caller","true","type","hash","bind","help",NULL
};

//---------- GET COMMANDS -----------------
char *get_command(char *input_string)
{
    int i = 0;
    while (input_string[i] != ' ' && input_string[i] != '\0')
        i++;

    char *str = malloc(i + 1);
    for (int j = 0; j < i; j++)
        str[j] = input_string[j];
    str[i] = '\0';
    return str;
}

//-------------- EXTRACT EXT COMMANDS -----------------
void extract_external_commands(char **ext_cmnds)
{
    int i = 0, j = 0, fd;
    char ch, str[50];

    fd = open("cmnds.txt", O_RDONLY);
    if (fd == -1)
    {
        perror("open");
        return;
    }

    while (read(fd, &ch, 1) > 0)
    {
        if (ch != '\n' && ch != '\r')
            str[i++] = ch;
        else
        {
            str[i] = '\0';
            ext_cmnds[j] = malloc(strlen(str) + 1);
            strcpy(ext_cmnds[j++], str);
            i = 0;
        }
    }
    if (i > 0)
    {
        str[i] = '\0';
        ext_cmnds[j] = malloc(strlen(str) + 1);
        strcpy(ext_cmnds[j++], str);
    }
    ext_cmnds[j] = NULL;
    close(fd);
}

//------------- CHECK CMND TYPE --------------
int check_command_type(char *command)
{
    for (int i = 0; builtins[i]; i++)
        if (strcmp(command, builtins[i]) == 0)
            return BUILTIN;

    for (int i = 0; ext_cmnds[i]; i++)
        if (strcmp(command, ext_cmnds[i]) == 0)
            return EXTERNAL;

    return NO_COMMAND;
}

//------------- EXECUTE INT COMMANDS -----------------
void execute_internal_commands(char *input_string)
{
    if (strcmp(cmnd, "exit") == 0)
        exit(0);

    else if (strcmp(cmnd, "pwd") == 0)
    {
        char cwd[1024];
        getcwd(cwd, sizeof(cwd));
        printf("%s\n", cwd);
    }
    else if (strcmp(cmnd, "cd") == 0)
    {
        if (strlen(input_string) == 2)
            chdir(getenv("HOME"));
        else
            chdir(input_string + 3);
    }
    else if (strcmp(cmnd, "echo") == 0)
        echo(input_string, status);
}

// --------------- ECHO ----------------------
void echo(char *input_string, int status)
{
    if (strcmp(input_string, "echo $$") == 0)
        printf("%d\n", getpid());
    else if (strcmp(input_string, "echo $?") == 0)
        printf("%d\n", status);
    else if (strcmp(input_string, "echo $SHELL") == 0)
        printf("%s\n", getenv("SHELL"));
    else
        printf("%s\n", input_string + 5);
}

//---------------- 2D I/P --------------------
void input_2d()
{
    int i = 0, j = 0, k = 0;
    pipe_count = 0;

    for (int v = 0; v < 10; v++)
        array2d[v] = malloc(50);

    while (input_string[i])
    {
        if (input_string[i] == ' ')
        {
            if (k)
            {
                array2d[j][k] = '\0';
                j++; 
                k = 0;
            }
        }
        else if (input_string[i] == '|')
        {
            if (k)
            {
                array2d[j][k] = '\0';
                j++; 
                k = 0;
            }
            strcpy(array2d[j++], "|");
            pipe_count++;
        }
        else
            array2d[j][k++] = input_string[i];
        i++;
    }
    if (k)
        array2d[j++][k] = '\0';

    array2d[j] = NULL;
}

// -------------- PIPE ------------------
void n_pipe()
{
    int cmnd_index[10], cmnd_count = 0;
    cmnd_index[cmnd_count++] = 0;

    for (int i = 0; array2d[i]; i++)
        if (strcmp(array2d[i], "|") == 0)
        {
            array2d[i] = NULL;
            cmnd_index[cmnd_count++] = i + 1;
        }

    int prev_fd = -1, pipefd[2];

    for (int i = 0; i < cmnd_count; i++)
    {
        if (i < cmnd_count - 1)
            pipe(pipefd);

        if (fork() == 0)
        {
            if (prev_fd != -1)
                dup2(prev_fd, 0);
            if (i < cmnd_count - 1)
                dup2(pipefd[1], 1);

            execvp(array2d[cmnd_index[i]], &array2d[cmnd_index[i]]);
            perror("execvp");
            exit(1);
        }
        if (prev_fd != -1)
            close(prev_fd);
        if (i < cmnd_count - 1)
        {
            close(pipefd[1]);
            prev_fd = pipefd[0];
        }
    }
    for (int i = 0; i < cmnd_count; i++)
        wait(NULL);
}

//--------------- SIGNAL HANDLER --------------------
void signal_handler(int sig)
{
    if ((sig == SIGINT || sig == SIGTSTP) && pid == 0)
        printf("\n%s ", prompt);
    else if (sig == SIGTSTP && pid > 0)
        insert_at_first(&head);
    else if (sig == SIGCHLD)
        waitpid(-1, &status, WNOHANG);
}

//------------ INSERT FIRST ----------------
void insert_at_first(Node **head)
{
    Node *n = malloc(sizeof(Node));
    n->pid = pid;
    strcpy(n->input, input_string);
    n->next = *head;
    *head = n;
}

//----------- DELETE FIRST ----------------
void delete_at_first(Node **head)
{
    if (*head)
    {
        Node *t = *head;
        *head = t->next;
        free(t);
    }
}

//------------- PRINT ---------------------
void print_list(Node *head)
{
    if (!head)
        printf("No stopped jobs\n");
    while (head)
    {
        printf("[%d] %s\n", head->pid, head->input);
        head = head->next;
    }
}
