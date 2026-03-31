/* Demonware-OS Command Line Interface */
#ifndef CLI_H
#define CLI_H

#include "types.h"
#include "fs.h"
#include "setup.h"

// Command structure
typedef struct {
    char name[32];                // Command name
    char description[128];          // Command description
    char (*func)(int argc, char** argv);  // Command function
    char requires_args;            // Command requires arguments
} cli_command_t;

// Command result structure
typedef struct {
    int exit_code;               // Command exit code (0 = success)
    char output[1024];           // Command output
    uint32_t output_length;       // Length of output
} cli_result_t;

// Shell state structure
typedef struct {
    char current_dir[512];         // Current working directory
    char prompt[64];              // Shell prompt
    char input_buffer[512];        // Input buffer
    uint32_t input_pos;          // Current input position
    uint8_t running;              // Shell is running
    user_profile_t* current_user;  // Current user
    char command_history[100][512]; // Command history
    uint32_t history_pos;         // Current history position
    uint32_t history_count;       // Number of commands in history
} cli_state_t;

// Built-in commands
#define MAX_COMMANDS 50

// Command exit codes
#define CLI_EXIT_SUCCESS 0
#define CLI_EXIT_ERROR 1
#define CLI_EXIT_INVALID_ARGS 2
#define CLI_EXIT_FILE_NOT_FOUND 3
#define CLI_EXIT_PERMISSION_DENIED 4
#define CLI_EXIT_COMMAND_NOT_FOUND 127

// CLI functions
char cli_init(void);
char cli_start_shell(void);
char cli_stop_shell(void);
char cli_process_command(const char* command_line);
char cli_execute_command(const char* cmd_name, int argc, char** argv);
char cli_register_command(const char* name, const char* description, char (*func)(int, char**), char requires_args);
char cli_unregister_command(const char* name);
char cli_parse_command_line(const char* line, int* argc, char*** argv);
char cli_print_prompt(void);
char cli_print_output(const char* format, ...);
char cli_print_error(const char* format, ...);
char cli_add_to_history(const char* command);
char cli_show_history(void);
char cli_clear_history(void);

// Built-in command functions
int cmd_help(int argc, char** argv);
int cmd_clear(int argc, char** argv);
int cmd_exit(int argc, char** argv);
int cmd_echo(int argc, char** argv);
int cmd_pwd(int argc, char** argv);
int cmd_cd(int argc, char** argv);
int cmd_ls(int argc, char** argv);
int cmd_mkdir(int argc, char** argv);
int cmd_rmdir(int argc, char** argv);
int cmd_rm(int argc, char** argv);
int cmd_cat(int argc, char** argv);
int cmd_touch(int argc, char** argv);
int cmd_cp(int argc, char** argv);
int cmd_mv(int argc, char** argv);
int cmd_stat(int argc, char** argv);
int cmd_whoami(int argc, char** argv);
int cmd_su(int argc, char** argv);
int cmd_ps(int argc, char** argv);
int cmd_kill(int argc, char** argv);
int cmd_reboot(int argc, char** argv);
int cmd_shutdown(int argc, char** argv);
int cmd_hwinfo(int argc, char** argv);
int cmd_users(int argc, char** argv);
int cmd_setuser(int argc, char** argv);

#endif // CLI_H
