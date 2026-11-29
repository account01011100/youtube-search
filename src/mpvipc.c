#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdio.h>

/*
void sendToQueue(const char *link) {
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd == -1) {
        perror("socket");
        fprintf(stderr, "failed to open socket to add video to queue");
    }

    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    snprintf(addr.sun_path, sizeof(addr.sun_path), "/tmp/mpv-socket");

    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        close(fd);
        fprintf(stderr, "failed to add video to queue");
    }

    const char start[] = "{\"command\":[\"loadfile\",\"";
    const char end[] = "\",\"append\"]}";
    char command[strlen(start)+strlen(link)+strlen(end)+1];
    snprintf(command, sizeof(command), "%s%s%s", start, link, end);
    if (write(fd, command, sizeof(command) - 1) == -1) {
        perror("write");
        close(fd);
        fprintf(stderr, "failed to add video to queue");
    }

    close(fd);
} */


int sendExit() {
    int fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    snprintf(addr.sun_path, sizeof(addr.sun_path), "/tmp/mpv-socket");

    if (connect(fd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        close(fd);
        return 1;
    }

    const char command[] = "{\"command\":[\"quit\"]}\n";
    if (write(fd, command, sizeof(command) - 1) == -1) {
        perror("write");
        close(fd);
        return 1;
    }

    close(fd);
    return 0;
}