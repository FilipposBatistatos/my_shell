# My Shell
## Or Philip's shell I guess

A shell is a core part of the developer experience. 
It is a small project to get back into programming, while exploring processes and how my most used program actually works.

## Usage
Compile with your favourite C compiler and run
```bash
gcc main.c -o main
./main
```

## Explanation
The basic function of a shell is to parse user input and execute the commands. 
Parsing is straight forward enough, capture every character, tokenise into words by delimiters.

But what happens to the tokens. The shell expects a program name followed by arguments. 
The `shell_launch` function forks the current process and launches the program along with its arguments with `execvp`.
What this means, is that we duplicate the current process into a `parent`, the original task, and the `child`, the copy. 
The copy then runs the command, while the parent waits for the child to finish what it is doing. 

In theory, now with my own shell, I could make a shell, that makes a shell, that makes a shell... 
and every shell is a new child process of the previous task. Here is something fascinating

```c
int shell_launch(char **args)
{
  pid_t pid, wpid;
  int status;

  pid = fork();
  if (pid == 0) {
    // Child process
    if (execvp(args[0], args) == -1) {
      perror("lsh");
    }
    exit(EXIT_FAILURE);
  } else if (pid < 0) {
    // Error forking
    perror("lsh");
  } else {
    // Parent process
    do {
      wpid = waitpid(pid, &status, WUNTRACED);
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));
  }

  return 1;
}
```

Fork gives the parent task the ID of the child task, the child task receives a 0. 
This means that in the above code snippet every line from `pid = fork()` onward is read twice. 
Once by the parent, which falls into the loop waiting for the child to finish, and the child which falls into the `pid == 0` and runs the `exec`.

