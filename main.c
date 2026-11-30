// Make with the assistance of this article:
// https://brennan.io/2015/01/16/write-a-shell-in-c/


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
        //Execute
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
