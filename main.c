#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* TODO (csv-basics): implement per the lesson description. */
void parse_line(const char * line) {
    if (line[0] == '\0') return;

    char curr;
    size_t cursor = 0;
    while(curr != '\n' || curr != '\0') {
        curr = line[cursor];
        if (curr == ',') printf(" | ");
        else putchar(curr);
        cursor++;
    }
    return;
}

int main(void) {
    char line[1024];
    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n' || line[0] == 0) continue;
        printf("TODO\n");
        parse_line(line);
    }
    return 0;
}
