#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    // Open connection to syslog using LOG_USER facility
    openlog("writer", LOG_PID, LOG_USER);

    // Validate command-line arguments
    if (argc != 3) {
        syslog(LOG_ERR, "Error: Invalid number of arguments. Expected 2 arguments: <file-path> <string-to-write>");
        fprintf(stderr, "Usage: %s <file-path> <string-to-write>\n", argv[0]);
        closelog();
        return 1;
    }

    const char *writefile = argv[1];
    const char *writestr = argv[2];

    // Log the write attempt with LOG_DEBUG level
    syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

    // Open file for writing (create if not exists, truncate if exists)
    int fd = open(writefile, O_WRONLY | O_CREAT | O_TRUNC, 0664);
    if (fd == -1) {
        syslog(LOG_ERR, "Error opening file %s: %s", writefile, strerror(errno));
        perror("open failed");
        closelog();
        return 1;
    }

    // Write the string to the file
    size_t len = strlen(writestr);
    ssize_t bytes_written = write(fd, writestr, len);
    if (bytes_written == -1 || (size_t)bytes_written != len) {
        syslog(LOG_ERR, "Error writing to file %s: %s", writefile, strerror(errno));
        perror("write failed");
        close(fd);
        closelog();
        return 1;
    }

    // Clean up file descriptor and syslog
    if (close(fd) == -1) {
        syslog(LOG_ERR, "Error closing file %s: %s", writefile, strerror(errno));
        perror("close failed");
        closelog();
        return 1;
    }

    closelog();
    return 0;
}