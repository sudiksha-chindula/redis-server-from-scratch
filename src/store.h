#ifndef STORE_H
#define STORE_H

#include <pthread.h>

#define MAX_KEYS 1024

typedef struct {
    char *key;
    char *value;
    long long expiry_ms; // 0 means no expiry
} KeyValue;

// Exposed for the persistence module to iterate safely
extern KeyValue db[MAX_KEYS];
extern int db_size;
extern pthread_mutex_t db_mutex;

long long now_ms();
void store_set(const char *key, const char *value, long long expiry_ms);
char* store_get(const char *key); // Returns a malloc'd string, caller must free

#endif