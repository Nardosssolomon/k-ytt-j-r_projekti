#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

//inspo:https://man7.org/linux/man-pages/man2/fork.2.html
//inspo:https://man7.org/linux/man-pages/man3/exec.3.html
//inspo:https://man7.org/linux/man-pages/man2/dup2.2.html
//inspo:https://man7.org/linux/man-pages/man2/access.2.html
//inspo:https://man7.org/linux/man-pages/man3/strtok.3.html


char error_message[30] = "An error has occurred\n";

struct Command {
    char *cmd;
    struct Command *next;
};

struct Path {
    char *path;
    struct Path *next;
};

void print_error() {
    write(STDERR_FILENO, error_message, strlen(error_message));
}

void free_commands(struct Command **start) {
    struct Command *ptr;
    while (*start) {
        ptr = (*start)->next;
        free((*start)->cmd);
        free(*start);
        *start = ptr;
    }
}

void free_paths(struct Path **start) {
    struct Path *ptr;
    while (*start) {
        ptr = (*start)->next;
        free((*start)->path);
        free(*start);
        *start = ptr;
    }
}

// trim whitespace
char *trim(char *s) {
    while (*s == ' ' || *s == '\t' || *s == '\n') s++;
    if (*s == 0) return s;
    char *end = s + strlen(s) - 1;
    while (end > s && (*end == ' ' || *end == '\t' || *end == '\n')) end--;
    *(end + 1) = '\0';
    return s;
}

// build-in cd
void builtin_cd(char **args) {
    if (!args[1] || chdir(args[1]) != 0)
        print_error();
}

// build-in path
void builtin_path(char **args, struct Path **head) {
    free_paths(head);
    for (int i = 1; args[i]; i++) {
        struct Path *p = malloc(sizeof(struct Path));
        p->path = strdup(args[i]);
        p->next = *head;
        *head = p;
    }
}

// check for redirection and return outfile
char *check_redirection(char **args) {
    int i = 0, count = 0;
    char *outfile = NULL;
    while (args[i]) {
        if (strcmp(args[i], ">") == 0) {
            count++;
            if (!args[i+1] || args[i+2]) return NULL; // virheellinen >
            outfile = args[i+1];
            args[i] = NULL; // poista > ja tiedostonimi args-taulukosta
            break;
        }
        i++;
    }
    if (count > 1) return NULL; // useampi > on virhe
    return outfile;
}

// run external command
void run_command(char **args, struct Path *paths, char *outfile) {
    pid_t pid = fork();
    if (pid == 0) { // child
        if (outfile) {
            int fd = open(outfile, O_CREAT | O_WRONLY | O_TRUNC, 0644);
            if (fd < 0) { print_error(); exit(1); }
            dup2(fd, STDOUT_FILENO);
            dup2(fd, STDERR_FILENO);
            close(fd);
        }
        for (struct Path *p = paths; p; p = p->next) {
            char full[256];
            sprintf(full, "%s/%s", p->path, args[0]);
            if (access(full, X_OK) == 0) execv(full, args);
        }
        print_error();
        exit(1);
    }
}

// parse line into commands split by &
struct Command *parse_parallel(char *line) {
    struct Command *head = NULL, *last = NULL;
    char *token = NULL;
    while ((token = strtok(token ? NULL : line, "&"))) {
        token = trim(token);
        if (*token == '\0') continue;
        struct Command *c = malloc(sizeof(struct Command));
        c->cmd = strdup(token);
        c->next = NULL;
        if (!head) head = c;
        else last->next = c;
        last = c;
    }
    return head;
}

// parse arguments split by whitespace
char **parse_args(char *cmd) {
    char **args = malloc(100 * sizeof(char*));
    int i = 0;
    char *tok = strtok(cmd, " \t\n");
    while (tok) {
        args[i++] = tok;
        tok = strtok(NULL, " \t\n");
    }
    args[i] = NULL;
    return args;
}

int main(int argc, char *argv[]) {
    struct Path *paths = malloc(sizeof(struct Path));
    paths->path = strdup("/bin");
    paths->next = NULL;

    FILE *fp = stdin;
    if (argc == 2) {
        fp = fopen(argv[1], "r");
        if (!fp) { print_error(); exit(1); }
    } else if (argc > 2) {
        print_error();
        exit(1);
    }

    char *line = NULL;
    size_t len = 0;

    while (1) {
        if (fp == stdin) printf("wish> ");
        if (getline(&line, &len, fp) == -1) break;

        struct Command *cmds = parse_parallel(line);
        struct Command *c;

        for (c = cmds; c; c = c->next) {
            char *cmdline = strdup(c->cmd);
            char **args = parse_args(cmdline);
            if (!args[0]) { free(args); free(cmdline); continue; }

            if (strcmp(args[0], "exit") == 0) {
                if (args[1] != NULL) print_error();
                else { free(line); free_commands(&cmds); free_paths(&paths); exit(0); }
            } else if (strcmp(args[0], "cd") == 0) {
                builtin_cd(args);
            } else if (strcmp(args[0], "path") == 0) {
                builtin_path(args, &paths);
            } else {
                char *outfile = check_redirection(args);
                if (strchr(c->cmd, '>') && !outfile) {
                    print_error(); // virheellinen > käyttö
                } else {
                    run_command(args, paths, outfile);
                }
            }
            free(args);
            free(cmdline);
        }

        // wait all children
        int status;
        for (c = cmds; c; c = c->next) wait(&status);

        free_commands(&cmds);
    }

    free_paths(&paths);
    free(line);
    if (fp != stdin) fclose(fp);
    return 0;
}