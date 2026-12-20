#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sys/inotify.h>
#include <unistd.h>

constexpr size_t EVENT_SIZE = sizeof(struct inotify_event);
constexpr size_t BUF_LEN = 1024 * (EVENT_SIZE + 16);

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "\x1b[1;31m[SYSTEM PANIC]\x1b[0m Target path required.\n";
        std::cerr << "USAGE: " << argv[0] << " <path>\n";
        return EXIT_FAILURE;
    }

    const char* target_path = argv[1];
    int fd = inotify_init();
    if (fd < 0) {
        std::cerr << "\x1b[1;31m[SYSTEM PANIC]\x1b[0m inotify_init failed: "
                  << std::strerror(errno) << "\n";
        return EXIT_FAILURE;
    }

    int wd = inotify_add_watch(fd, target_path, IN_MODIFY | IN_CREATE | IN_DELETE);
    if (wd == -1) {
        std::cerr << "\x1b[1;31m[SYSTEM PANIC]\x1b[0m inotify_add_watch failed: "
                  << std::strerror(errno) << "\n";
        close(fd);
        return EXIT_FAILURE;
    }

    std::cout << "\x1b[1;36m[CASPAR]\x1b[0m Monitoring: " << target_path << "\n";

    alignas(struct inotify_event) char buffer[BUF_LEN];

    while (true) {
        ssize_t length = read(fd, buffer, BUF_LEN);
        if (length < 0) {
            if (errno == EINTR) {
                continue;
            }
            std::cerr << "\x1b[1;31m[EMERGENCY]\x1b[0m read failed: "
                      << std::strerror(errno) << "\n";
            break;
        }

        ssize_t i = 0;
        while (i < length) {
            const auto* event = reinterpret_cast<const struct inotify_event*>(&buffer[i]);
            if (event->len > 0) {
                if (event->mask & IN_CREATE) {
                    std::cout << "\x1b[1;32m[BALTHASAR]\x1b[0m CREATED: " << event->name << "\n";
                } else if (event->mask & IN_DELETE) {
                    std::cout << "\x1b[1;31m[MELCHIOR]\x1b[0m DELETED: " << event->name << "\n";
                } else if (event->mask & IN_MODIFY) {
                    std::cout << "\x1b[1;33m[CASPAR]\x1b[0m MODIFIED: " << event->name << "\n";
                }
            }
            i += static_cast<ssize_t>(EVENT_SIZE + event->len);
        }
    }

    inotify_rm_watch(fd, wd);
    close(fd);
    return EXIT_SUCCESS;
}
