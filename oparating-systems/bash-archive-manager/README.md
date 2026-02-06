# 🐧 Linux Archive Manager (Bash + Zenity)

A robust shell script designed to automate file archiving operations on Linux systems. It features a Graphical User Interface (GUI) built with **Zenity**, allowing users to pack, unpack, and modify archives without using the command line manually.

## ⚙️ Key Features
* **Interactive GUI**: Uses `zenity` to provide file selection dialogs, progress bars, and error handling windows.
* **Archive Operations**:
    * **Pack**: Create `.zip` archives from multiple selected files.
    * **Unpack**: Extract archives to a specified directory.
    * **Edit**: Add/Remove files from existing archives or rename them safely.
* **System Integration**:
    * Utilizes core Linux tools: `zip`, `unzip`, `find`, `mktemp` (for safe temporary directory handling).
    * Includes a custom **Man Page** (manual) for documentation.

## 🛠️ Tech Stack
* **Language**: Bash Scripting
* **Dependencies**: `zenity` (for GUI), `zip/unzip`
* **OS**: Linux (tested on Ubuntu/Debian based distributions)

## 🚀 How to Run
1.  Make the script executable:
    ```bash
    chmod +x archive_manager.sh
    ```
2.  Run the application:
    ```bash
    ./archive_manager.sh
    ```
3.  To view the manual:
    ```bash
    man ./archive_manager.man
    ```

## 📸 Code Snippet (Safe Temp Directory)
*Demonstrates secure handling of temporary files during archive modification:*
```bash
# Creating a secure temporary directory
temp_katalog=$(mktemp -d)

# Unpacking to temp to modify contents
unzip "$archiwum" -d "$temp_katalog" > /dev/null

# ... modification logic ...

# Cleaning up
rm -rf "$temp_katalog"