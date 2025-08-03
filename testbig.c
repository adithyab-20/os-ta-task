#include "types.h"
#include "stat.h"
#include "user.h"

// Program to generate large output for testing tail's circular buffer
int main(int argc, char *argv[]) {
    int numLines = 2000;  // Generate 2000 lines (more than MAX_LINES)
    
    // Allow optional argument to specify number of lines
    if (argc > 1) {
        numLines = atoi(argv[1]);
        if (numLines <= 0) {
            printf(2, "testbig: invalid number: %s\n", argv[1]);
            exit();
        }
    }
    
    // Generate numbered lines
    for (int i = 1; i <= numLines; i++) {
        printf(1, "This is line number %d\n", i);
    }
    
    exit();
}