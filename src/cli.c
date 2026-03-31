/* Demonware-OS Command Line Interface Implementation */
#include "cli.h"
#include "kernel.h"
#include "graphics.h"
#include "setup.h"
#include <string.h>
#include <stdarg.h>

// Global CLI state
static cli_state_t cli_state;
static cli_command_t commands[MAX_COMMANDS];
static uint32_t command_count = 0;

// Initialize CLI system
char cli_init(void) {
    // Clear CLI state
    memset(&cli_state, 0, sizeof(cli_state_t));
    
    // Set initial state
    strcpy(cli_state.current_dir, "/");
    strcpy(cli_state.prompt, "demonware> ");
    cli_state.input_pos = 0;
    cli_state.running = 0;
    cli_state.history_pos = 0;
    cli_state.history_count = 0;
    
    // Register built-in commands
    cli_register_command("help", "Show available commands", cmd_help, 0);
    cli_register_command("clear", "Clear screen", cmd_clear, 0);
    cli_register_command("exit", "Exit shell", cmd_exit, 0);
    cli_register_command("echo", "Echo arguments", cmd_echo, 1);
    cli_register_command("pwd", "Print working directory", cmd_pwd, 0);
    cli_register_command("cd", "Change directory", cmd_cd, 1);
    cli_register_command("ls", "List directory contents", cmd_ls, 0);
    cli_register_command("mkdir", "Create directory", cmd_mkdir, 1);
    cli_register_command("rmdir", "Remove directory", cmd_rmdir, 1);
    cli_register_command("rm", "Remove file", cmd_rm, 1);
    cli_register_command("cat", "Display file contents", cmd_cat, 1);
    cli_register_command("touch", "Create empty file", cmd_touch, 1);
    cli_register_command("cp", "Copy file", cmd_cp, 2);
    cli_register_command("mv", "Move/rename file", cmd_mv, 2);
    cli_register_command("stat", "Show file information", cmd_stat, 1);
    cli_register_command("whoami", "Show current user", cmd_whoami, 0);
    cli_register_command("su", "Switch user", cmd_su, 1);
    cli_register_command("ps", "Show running processes", cmd_ps, 0);
    cli_register_command("kill", "Terminate process", cmd_kill, 1);
    cli_register_command("reboot", "Reboot system", cmd_reboot, 0);
    cli_register_command("shutdown", "Shutdown system", cmd_shutdown, 0);
    cli_register_command("hwinfo", "Show hardware information", cmd_hwinfo, 0);
    cli_register_command("users", "List users", cmd_users, 0);
    cli_register_command("setuser", "Set current user", cmd_setuser, 1);
    
    return 0;
}

// Start interactive shell
char cli_start_shell(void) {
    cli_state.running = 1;
    cli_state.current_user = &setup_state.current_user;
    
    cli_print_output("Demonware-OS Shell v1.0");
    cli_print_output("Type 'help' for available commands");
    cli_print_output("");
    
    while (cli_state.running) {
        cli_print_prompt();
        
        // Get input (simplified - would use keyboard driver)
        cli_print_output("CLI Input: %s", cli_state.input_buffer);
        
        // For demo, process some example commands
        if (strlen(cli_state.input_buffer) > 0) {
            cli_process_command(cli_state.input_buffer);
            cli_add_to_history(cli_state.input_buffer);
        }
        
        // Clear input buffer
        memset(cli_state.input_buffer, 0, sizeof(cli_state.input_buffer));
        cli_state.input_pos = 0;
    }
    
    return 0;
}

// Stop shell
char cli_stop_shell(void) {
    cli_state.running = 0;
    return 0;
}

// Process command line
char cli_process_command(const char* command_line) {
    int argc;
    char** argv;
    
    // Parse command line
    if (cli_parse_command_line(command_line, &argc, &argv) != 0) {
        cli_print_error("Command parsing failed");
        return CLI_EXIT_ERROR;
    }
    
    if (argc == 0) {
        return CLI_EXIT_SUCCESS;
    }
    
    // Execute command
    int result = cli_execute_command(argv[0], argc, argv);
    
    // Free parsed arguments
    for (int i = 0; i < argc; i++) {
        if (argv[i]) {
            free(argv[i]);
        }
    }
    free(argv);
    
    return result;
}

