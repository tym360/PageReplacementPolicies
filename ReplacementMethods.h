//
// Created by mctaggat on 12/1/26.
//

#ifndef REPLACEMENTASSIGNMENT_REPLACEMENTMETHODS_H
#define REPLACEMENTASSIGNMENT_REPLACEMENTMETHODS_H

long frames[1000];
long times = 0;

int maxFrames = 10;
int used = 0;
int findPage(long page) {
    for (int i = 0; i < used; i++) {
        if (frames[i] == page) {
            return i;
        }
    }
    return -404;
}

// First in first out replace onDeck
int onDeck = 0;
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

long last[1000];
// replace lest used frame
bool lru(long page) {
    times = times + 1;
    int i = findPage(page);
    if (i != -404) {
        last[i] = times;
        return false;
    }
    if (used < maxFrames) {
        i = used;
        used = used + 1;
    }
    else {
        i = 0;
        for (int x = 1; x < maxFrames; x++) {
            if (last[x] < last[i]) {
                i = x;
            }
        }
    }
    frames[i] = page;
    last[i] = times;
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
        for (int x = 1; x < maxFrames; x++) {
            if (frequency[x] < frequency[i]) {
                i = x;
            }
        }
    }
    frames[i] = page;
    frequency[i] = 1;
    return true;
}

#endif
