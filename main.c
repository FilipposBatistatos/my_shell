// Make with the assistance of this article:
// https://brennan.io/2015/01/16/write-a-shell-in-c/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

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

int shell_execute(char **args) {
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
        printf("%s\n", *args);
        // Execute
        //status = shell_execute(args);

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