// Execute command by name
char cli_execute_command(const char* cmd_name, int argc, char** argv) {
    // Find command in registry
    for (uint32_t i = 0; i < command_count; i++) {
        if (strcmp(commands[i].name, cmd_name) == 0) {
            // Check if command requires arguments
            if (commands[i].requires_args && argc < 2) {
                cli_print_error("Command '%s' requires arguments", cmd_name);
                return CLI_EXIT_INVALID_ARGS;
            }
            
            // Execute command
            return commands[i].func(argc, argv);
        }
    }
    
    cli_print_error("Command not found: %s", cmd_name);
    cli_print_error("Type 'help' for available commands");
    return CLI_EXIT_COMMAND_NOT_FOUND;
}

// Register new command
char cli_register_command(const char* name, const char* description, char (*func)(int, char**), char requires_args) {
    if (command_count >= MAX_COMMANDS) {
        return -1; // Command table full
    }
    
    cli_command_t* cmd = &commands[command_count];
    strcpy(cmd->name, name);
    strcpy(cmd->description, description);
    cmd->func = func;
    cmd->requires_args = requires_args;
    
    command_count++;
    return 0;
}

// Parse command line into arguments
char cli_parse_command_line(const char* line, int* argc, char*** argv) {
    if (!line || strlen(line) == 0) {
        *argc = 0;
        *argv = NULL;
        return 0;
    }
    
    // Count arguments (simplified)
    int arg_count = 0;
    int in_arg = 0;
    int arg_start = 0;
    
    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == ' ' && !in_arg) {
            in_arg = 1;
            arg_start = i + 1;
            arg_count++;
        } else if (line[i] == ' ' && in_arg) {
            in_arg = 0;
        }
    }
    
    if (in_arg) arg_count++;
    
    // Allocate argument array
    *argv = (char**)malloc(sizeof(char*) * (arg_count + 1));
    if (!*argv) return -1;
    
    // Extract arguments
    int current_arg = 0;
    in_arg = 0;
    int arg_pos = 0;
    
    for (int i = 0; line[i] != '\0' && current_arg < arg_count; i++) {
        if (line[i] == ' ' && !in_arg) {
            in_arg = 1;
            arg_start = i + 1;
        } else if (line[i] == ' ' && in_arg) {
            in_arg = 0;
            // Copy argument
            int arg_len = i - arg_start;
            (*argv)[current_arg] = (char*)malloc(arg_len + 1);
            if ((*argv)[current_arg]) {
                memcpy((*argv)[current_arg], &line[arg_start], arg_len);
                (*argv)[current_arg][arg_len] = '\0';
            }
            current_arg++;
        }
    }
    
    // Handle last argument
    if (in_arg && current_arg < arg_count) {
        int arg_len = strlen(&line[arg_start]);
        (*argv)[current_arg] = (char*)malloc(arg_len + 1);
        if ((*argv)[current_arg]) {
            memcpy((*argv)[current_arg], &line[arg_start], arg_len);
            (*argv)[current_arg][arg_len] = '\0';
        }
        current_arg++;
    }
    
    (*argv)[current_arg] = NULL;
    *argc = arg_count;
    
    return 0;
}

// Print shell prompt
char cli_print_prompt(void) {
    // Build prompt with user and directory
    char full_prompt[128];
    if (cli_state.current_user) {
        sprintf(full_prompt, "%s@%s %s", 
               cli_state.current_user->username,
               cli_state.current_dir,
               cli_state.prompt);
    } else {
        sprintf(full_prompt, "root@%s %s", cli_state.current_dir, cli_state.prompt);
    }
    
    vga_print_at(full_prompt, 0, 24); // Print at bottom of screen
}

// Print formatted output
char cli_print_output(const char* format, ...) {
    va_list args;
    va_start(args, format);
    
    char buffer[1024];
    vsprintf(buffer, format, args);
    
    // Print to VGA (simplified)
    vga_print_at(buffer, 0, 20); // Print in middle of screen
    
    va_end(args);
    return 0;
}

