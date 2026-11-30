// Make with the assistance of this article:
// https://brennan.io/2015/01/16/write-a-shell-in-c/

#include <stdlib.h>
#include <stdio.h>

#define SHELL_READ_BUFSIZE 4000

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
            buffer += SHELL_READ_BUFSIZE;
            if (!buffer) {
                fprintf(stderr, "shell: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }
    }
}

void shell_loop() {
    char *line;
    char **args;
    int status;

    do {
        printf("> ");
        // Read
        line = shell_read_line();
        printf("%s\n", line);
        // Parse
        //args = shell_split_line(line);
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
