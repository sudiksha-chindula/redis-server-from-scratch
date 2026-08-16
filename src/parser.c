#include <stdlib.h>
#include <unistd.h>
#include "parser.h"

int read_line(int fd, char *buf, int size) {
    int i = 0; char c;
    while (i < size - 1) {
        if (read(fd, &c, 1) <= 0) return -1;
        if (c == '\r') { read(fd, &c, 1); break; }
        buf[i++] = c;
    }
    buf[i] = '\0';
    return i;
}

int parse_array(int fd, char ***args, int *argc) {
    char line[256];
    if (read_line(fd, line, sizeof(line)) <= 0) return -1;
    if (line[0] != '*') return -1; 
    
    *argc = atoi(line + 1);
    *args = malloc(sizeof(char*) * (*argc));
    
    for (int i = 0; i < *argc; i++) {
        if (read_line(fd, line, sizeof(line)) <= 0) return -1;
        if (line[0] != '$') return -1; 
        
        int len = atoi(line + 1);
        (*args)[i] = malloc(len + 1);
        
        int total = 0;
        while (total < len) {
            int n = read(fd, (*args)[i] + total, len - total);
            if (n <= 0) return -1;
            total += n;
        }
        (*args)[i][len] = '\0';
        read(fd, line, 2); // consume \r\n
    }
    return 0;
}

void free_args(char **args, int argc) {
    for (int i = 0; i < argc; i++) free(args[i]);
    free(args);
}