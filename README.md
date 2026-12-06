*This project has been created as part of the 42 curriculum by balmaras and sal-bost.*

# Minishell

## Description
The objective of this project is to create a simple shell.

This project is a deep dive into the world of Unix system calls, process management, and the intricate dance between file descriptors and memory.

Our goal was to build a robust, leak-free, and functional command-line interpreter.

Our implementation of Minishell covers the following requirements:

Display a prompt while waiting for a new command.

Search and launch the right executable (based on the PATH variable or using a relative/absolute path).

Implement Built-ins:

- echo with option -n.

- cd.

- pwd.

- export.

- unset.

- env.

- exit.

-- Handle Redirections:

- < , >  redirects input and output.

- << (heredoc) reads input until a line containing the delimiter is seen , >> redirects output in append mode.

- Pipes (|): The output of each command in the pipeline is connected to the input of the next command via a pipe.

- Environment Variables: Expands VAR and $? (exit status of the last pipeline).

--Signals:

- ctrl-C displays a new prompt on a new line.

- ctrl-D exits the shell.

- ctrl-\ does nothing.

Technical Implementation
We structured the project into four main stages:

- Parsing: Using a Lexer to tokenize the input and a Parser to build a command structure.

- Expansion: Handling quotes (single/double) and environment variable replacement.

- Redirections: Managing file descriptors using dup2 before command execution.

- Execution: Forking child processes and using execve for system commands, while handling pipes sequentially.

## Instructions
To build and run the project, follow these steps in your terminal:

### Compilation
Our project includes a robust Makefile that handles dependencies and compilation with strict flags (-Wall -Wextra -Werror).

	make

This will generate an executable named *minishell*.

### Launching the Shell
Once compiled, you can start the interpreter:

	./minishell

### Running Commands
You can now use it just like Bash. Try:

	ls -l | grep "m" > output.txt

### Cleaning Up
To remove object files:

	make clean

To remove all generated files including the executable:

	make fclean

### Exiting
To leave the shell, you can either:

- Type exit.

		exit

- Press Ctrl+D (EOF).

## Resources
During the development, we relied on the following resources:

- The Linux Programming Interface: A fundamental book for understanding fork(), execve(), and waitpid().
https://man7.org/tlpi/

- GNU Bash Reference Manual: Our primary reference for determining the correct behavior of the shell.
https://www.gnu.org/software/bash/manual/

- Signals in C - GeeksforGeeks: A clear guide on asynchronous event handling.
https://www.geeksforgeeks.org/c/signals-c-language/

- Unix Pipeline Implementation: A visual breakdown of how pipes and file descriptors interact.
https://www.rozmichelle.com/pipes-forks-dups/

-Appendix E. Exit Codes With Special Meanings
https://tldp.org/LDP/abs/html/exitcodes.html


## AI Usage
During the development of Minishell, AI tools were utilized for educational and quality assurance purposes, as follows:

- Conceptual Learning: We consulted AI to gain a deeper understanding of complex Unix systems programming concepts, such as the relationship between pipe(), fork(), and file descriptor management.

- Edge-Case Discovery: AI was used to generate comprehensive "Test Cases" (including signals, pipe hangs, and redirection edge-cases) to challenge our implementation and ensure its robustness against real-world scenarios.

- Debugging Logic: We used AI as a sounding board to explain certain logic flows and to help interpret system error codes, which guided us in manually refining our error handling.