#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <time.h>
#include <unistd.h>
#include <stdbool.h>
#include <sys/ioctl.h>
#include <pthread.h>

#include <curl/curl.h>
#include <cjson/cJSON.h>

#include "request.h"
#include "parser.h"
#include "tui.h"
#include "helper.h"
#include "mpvipc.h"

void playVideo(const char *link) {
    char *start = "mpv --input-ipc-server=/tmp/mpv-socket https://youtu.be/";
    char *end = " > /dev/null 2>&1";
    char command[strlen(start)+strlen(link)+strlen(end)+1];
    snprintf(command, sizeof(command), "%s%s%s", start, link, end);
    system(command);
}
void *play_video_thread(void *arg) {
    const char *link = (const char *)arg;
    playVideo(link);
    return NULL;
}

void draw(videoArray *vidArr, size_t highlight, const char *query) {

    struct winsize size;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &size);
    size_t rows = size.ws_row/2-1;
    size_t offset = 0;
    if (highlight >= rows) {
        offset = highlight-rows+1;
    }
    clear();
    printf("Searched for: %s", query);
    for (size_t i = 0+offset; i < vidArr->count && i < rows+offset; ++i) {
        if (i == highlight) {
            reverseVideo(true);
        }
        printf("\n%zu) %s\n %s %s %s", i+1, vidArr->videos[i].title, vidArr->videos[i].channel, vidArr->videos[i].length, vidArr->videos[i].age);
        if (i == highlight) {
            reverseVideo(false);
        }
        
    }
}




bool tui(videoArray *vidArr, const char *query) {
    int ch;
    int done;
    size_t highlight = 0;
    struct termios oldt;
    struct termios newt;
    pthread_t thread;
    char *link = NULL;
    bool playing;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    draw(vidArr, highlight, query);

    done = 0;
    while (!done) {
        ch = getchar();
        switch (ch) {
            case 'w':
            case 'k':
                highlight = (highlight > 0) ? highlight -1 : vidArr->count - 1;
                draw(vidArr, highlight, query);
                break;
            case 's':
            case 'j':
                highlight = (highlight + 1) % vidArr->count;
                draw(vidArr, highlight, query);
                break;
            case '\n':
            case 'p':
                link = strdup(vidArr->videos[highlight].link);
                if (link != NULL /* && playing == false*/) {
                    pthread_create(&thread, NULL, play_video_thread, (void *)link);
                 //   playing = true;
                } /*else {
                    if (link != NULL)
                        sendToQueue(link);
                }*/
                break;
            case 'q': 
                while (sendExit() == 1) {
                    continue;
                }
                done = 1;
                break;
            case 'r':
                tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
                return(true);
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return(false);
}

int checkFormpv() {
    if (system("which mpv >/dev/null 2>&1"))
        return(1);
    return(0);
}
void freeAll(videoArray *vidArr) {
    for (size_t i = 0; i < vidArr->count; ++i) {
            free(vidArr->videos[i].title);
            free(vidArr->videos[i].age);
            free(vidArr->videos[i].length);
            free(vidArr->videos[i].channel);
            free(vidArr->videos[i].link);
    }
    free(vidArr->videos);
    free(vidArr);
}

char *getInput() {
    int e = 0;
    char *query = NULL;
    char *tmp = NULL;
    bool input = true;
    query = malloc(sizeof(char)+1);
    while(input) {
        query[e] = fgetc(stdin);
        if (query[e] != '\n' || query[e] != EOF) {
            e++;
            tmp = realloc(query, sizeof(char)*e+1);
            if (tmp == NULL) {
                fprintf(stderr, "failed to get input");
                exit(1);
            } else {
                query = tmp;
            }
        } else {
            query[e] = '\0';
            input = false;
        }
    }
    return(query);
}

int main(int argc, char *argv[]) {
    char *json = NULL;
    char *query = NULL;
    bool run = true;
    query = argHelper(argc, argv);
    if (checkFormpv()) {
        fprintf(stderr, "mpv is not installed");
        exit(1);
    }
    while (run) {
        videoArray *vidArr;
        if (query == NULL) {
            clear();
            printf("Search: ");
            query = getInput();
        }
        json = search(query);
        if (json == NULL) {
            fprintf(stderr, "Search failed");
            exit(1);
        }
        vidArr = parseJson(json);
        free(json);
        if (vidArr == NULL) {
            fprintf(stderr, "array of videos returned nothing");
            return(1);
        } else {
            if (vidArr->count != 0) {
            run = tui(vidArr, query);
            } else {
                run = true;
            }
            if (run) {
                free(query);
                query = NULL;
            }
        }
        freeAll(vidArr);
    }
    return(0);
}