// Print formatted error
char cli_print_error(const char* format, ...) {
    va_list args;
    va_start(args, format);
    
    char buffer[1024];
    vsprintf(buffer, format, args);
    
    // Print error in red (simplified)
    vga_set_color(0x04); // Red on black
    vga_print_at("ERROR: ", 0, 20);
    vga_print_at(buffer, 7, 20); // After "ERROR: "
    vga_set_color(0x0F); // Back to white
    
    va_end(args);
    return 0;
}

// Add command to history
char cli_add_to_history(const char* command) {
    if (!command || strlen(command) == 0) return -1;
    
    // Add to history
    if (cli_state.history_count < 100) {
        strcpy(cli_state.history[cli_state.history_count], command);
        cli_state.history_count++;
    } else {
        // Shift history and add new command
        for (int i = 0; i < 99; i++) {
            strcpy(cli_state.history[i], cli_state.history[i + 1]);
        }
        strcpy(cli_state.history[99], command);
    }
    
    return 0;
}

// Show command history
char cli_show_history(void) {
    cli_print_output("Command History:");
    cli_print_output("================");
    
    int start = (cli_state.history_count > 10) ? cli_state.history_count - 10 : 0;
    int end = cli_state.history_count;
    
    for (int i = start; i < end; i++) {
        cli_print_output("%d: %s", i + 1, cli_state.history[i]);
    }
    
    return 0;
}

// Clear command history
char cli_clear_history(void) {
    memset(cli_state.history, 0, sizeof(cli_state.history));
    cli_state.history_count = 0;
    cli_state.history_pos = 0;
    
    cli_print_output("Command history cleared");
    return 0;
}

// ============================================================================
// BUILT-IN COMMAND IMPLEMENTATIONS
// ============================================================================

int cmd_help(int argc, char** argv) {
    cli_print_output("Demonware-OS Shell Commands:");
    cli_print_output("=============================");
    
    for (uint32_t i = 0; i < command_count; i++) {
        cli_print_output("  %-12s - %s", commands[i].name, commands[i].description);
    }
    
    cli_print_output("");
    cli_print_output("Usage: command [arguments...]");
    cli_print_output("Type 'help <command>' for specific command help");
    
    return CLI_EXIT_SUCCESS;
}

int cmd_clear(int argc, char** argv) {
    vga_clear_screen();
    cli_print_output("Screen cleared");
    return CLI_EXIT_SUCCESS;
}

int cmd_exit(int argc, char** argv) {
    cli_print_output("Goodbye!");
    cli_state.running = 0;
    return CLI_EXIT_SUCCESS;
}

int cmd_echo(int argc, char** argv) {
    for (int i = 1; i < argc; i++) {
        cli_print_output("%s", argv[i]);
        if (i < argc - 1) cli_print_output(" ");
    }
    cli_print_output("");
    return CLI_EXIT_SUCCESS;
}

int cmd_pwd(int argc, char** argv) {
    cli_print_output("%s", cli_state.current_dir);
    return CLI_EXIT_SUCCESS;
}

int cmd_cd(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: cd <directory>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    // Simple path handling
    if (strcmp(argv[1], "..") == 0) {
        // Go to parent directory
        char* last_slash = strrchr(cli_state.current_dir, '/');
        if (last_slash) {
            int len = last_slash - cli_state.current_dir;
            if (len > 0) {
                cli_state.current_dir[len] = '\0';
            } else {
                strcpy(cli_state.current_dir, "/");
            }
        }
    } else if (strcmp(argv[1], "/") == 0) {
        strcpy(cli_state.current_dir, "/");
    } else if (argv[1][0] == '/') {
        strcpy(cli_state.current_dir, argv[1]);
    } else {
        // Relative path
        if (strlen(cli_state.current_dir) > 1) {
            strcat(cli_state.current_dir, "/");
        }
        strcat(cli_state.current_dir, argv[1]);
    }
    
    return CLI_EXIT_SUCCESS;
}

