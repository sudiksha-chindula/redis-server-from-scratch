#include <string.h>
#include <stdlib.h>
#include <sys/time.h>
#include "store.h"

KeyValue db[MAX_KEYS];
int db_size = 0;
pthread_mutex_t db_mutex = PTHREAD_MUTEX_INITIALIZER;

long long now_ms() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (long long)tv.tv_sec * 1000 + tv.tv_usec / 1000;
}

void store_set(const char *key, const char *value, long long expiry_ms) {
    pthread_mutex_lock(&db_mutex);
    int found = 0;
    for (int i = 0; i < db_size; i++) {
        if (!strcmp(db[i].key, key)) {
            free(db[i].value);
            db[i].value = strdup(value);
            db[i].expiry_ms = expiry_ms;
            found = 1; break;
        }
    }
    if (!found && db_size < MAX_KEYS) {
        db[db_size].key = strdup(key);
        db[db_size].value = strdup(value);
        db[db_size].expiry_ms = expiry_ms;
        db_size++;
    }
    pthread_mutex_unlock(&db_mutex);
}

char* store_get(const char *key) {
    pthread_mutex_lock(&db_mutex);
    char *val = NULL;
    long long now = now_ms();
    
    for (int i = 0; i < db_size; i++) {
        if (!strcmp(db[i].key, key)) {
            // Check expiry
            if (db[i].expiry_ms == 0 || db[i].expiry_ms > now) {
                val = strdup(db[i].value); // Copy so we can safely unlock
            }
            break; 
        }
    }
    pthread_mutex_unlock(&db_mutex);
    return val;
}