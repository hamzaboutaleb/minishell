# 🐚 MiniShell

> A POSIX-compliant interactive shell built from scratch in C — part of the 1337 / 42 Network curriculum.

---

## 📖 Overview

MiniShell is a fully functional Unix shell implemented in C, replicating the core behavior of `bash`. It handles command execution, pipes, redirections, environment variables, built-in commands, and signal handling — all built from the ground up without relying on any shell parsing libraries.

---

## ✨ Features

- **Interactive prompt** with command history
- **Command execution** via `execve` and `PATH` resolution
- **Pipes** `|` — chain multiple commands
- **Redirections** — `<`, `>`, `>>`, `<<` (heredoc)
- **Environment variables** — expansion with `$VAR` and `$?`
- **Built-in commands** — implemented internally without forking
- **Signal handling** — `Ctrl+C` (SIGINT), `Ctrl+\` (SIGQUIT), `Ctrl+D` (EOF)
- **Quote handling** — single `'` and double `"` quotes

---

## 🔧 Built-in Commands

| Command | Description |
|---------|-------------|
| `echo` | Print arguments to stdout (supports `-n` flag) |
| `cd` | Change current directory |
| `pwd` | Print working directory |
| `export` | Set environment variables |
| `unset` | Remove environment variables |
| `env` | Print all environment variables |
| `exit` | Exit the shell with a status code |

---

## 🏗️ Architecture

```
minishell/
├── main.c              # Entry point, REPL loop
├── g_var.h             # Global variable declaration (exit status)
├── tokenizer/          # Lexer — splits input into tokens
├── parser/             # Builds AST from token list
├── execution/          # Executes commands, pipes, redirections
├── utils/              # Helper functions
├── Makefile
└── README.md
```

---

## ⚙️ How It Works

1. **Lexer** — reads raw input and tokenizes it into words, operators, and special characters
2. **Parser** — builds a command structure (AST) from the token list, handling pipes and redirections
3. **Expander** — resolves `$VAR`, `$?`, and quote rules before execution
4. **Executor** — forks child processes, sets up pipes and redirections, and calls `execve`
5. **Built-ins** — executed directly in the parent process without forking

---

## 🚀 Getting Started

### Prerequisites

- Linux or macOS
- GCC compiler
- GNU Make
- `readline` library

### Build

```bash
git clone https://github.com/hamzaboutaleb/minishell.git
cd minishell
make
```

### Run

```bash
./minishell
```

---

## 💡 Usage Examples

```bash
# Basic command
minishell$ ls -la

# Pipe
minishell$ cat file.txt | grep "hello" | wc -l

# Redirections
minishell$ echo "hello" > output.txt
minishell$ cat < input.txt >> output.txt

# Heredoc
minishell$ cat << EOF
> hello
> world
> EOF

# Environment variables
minishell$ export NAME=oualid
minishell$ echo $NAME
oualid

# Exit status
minishell$ ls nonexistent
minishell$ echo $?
1
```

---

## 🧪 Testing

```bash
# Run with valgrind to check for memory leaks
valgrind --leak-check=full ./minishell

# Compare behavior with bash
bash --posix
```

---

## 📚 Key Concepts Learned

- **Process management** — `fork()`, `execve()`, `waitpid()`
- **File descriptors** — `dup2()`, `pipe()`, `open()`, `close()`
- **Signal handling** — `sigaction()`, signal masking
- **Memory management** — no leaks, careful heap allocation
- **POSIX standards** — compliant shell behavior

---

## 🎁 Bonus Features

- **`&&` (AND operator)** — execute next command only if previous succeeded
- **`||` (OR operator)** — execute next command only if previous failed
- **`()` (Subshells)** — group commands and control operator precedence

```bash
# AND operator
minishell$ mkdir test && cd test && echo "success"

# OR operator
minishell$ cat file.txt || echo "file not found"

# Combined with subshells
minishell$ (ls nonexistent || echo "failed") && echo "handled"
```

---

## ⚠️ Limitations

- No job control (`bg`, `fg`, `jobs`)
- No scripting mode (interactive only)

---

## 👥 Authors

This project was built as a pair at 1337.

| Author | Contributions |
|--------|---------------|
| **Hamza Boutaleb** ([@hamzaboutaleb](https://github.com/hamzaboutaleb)) | REPL loop (`main.c`), tokenizer/lexer, AST parser and node construction, signal handling, and the utility libraries (`libft`, `get_next_line`, string builder, dynamic arrays) |
| **Oualid Khiar** ([@oualidkhiar](https://github.com/oualidkhiar)) | Execution engine, pipes and redirections, heredoc, variable and wildcard expansion, built-in commands, and AST cleanup |

---

## 📄 License

This project is part of the 1337 / 42 Network curriculum. All rights reserved.