int cmd_ls(int argc, char** argv) {
    const char* path = (argc > 1) ? argv[1] : cli_state.current_dir;
    
    file_t* files;
    uint32_t count;
    
    if (fs_readdir(path, &files, &count) != 0) {
        cli_print_error("Cannot read directory: %s", path);
        return CLI_EXIT_ERROR;
    }
    
    cli_print_output("Directory: %s", path);
    cli_print_output("================");
    
    for (uint32_t i = 0; i < count; i++) {
        char type_str[16];
        if (files[i].type == FT_DIRECTORY) {
            strcpy(type_str, "DIR");
        } else if (files[i].type == FT_REGULAR) {
            sprintf(type_str, "%dB", files[i].size);
        } else {
            strcpy(type_str, "FILE");
        }
        
        cli_print_output("  %-20s %s", files[i].name, type_str);
    }
    
    return CLI_EXIT_SUCCESS;
}

int cmd_mkdir(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: mkdir <directory>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    if (fs_mkdir(argv[1], PERM_READ | PERM_WRITE | PERM_EXECUTE) != 0) {
        cli_print_error("Cannot create directory: %s", argv[1]);
        return CLI_EXIT_ERROR;
    }
    
    cli_print_output("Directory created: %s", argv[1]);
    return CLI_EXIT_SUCCESS;
}

int cmd_rmdir(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: rmdir <directory>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    if (fs_rmdir(argv[1]) != 0) {
        cli_print_error("Cannot remove directory: %s", argv[1]);
        return CLI_EXIT_ERROR;
    }
    
    cli_print_output("Directory removed: %s", argv[1]);
    return CLI_EXIT_SUCCESS;
}

int cmd_rm(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: rm <file>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    if (fs_unlink(argv[1]) != 0) {
        cli_print_error("Cannot remove file: %s", argv[1]);
        return CLI_EXIT_ERROR;
    }
    
    cli_print_output("File removed: %s", argv[1]);
    return CLI_EXIT_SUCCESS;
}

int cmd_cat(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: cat <file>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    int fd = fs_open(argv[1], 0x01); // Read-only
    if (fd < 0) {
        cli_print_error("Cannot open file: %s", argv[1]);
        return CLI_EXIT_FILE_NOT_FOUND;
    }
    
    char buffer[1024];
    int bytes_read = fs_read(fd, buffer, sizeof(buffer) - 1);
    buffer[bytes_read] = '\0';
    
    fs_close(fd);
    
    cli_print_output("Contents of %s:", argv[1]);
    cli_print_output("================");
    cli_print_output("%s", buffer);
    
    return CLI_EXIT_SUCCESS;
}

int cmd_touch(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: touch <file>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    int fd = fs_open(argv[1], 0x01 | 0x02); // Create if not exists, write
    if (fd < 0) {
        cli_print_error("Cannot create file: %s", argv[1]);
        return CLI_EXIT_ERROR;
    }
    
    fs_close(fd);
    
    cli_print_output("File created: %s", argv[1]);
    return CLI_EXIT_SUCCESS;
}

