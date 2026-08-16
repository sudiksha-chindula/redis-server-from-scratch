#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "persistence.h"
#include "store.h"

void persist_save(const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return;

    pthread_mutex_lock(&db_mutex);
    long long now = now_ms();
    
    for (int i = 0; i < db_size; i++) {
        // Skip expired keys during save
        if (db[i].expiry_ms != 0 && db[i].expiry_ms <= now) continue;
        
        size_t klen = strlen(db[i].key);
        size_t vlen = strlen(db[i].value);
        
        // Write metadata, then raw bytes
        fprintf(f, "%zu %zu %lld\n", klen, vlen, db[i].expiry_ms);
        fwrite(db[i].key, 1, klen, f);
        fwrite(db[i].value, 1, vlen, f);
    }
    pthread_mutex_unlock(&db_mutex);
    fclose(f);
}

void persist_load(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (!f) return; // No DB file exists yet, that's fine

    size_t klen, vlen;
    long long exp;
    
    while (fscanf(f, "%zu %zu %lld\n", &klen, &vlen, &exp) == 3) {
        char *k = malloc(klen + 1);
        char *v = malloc(vlen + 1);
        
        fread(k, 1, klen, f); k[klen] = '\0';
        fread(v, 1, vlen, f); v[vlen] = '\0';
        
        store_set(k, v, exp);
        
        free(k); free(v);
    }
    fclose(f);
}