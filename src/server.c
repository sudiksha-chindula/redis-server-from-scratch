#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include "client.h"
#include "persistence.h"

#define PORT 6379

int main() {
    // 1. Load any existing data from disk before listening
    persist_load("dump.rdb");
    
    // 2. Setup Network socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(PORT)
    };

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("Bind failed");
        return 1;
    }
    
    listen(server_fd, 10);
    printf("Redis Lite listening on port %d...\n", PORT);

    // 3. Accept loop
    while (1) {
        int *client_fd = malloc(sizeof(int));
        *client_fd = accept(server_fd, NULL, NULL);
        if (*client_fd < 0) { 
            free(client_fd); 
            continue; 
        }
        
        pthread_t tid;
        pthread_create(&tid, NULL, worker, client_fd);
        pthread_detach(tid);
    }
    return 0;
}