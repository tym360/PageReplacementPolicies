#include <iostream>
#include <unistd.h>
#include <sys/ptrace.h>
#include <sys/wait.h>
#include <sys/errno.h>
#include <linux/ptrace.h>
#include "ReplacementMethods.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <sys/user.h>

int main(int argc, char* argv[]) {
    char* method = (char*) "fifo";
    bool showFullAddress = false;
    bool quiet = false;

    // Go through the arguments and set them up for running
    int i = 1;
    while (i < argc) {
        if (strcmp(argv[i], "-p") == 0 && i + 1 < argc) {
            method = argv[i + 1];
            i = i + 2;
        }
        else if (strcmp(argv[i], "-n") == 0 && i + 1 < argc) {
            maxFrames = atoi(argv[i + 1]);
            i = i + 2;
        }
        else if (strcmp(argv[i], "-v") == 0) {
            showFullAddress = true;
            i = i + 1;
        }
        else if (strcmp(argv[i], "-q") == 0) {
            quiet = true;
            i = i + 1;
        }
        else {
            break;
        }
    }
    // Look for errors in users input
    int start = i;
    if (start >= argc) {
        printf("How To Use: methods: -p fifo|lru|clock|lfu -n number of frames");
        return 1;
    }
    if (maxFrames < 1 || maxFrames > 1000) {
        printf("maxFrames = %d\n", maxFrames);
        return 1;
    }
    if (strcmp(method, "fifo") != 0 && strcmp(method, "lru") != 0 && strcmp(method, "clock") != 0 && strcmp(method, "lfu") != 0) {
        printf("Not a valid method\n");
        return 1;
    }
    // Start tracing process. and run child code
    int ch_pid = fork();
    if (ch_pid == 0) {
        ptrace(static_cast <__ptrace_request>(PTRACE_TRACEME), getpid(), nullptr, nullptr);
        raise(SIGSTOP);

        char **args = &argv[start];
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    }
    // wait for child and run parent
    long pageSize = sysconf(_SC_PAGESIZE);
    long CountRef = 0;
    long errors = 0;
    long lastPage = 0;
    user_regs_struct regs;

    wait(nullptr);
    perror("Wait in parent");
    ptrace((__ptrace_request) PTRACE_SETOPTIONS, ch_pid, nullptr, (void *) PTRACE_O_TRACESYSGOOD);
    perror("after options are set");
    ptrace((__ptrace_request) PTRACE_SINGLESTEP, ch_pid, nullptr, nullptr);
    perror("After single step");

    while (true) {
        errno = 0;
        int who = wait(nullptr);
        if (errno) {
            perror("error in loop");
        }
        if (who == -1 || errno) {
            break;
        }

        ptrace((__ptrace_request) PTRACE_GETREGS, ch_pid, nullptr, &regs);
        if (errno) {
            break;
        }
        // Get addresses / page
        long address = regs.rip;
        long page = address / pageSize;

        CountRef = CountRef + 1;
        bool error;
        // Start page replacement with the set method.
        if (strcmp(method, "fifo") == 0) {
            error = fifo(page);
        }
        else if (strcmp(method, "lru") == 0) {
            error = lru(page);
        }
        else if (strcmp(method, "clock") == 0) {
            error = clock(page);
        }
        else {
            error = lfu(page);
        }
        // Print based upon the users settigns
        if (error) {
            errors = errors + 1;
            if (quiet) {
                printf("page error #%ld at %lx\n", errors, page);
            }
        }
        if (!quiet) {
            if (CountRef == 1 || page != lastPage) {
                printf("[%ld/%ld] At: %lx Page: %lx\n", CountRef, errors, address, page);
            }
            else if (showFullAddress) {
                printf("[%ld/%ld] At: %lx\n", CountRef, errors, address);
            }
        }
        lastPage = page;
        ptrace((__ptrace_request) PTRACE_SINGLESTEP, ch_pid, nullptr, nullptr);

    }
    // Print out summary
    double percent = 0;
    if (CountRef > 0) {
        percent = 100.0 * errors / CountRef;
    }
    printf("\n Page Allocation: %d, CountRef: %ld, Page Errors: %ld (%.4f%%)\n", maxFrames, CountRef, errors, percent);
    return 0;
}