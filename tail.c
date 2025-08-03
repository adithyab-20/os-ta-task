#include "types.h"
#include "stat.h"
#include "user.h"
#include "fcntl.h"

#define BUFFER_SIZE 512
#define DEFAULT_LINES 10
#define MAX_LINES 1024
#define MAX_LINE_LENGTH 256

// Circular buffer implementation using fixed 2D array
// This approach handles unlimited input size with constant memory usage
char lines[MAX_LINES][MAX_LINE_LENGTH];
int start = 0;      // Index of oldest line in circular buffer
int totalLines = 0; // Total number of lines read so far

// Print the last n lines with optional header for multiple files
void printLastNLines(int n, char* filename, int printHeader) {
    int availableLines = (totalLines > MAX_LINES) ? MAX_LINES : totalLines;
    
    if (availableLines == 0) return;
    
    // Print header for multiple file output (like real Unix tail)
    if (printHeader && filename[0] != 0) {
        printf(1, "==> %s <==\n", filename);
    }
    
    // Calculate how many lines to actually print
    int linesToPrint = (n > availableLines) ? availableLines : n;
    
    // Calculate starting position in circular buffer
    int startPos;
    if (totalLines <= MAX_LINES) {
        // Buffer hasn't wrapped around yet - simple case
        startPos = availableLines - linesToPrint;
    } else {
        // Buffer has wrapped around - need to account for circular nature
        startPos = (start + MAX_LINES - linesToPrint) % MAX_LINES;
    }
    
    // Print the lines from circular buffer
    for (int i = 0; i < linesToPrint; i++) {
        int pos = (startPos + i) % MAX_LINES;
        printf(1, "%s", lines[pos]);
    }
}

// Reset the circular buffer for processing next file
void cleanup() {
    start = 0;
    totalLines = 0;
}

// Store a line in the circular buffer with wraparound
void storeLine(char *line) {
    int pos = totalLines % MAX_LINES;
    
    // Copy line with bounds checking to prevent buffer overflow
    int i = 0;
    while (i < MAX_LINE_LENGTH - 1 && line[i] != '\0') {
        lines[pos][i] = line[i];
        i++;
    }
    lines[pos][i] = '\0';
    
    totalLines++;
    
    // Update start position when buffer wraps around
    if (totalLines > MAX_LINES) {
        start = totalLines % MAX_LINES;
    }
}

// Read input and process it line by line
void processTail(int fd, int n) {
    int i, bytesRead;
    char buf[BUFFER_SIZE];
    char line[MAX_LINE_LENGTH];
    int linePos = 0;
    
    // Read input in chunks for efficiency
    while ((bytesRead = read(fd, buf, sizeof(buf))) > 0) {
        for (i = 0; i < bytesRead; i++) {
            if (buf[i] == '\n') {
                // End of line - store it
                line[linePos] = '\n';
                line[linePos + 1] = '\0';
                storeLine(line);
                linePos = 0;
            } else {
                // Add character to current line with overflow protection
                if (linePos < MAX_LINE_LENGTH - 2) {
                    line[linePos++] = buf[i];
                } else {
                    // Line too long - store what we have and start fresh
                    line[linePos] = '\n';
                    line[linePos + 1] = '\0';
                    storeLine(line);
                    linePos = 0;
                    line[linePos++] = buf[i];
                }
            }
        }
    }
    
    // Handle last line if it doesn't end with newline
    if (linePos > 0) {
        line[linePos] = '\n';
        line[linePos + 1] = '\0';
        storeLine(line);
    }
    
    // Check for read error
    if (bytesRead < 0) {
        printf(2, "tail: read error\n");
        exit();
    }
}

// Validate that a string contains only digits
int isValidNumber(char *str) {
    int i = 0;
    
    if (str[0] == '\0') return 0;  // Empty string is invalid
    
    // Check each character is a digit
    while (str[i] != '\0') {
        if (str[i] < '0' || str[i] > '9') {
            return 0;
        }
        i++;
    }
    return 1;
}

// Parse and validate numeric argument for line count
int parseNumber(char *str) {
    if (!isValidNumber(str)) {
        printf(2, "tail: invalid number of lines: '%s'\n", str);
        exit();
    }
    
    int num = atoi(str);
    if (num <= 0) {
        printf(2, "tail: invalid number of lines: '%s'\n", str);
        exit();
    }
    
    return num;
}

int main(int argc, char *argv[]) {
    int fd, n = DEFAULT_LINES;
    
    // Parse command line arguments - handle both -n NUM and -NUM syntax
    if (argc > 1 && argv[1][0] == '-') {
        if (argv[1][1] == 'n') {
            // Handle -n NUM syntax (e.g., tail -n 5 file)
            if (argc < 3) {
                printf(2, "tail: option requires argument -- n\n");
                exit();
            }
            n = parseNumber(argv[2]);
            argv += 2;
            argc -= 2;
        } else {
            // Handle -NUM syntax (e.g., tail -5 file)
            n = parseNumber(&argv[1][1]);
            argv++;
            argc--;
        }
    }
    
    // No files specified - read from stdin
    if (argc <= 1) {
        processTail(0, n);  // fd 0 is stdin
        printLastNLines(n, "", 0);
        cleanup();
    } else {
        // Process one or more files
        int printHeaders = (argc > 2);  // Print headers only for multiple files
        for (int i = 1; i < argc; i++) {
            // Try to open each file
            if ((fd = open(argv[i], 0)) < 0) {
                printf(2, "tail: cannot open '%s'\n", argv[i]);
                continue;  // Skip this file but continue with others
            }
            processTail(fd, n);
            printLastNLines(n, argv[i], printHeaders);
            close(fd);
            cleanup();  // Reset buffer for next file
            
            if (i < argc - 1) {
                printf(1, "\n");
            }
        }
    }
    
    exit();
}