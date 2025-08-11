# 🐚 Custom Shell in C

A simple Unix-like shell implemented in C, supporting:
- Multiple commands in one line
- Serial execution (`&&`)
- Parallel execution (`&&&`)
- Foreground and background processes
- Basic process management

---

## 🚀 Features

### 1. **Command Execution**
- Supports running any system command (e.g., `ls`, `grep`, `sleep`).
- Foreground and background modes.
- Parallel execution using process forking.

### 2. **Multiple Commands**
- **Serial execution (`&&`)**  
  Runs commands **one after another**, waiting for each to finish:
  ```bash
  sleep 2 && echo "Done"
  ```
- **Parallel execution (`&&&`)**  
  Runs commands **simultaneously**:
  ```bash
  sleep 5 &&& sleep 3 &&& echo "All done"
  ```

### 3. **Foreground and Background Jobs**
- Append `&` at the end of a command to run it in the background:
  ```bash
  sleep 10 &
  ```
- The shell keeps track of background jobs and their statuses.

### 4. **Basic Error Handling**
- Detects missing operands (e.g., `sleep` without an argument).
- Avoids segmentation faults from NULL token parsing.

---

## 📂 File Structure

- `shell.c` - The main shell program with all logic.
- `Makefile` (optional) - To compile the shell program easily.

---

## 🛠️ How to Compile and Run

```bash
make my_shell
./my_shell
```

---

## 💡 Usage Examples

- Run a single command:
  ```bash
  ~$ ls -l
  ```

- Run commands serially:
  ```bash
  ~$ sleep 2 && echo "Done sleeping"
  ```

- Run commands in parallel:
  ```bash
  ~$ sleep 5 &&& sleep 3 &&& echo "Finished"
  ```

- Run command in background:
  ```bash
  ~$ sleep 10 &
  ```

- Change directory:
  ```bash
  ~$ cd /path/to/folder
  ```

- Exit shell:
  ```bash
  ~$ exit
  ```

---

## 🔧 Signal Handling

- Pressing `Ctrl+C` sends `SIGINT` to currently running foreground processes.
- If no foreground process is running, the shell prints a new prompt.

---

## ⚙️ Future Improvements

- Add support for piping (`|`) or I/O redirection (`>`, `<`).
- Add advanced job control (`fg`, `bg`, `jobs` commands).

---

## 📜 License

This project is provided as-is for educational purposes.

---

## 🙋‍♂️ Author

- Mohammad Kashif - Custom Shell Project

