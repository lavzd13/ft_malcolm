#include "../includes/main.h"

void signalHandler(int sig) {
    switch (sig) {
        case SIGINT:
            g_shutdown = 1;
    }
}