#include <iostream>
#include <sys/inotify.h>
#include <unistd.h>
#include <cstring>
#include <cstdlib>

#define EVENT_SIZE  (sizeof(struct inotify_event))
#define BUF_LEN     (1024 * (EVENT_SIZE + 16))

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "\x1b[1;31m[SYSTEM PANIC]\x1b[0m TARGET DIRECTORY REQUIRED.\n";
        std::cerr << "USAGE: ./nerv-watch <path>\n";
        return EXIT_FAILURE;
    }

    const char *target_path = argv[1];
    int fd = inotify_init();
    if (fd < 0) {
        std::cerr << "\x1b[1;31m[SYSTEM PANIC]\x1b[0m INOTIFY_INIT FAILED.\n";
        return EXIT_FAILURE;
    }

    int wd = inotify_add_watch(fd, target_path, IN_MODIFY | IN_CREATE | IN_DELETE);
    if (wd == -1) {
        std::cerr << "\x1b[1;31m[SYSTEM PANIC]\x1b[0m FAILED TO ATTACH WATCH TO KERNEL.\n";
        return EXIT_FAILURE;
    }

    std::cout << "\x1b[1;36m[CASPAR]\x1b[0m NEURAL NETWORK LINK ESTABLISHED. MONITORING: " << target_path << "\n";

    char buffer[BUF_LEN];

    while (true) {
        int length = read(fd, buffer, BUF_LEN);
        if (length < 0) {
            std::cerr << "\x1b[1;31m[EMERGENCY]\x1b[0m KERNEL READ ERROR.\n";
            break;
        }

        int i = 0;
        while (i < length) {
            struct inotify_event *event = (struct inotify_event *) &buffer[i];
            if (event->len) {
                if (event->mask & IN_CREATE) {
                    std::cout << "\x1b[1;32m[BALTHASAR]\x1b[0m NEW KERNEL OBJECT DETECTED: " << event->name << "\n";
                } else if (event->mask & IN_DELETE) {
                    std::cout << "\x1b[1;31m[MELCHIOR]\x1b[0m INODE OBLITERATED: " << event->name << "\n";
                } else if (event->mask & IN_MODIFY) {
                    std::cout << "\x1b[1;33m[ARENA]\x1b[0m MEMORY MATRIX MUTATED: " << event->name << "\n";
                }
            }
            i += EVENT_SIZE + event->len;
        }
    }

    inotify_rm_watch(fd, wd);
    close(fd);
    return EXIT_SUCCESS;
}
