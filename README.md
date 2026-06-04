# 🐚 Mini Shell (Linux Shell Implementation)

A simplified implementation of a Linux Shell developed in **C Programming**. The project replicates core functionalities of a Unix/Linux shell including command execution, built-in commands, piping, signal handling, process management, job control, and environment variable support.

---

## 🚀 Features

- Execute External Linux Commands
- Built-in Commands Support
- Command Parsing
- Pipe (`|`) Handling
- Process Creation using `fork()`
- Program Execution using `execvp()`
- Job Control (`fg`, `bg`, `jobs`)
- Signal Handling (`SIGINT`, `SIGTSTP`, `SIGCHLD`)
- Environment Variable Handling
- Custom Prompt (PS1)
- Process Synchronization using `waitpid()`

---

## ⚙️ Tech Stack

| Component | Technology |
|------------|------------|
| Language | C |
| Platform | Linux |
| Concepts | Operating Systems |
| APIs | POSIX System Calls |
| IPC | Pipes |
| Process Control | fork(), execvp(), waitpid() |
| Signals | SIGINT, SIGTSTP, SIGCHLD |

---

## 📂 Project Structure

```text
MiniShell/
│
├── main.c
├── fun.c
├── header.h
├── cmnds.txt
└── README.md
```

---

## 🧠 Shell Architecture

```text
User Input
     │
     ▼
Command Parser
     │
 ┌───┴────┐
 │        │
 ▼        ▼
Built-in  External
Commands  Commands
 │         │
 ▼         ▼
Execute   fork()
            │
            ▼
         execvp()
```

---

## 📌 Supported Built-in Commands

```bash
cd
pwd
echo
exit
```

### Examples

```bash
minishell$ pwd
/home/user
```

```bash
minishell$ cd Documents
```

```bash
minishell$ echo Hello World
Hello World
```

```bash
minishell$ exit
```

---

## 📌 Environment Variables

### Process ID

```bash
echo $$
```

Output:

```text
12345
```

### Exit Status

```bash
echo $?
```

Output:

```text
0
```

### Shell Path

```bash
echo $SHELL
```

Output:

```text
/bin/bash
```

---

## 🔗 Pipe Support

Supports single and multiple command pipelines.

Example:

```bash
ls | grep txt
```

Example:

```bash
cat file.txt | grep hello | wc
```

Implementation uses:

```c
pipe()
dup2()
fork()
execvp()
```

---

## 🎛️ Job Control

### List Background Jobs

```bash
jobs
```

### Bring Job to Foreground

```bash
fg
```

### Continue Job in Background

```bash
bg
```

---

## ⚡ Signal Handling

### Ctrl + C

```text
SIGINT
```

Prevents shell termination.

### Ctrl + Z

```text
SIGTSTP
```

Stops running process and stores it in job list.

### Child Process Completion

```text
SIGCHLD
```

Handles terminated child processes.

---

## 🎨 Custom Prompt Support

Default Prompt:

```bash
minishell$
```

Change Prompt:

```bash
PS1=myShell
```

Output:

```bash
myShell
```

---

## 🔧 Compilation

```bash
gcc main.c fun.c -o minishell
```

---

## ▶️ Execution

```bash
./minishell
```

Output:

```text
minishell$
```

---

## 📋 Sample Execution

```bash
minishell$ pwd
/home/dheeraj

minishell$ ls

main.c
fun.c
header.h

minishell$ echo Hello
Hello

minishell$ ls | grep .c

main.c
fun.c
```

---

## 🎯 Key Concepts Demonstrated

- Linux Shell Design
- Process Creation
- Parent-Child Relationship
- Signal Handling
- Pipes and IPC
- Process Synchronization
- Job Control
- Command Parsing
- Environment Variables
- POSIX System Calls

---

## 📈 Future Enhancements

- Command History
- Arrow Key Navigation
- Auto Completion (Tab Support)
- Input/Output Redirection
- Background Process IDs
- Multiple Job Tracking
- Shell Scripting Support
- Command Aliases

---

## 👨‍💻 Author

**Sai Dheeraj Reddy**
---

⭐ If you found this project useful, consider giving it a star.
