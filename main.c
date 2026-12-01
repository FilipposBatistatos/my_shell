// Make with the assistance of this article:
// https://brennan.io/2015/01/16/write-a-shell-in-c/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define SHELL_READ_BUFSIZE 64
#define SHELL_TOKEN_BUFSIZE 64
#define SHELL_TOKEN_DELIM " \t\r\n\a" // Space, tab, CR, newline, bell

char *shell_read_line(void) {
    int bufsize = SHELL_READ_BUFSIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char) * bufsize);
    int c;

    // TODO: Replace most of this with getline later
    // Buffer allocation error
    if (!buffer) {
        fprintf(stderr, "shell: allocation error\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        c = getchar();

        // Check for end of line
        if (c == EOF || c == '\n') {
            buffer[position] = '\0';
            return buffer; 
        } else { // Write character to the buffer
            buffer[position] = c;
        }
        ++position;

        // If we exceed the buffer, we need to reallocate
        if (position >= bufsize) {
            bufsize += SHELL_READ_BUFSIZE;
            buffer = realloc(buffer, bufsize);
            if (!buffer) {
                fprintf(stderr, "shell: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}

char **shell_split_line(char *line) {
    int bufsize = SHELL_TOKEN_BUFSIZE, position = 0;
    char **tokens = malloc(bufsize * sizeof(char*));
    char *token;

    // Ensure memory allocation
    if (!tokens) {
        fprintf(stderr, "shell: allocation error\n");
        exit(EXIT_FAILURE);
    }

    // Split the string into tokens based on the delimiters 
    token = strtok(line, SHELL_TOKEN_DELIM);
    while (token != NULL) {
        tokens[position] = token;
        ++position;

        // Reallocate if we exceeded the buffer size
        if (position >= bufsize) {
            bufsize += SHELL_TOKEN_BUFSIZE;
            tokens = realloc(tokens, bufsize * sizeof(char*));

            if (!tokens) {
                fprintf(stderr, "shell: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, SHELL_TOKEN_DELIM);
    }
    tokens[position] = NULL;
    return tokens;
}

int shell_launch(char **args) {
    pid_t pid, wpid; // Process IDs
    int status;

    pid = fork(); // Returns the process ID of the child
    if (pid == 0) {
        // Child process
        if (execvp(args[0], args) == -1) {
            perror("shell");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        // Error forking
        perror("shell");
    } else {
        // Parent process
        do {
            wpid = waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return 1;
}

// Builtin shell commands
int shell_cd(char **args);
int shell_help(char **args);
int shell_exit(char **args);

char *builtin_str[] = {
    "cd",
    "help",
    "exit"
};

int (*builtin_func[]) (char **) = {
    &shell_cd,
    &shell_help,
    &shell_exit
};

int shell_num_builtins() {
    return sizeof(builtin_str) / sizeof(char *);
}

int shell_cd(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "shell: expected argument to \"cd\"\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("shell");
        }
    }
    return 1;
}

int shell_help(char **args) {
    int i;
    printf("Shell\n");
    printf("Type program names and arguments, and hit enter.\n");
    printf("The following are built in:\n");

    for (i = 0; i < shell_num_builtins(); ++i) {
        printf("    %s\n", builtin_str[i]);
    }

    printf("Use the man command for information on other programs.\n");
    return 1;
}

int shell_exit(char **args) {
    return 0;
}

int shell_execute(char **args) {
    int i; 

    if (args[0] == NULL) {
        return 1;
    }

    for (i = 0; i < shell_num_builtins(); ++i) {
        if (strcmp(args[0], builtin_str[i]) == 0) {
            return (*builtin_func[i])(args);
        }
    }

    return shell_launch(args);
}

void shell_loop() {
    char *line;
    char **args;
    int status;

    do {
        printf("> ");
        // Read
        line = shell_read_line();
        // Parse
        args = shell_split_line(line);
        // Execute
        status = shell_execute(args);

        free(line);
        free(args);
    } while (status);
}

int main(int argc, char **argv) {
    // Initialise shell

    // Run command loop.
    shell_loop();

    // Perform shutdown/cleanup.


    return EXIT_SUCCESS;
}