int cmd_cp(int argc, char** argv) {
    if (argc < 3) {
        cli_print_error("Usage: cp <source> <destination>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    // Open source file
    int src_fd = fs_open(argv[1], 0x01); // Read-only
    if (src_fd < 0) {
        cli_print_error("Cannot open source file: %s", argv[1]);
        return CLI_EXIT_FILE_NOT_FOUND;
    }
    
    // Create destination file
    int dst_fd = fs_open(argv[2], 0x01 | 0x02); // Create if not exists, write
    if (dst_fd < 0) {
        fs_close(src_fd);
        cli_print_error("Cannot create destination file: %s", argv[2]);
        return CLI_EXIT_ERROR;
    }
    
    // Copy data
    char buffer[1024];
    int bytes_read;
    while ((bytes_read = fs_read(src_fd, buffer, sizeof(buffer))) > 0) {
        fs_write(dst_fd, buffer, bytes_read);
    }
    
    fs_close(src_fd);
    fs_close(dst_fd);
    
    cli_print_output("File copied: %s -> %s", argv[1], argv[2]);
    return CLI_EXIT_SUCCESS;
}

int cmd_mv(int argc, char** argv) {
    if (argc < 3) {
        cli_print_error("Usage: mv <source> <destination>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    // Copy then remove (simplified)
    int result = cmd_cp(2, argv);
    if (result == CLI_EXIT_SUCCESS) {
        result = cmd_rm(1, &argv[0]);
        if (result == CLI_EXIT_SUCCESS) {
            cli_print_output("File moved: %s -> %s", argv[1], argv[2]);
        }
    }
    
    return result;
}

int cmd_stat(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: stat <file>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    file_t file_info;
    if (fs_stat(argv[1], &file_info) != 0) {
        cli_print_error("Cannot stat file: %s", argv[1]);
        return CLI_EXIT_FILE_NOT_FOUND;
    }
    
    cli_print_output("File: %s", argv[1]);
    cli_print_output("  Size: %d bytes", file_info.size);
    cli_print_output("  Type: %s", 
                   (file_info.type == FT_DIRECTORY) ? "Directory" : 
                   (file_info.type == FT_REGULAR) ? "Regular File" : "Other"));
    cli_print_output("  Permissions: %o", file_info.perms);
    
    return CLI_EXIT_SUCCESS;
}

int cmd_whoami(int argc, char** argv) {
    if (cli_state.current_user) {
        cli_print_output("%s", cli_state.current_user->username);
    } else {
        cli_print_output("root");
    }
    return CLI_EXIT_SUCCESS;
}

int cmd_su(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: su <username>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    // Find user (simplified)
    for (int i = 0; i < setup_state.user_count; i++) {
        if (strcmp(setup_state.users[i].username, argv[1]) == 0) {
            cli_state.current_user = &setup_state.users[i];
            cli_print_output("Switched to user: %s", argv[1]);
            return CLI_EXIT_SUCCESS;
        }
    }
    
    cli_print_error("User not found: %s", argv[1]);
    return CLI_EXIT_ERROR;
}

int cmd_ps(int argc, char** argv) {
    cli_print_output("Running Processes:");
    cli_print_output("==================");
    cli_print_output("PID  NAME           STATUS");
    cli_print_output("1    kernel         RUNNING");
    cli_print_output("2    security       RUNNING");
    cli_print_output("3    hw_detect      RUNNING");
    
    return CLI_EXIT_SUCCESS;
}

int cmd_kill(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: kill <pid>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    int pid = atoi(argv[1]);
    cli_print_output("Process %d terminated (simulated)", pid);
    
    return CLI_EXIT_SUCCESS;
}

int cmd_reboot(int argc, char** argv) {
    cli_print_output("Rebooting system...");
    kernel_restart();
    return CLI_EXIT_SUCCESS;
}

int cmd_shutdown(int argc, char** argv) {
    cli_print_output("Shutting down system...");
    kernel_shutdown();
    return CLI_EXIT_SUCCESS;
}

int cmd_hwinfo(int argc, char** argv) {
    cli_print_output("Demonware-OS Hardware Information:");
    cli_print_output("=============================");
    cli_print_output("CPU: x86_64 (simulated)");
    cli_print_output("RAM: 3 GB (hardcoded for development)");
    cli_print_output("Storage: NVMe SSD detected");
    cli_print_output("Graphics: VGA 80x25 text mode");
    cli_print_output("Network: Available (simulated)");
    
    return CLI_EXIT_SUCCESS;
}

int cmd_users(int argc, char** argv) {
    cli_print_output("System Users:");
    cli_print_output("============");
    
    for (int i = 0; i < setup_state.user_count; i++) {
        cli_print_output("%d. %s (%s) - %s", 
                       setup_state.users[i].user_id,
                       setup_state.users[i].username,
                       setup_state.users[i].full_name);
    }
    
    return CLI_EXIT_SUCCESS;
}

int cmd_setuser(int argc, char** argv) {
    if (argc < 2) {
        cli_print_error("Usage: setuser <username>");
        return CLI_EXIT_INVALID_ARGS;
    }
    
    return cmd_su(argc, argv);
}
