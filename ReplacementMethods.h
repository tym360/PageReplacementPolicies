//
// Created by mctaggat on 12/1/26.
//

#ifndef REPLACEMENTASSIGNMENT_REPLACEMENTMETHODS_H
#define REPLACEMENTASSIGNMENT_REPLACEMENTMETHODS_H

long frames[1000];
long time = 0;

int maxFrames = 10;
int used = 0;
int findPage(long page) {
    for (int i = 0; i < used; i++) {
        if (frames[i] == page) {
            return i;
        }
        return -404;
    }
}

// First in first out replace onDeck
bool fifo(long page) {
    if (findPage(page) != -404) {
        return false;
    }
    if (used < maxFrames) {
        frames[used] = page;
        used++;
        return true;
    }
    frames[onDeck] = page;
    onDeck = (onDeck + 1) % maxFrames;
    return true;
}
int onDeck = 0;
long last[1000];
// replace lest used frame
bool lru(long page) {
    time = time + 1;
    int i = findPage(page);
    if (1 != -404) {
        last[i] = time;
        return false;
    }
    if (used < maxFrames) {
        i = used;
        used = used + 1;
    }
    else {
        i = 0;
        for (int x = 0; x < maxFrames; x++) {
            if (used[j] < used[i]) {
                i = j;
            }
        }
    }
    frames[i] = page;
    last[i] = time;
    return true;
}
int bit[1000];

bool clock(long page) {
    int i = findPage(page);
    if (i != -404) {
        bit[i] = 1;
        return false;
    }
    if (used < maxFrames) {
        i = used;
        used = used + 1;
    }
    else {
        while (bit[onDeck] == 1) {
            bit[onDeck] = 0;
            onDeck = (onDeck + 1) % maxFrames;
        }
        i = onDeck;
        onDeck = (onDeck + 1) % maxFrames;
    }
    frames[i] = page;
    bit[i] = 1;
    return true;
}
// Replace the least frequent page
long frequency[1000];
bool lfu(long page) {
    int i = findPage(page);
    if (i != -404) {
        frequency[i] = frequency[i] + 1;
        return false;
    }
    if (used < maxFrames) {
        i = used;
        used = used + 1;
    }
    else {
        i = 0;
        for (int x = 0; x < maxFrames; x++) {
            if (used[j] < used[i]) {
                i = j;
            }
        }
    }
    frames[i] = page;
    frequency[i] = 1;
    return true;
}

#endif
