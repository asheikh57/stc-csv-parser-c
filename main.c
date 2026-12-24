#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Set the delimiter as a global variable, so that it can referenced everywhere and mutated.
char g_delimiter = ',';

// Define command string offsets for the string to limit copies but not screw everything up.
size_t g_delimiter_offset = strlen("DELIMITER ");
size_t g_parse_offset = strlen("PARSE ");

// List the type of commands, seems overkill but it's extensible later on
typedef enum Command { 
    DELIMITER, 
    PARSE, 
    UNKNOWN 
} Command;


/**
 * Parses out the command portion of the incoming line
*/
Command read_command(const char * raw_line) {
    char cmd_str[64];
    size_t cmd_len = strcspn(raw_line, " ");
    snprintf(cmd_str, sizeof(cmd_str), "%.*s", (int) cmd_len, raw_line);
    Command cmd = UNKNOWN; 

    if (strcmp(cmd_str, "DELIMITER") == 0) cmd = DELIMITER;
    else if (strcmp(cmd_str, "PARSE") == 0) cmd = PARSE;

    return cmd;
}

/**
 * Using the same rules as strcmp, so that return 0 is true or success.
 * checks against a global string of delimiters
 */
int is_valid_delimiter(const char delimiter) {
    // for now just have it always return 0: success
    return 0;
}

/**
 * Parses out the delimiter and executes the change in delimiter
 */
int parse_delimiter_line(const char * line) {
    char delim = line[0];
    if (delim == '\0' || (is_valid_delimiter(delim) != 0)) return 1;
    g_delimiter = line[0];
    printf("OK\n");
    return 0;
}

/** 
 * parse_line reads in a .csv line, it is used when the parse command is parsed in
*/
int parse_csv_line(const char * line) {
    if (line[0] == '\0') return 1;

    char curr;
    size_t cursor = 0;
    while(curr != '\n') {
        curr = line[cursor];
        if (curr == g_delimiter) printf(" | ");
        else putchar(curr);
        cursor++;
    }
    return 0;
}

int execute_command(Command cmd, const char * raw_line) {
    int ret;

    switch (cmd) {
        case DELIMITER:
           ret = parse_delimiter_line(raw_line + g_delimiter_offset); 
           break;

        case PARSE:
           ret = parse_csv_line(raw_line + g_parse_offset); 
           return ret;
           break;

        case UNKNOWN:
           return 1;
           break;
    }
    return 1;
}

int main(void) {
    char line[1024];
    Command cmd = UNKNOWN;
    int stat = 0;

    // Main loop
    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n' || line[0] == 0) continue;
        //parse_line(line);
        cmd = read_command(line);
        execute_command(cmd, line);
    }
    return 0;
}