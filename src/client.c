#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>
#include "client.h"
#include "parser.h"
#include "store.h"
#include "persistence.h"

void handle_client(int fd) {
    while (1) {
        char **args = NULL;
        int argc = 0;
        
        if (parse_array(fd, &args, &argc) < 0) break; 
        if (argc == 0) continue;

        if (!strcasecmp(args[0], "PING")) {
            write(fd, "+PONG\r\n", 7);
        } 
        else if (!strcasecmp(args[0], "ECHO") && argc == 2) {
            char buf[512];
            int len = snprintf(buf, sizeof(buf), "$%zu\r\n%s\r\n", strlen(args[1]), args[1]);
            write(fd, buf, len);
        } 
        else if (!strcasecmp(args[0], "SET") && argc >= 3) {
            long long expiry = 0;
            if (argc >= 5) {
                if (!strcasecmp(args[3], "PX")) expiry = now_ms() + atoll(args[4]);
                if (!strcasecmp(args[3], "EX")) expiry = now_ms() + (atoll(args[4]) * 1000);
            }
            store_set(args[1], args[2], expiry);
            write(fd, "+OK\r\n", 5);
        } 
        else if (!strcasecmp(args[0], "GET") && argc == 2) {
            char *val = store_get(args[1]);
            if (val) {
                char buf[512];
                int len = snprintf(buf, sizeof(buf), "$%zu\r\n%s\r\n", strlen(val), val);
                write(fd, buf, len);
                free(val); // Free the duplicate provided by the store
            } else {
                write(fd, "$-1\r\n", 5);
            }
        }
        else if (!strcasecmp(args[0], "SAVE")) {
            persist_save("dump.rdb");
            write(fd, "+OK\r\n", 5);
        }
        else {
            write(fd, "-ERR unknown command\r\n", 22);
        }

        free_args(args, argc);
    }
    close(fd);
}

void* worker(void* arg) {
    int fd = *(int*)arg;
    free(arg);
    handle_client(fd);
    return NULL;
}