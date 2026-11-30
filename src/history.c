#include <history.h>
#include <stddef.h>

void initHistory(History *h){
    if (h == NULL){
        return;
    }
    h->count = 0;
}

bool addEntry(History *h, Entry s){
    if (h == NULL || h->count >= MAX_ENTRIES){
        return false;
    }
    h->entries[h->count] = s;
    h->count++;
    return true;
}

bool lastEntry(const History *h, Entry *s){
    if (h == NULL || s == NULL || h->count <= 0){
        return false;
    }
    *s = h->entries[h->count - 1];
    return true;
}

bool removeLastEntry(History *h){
    if (h == NULL || h->count <= 0){
        return false;
    }
    h->count--;
    return true;
}
