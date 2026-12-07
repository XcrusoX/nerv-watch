# nerv-watch

Linux filesystem event watcher in C++ using \`sys/inotify.h\` and POSIX \`read\`/\`close\`.

## Usage

~~~fish
g++ -O2 -Wall -Wextra main.cpp -o nerv-watch
./nerv-watch <path>
~~~

## Behavior

- Initializes an \`inotify\` instance and attaches a watch for \`IN_CREATE\`, \`IN_MODIFY\`, and \`IN_DELETE\` on \`<path>\`.
- Loops on \`read(fd, ...)\` and parses \`inotify_event\` structs from the buffer.
- Prints event tags and target filenames to \`stdout\` until interrupted or a read error occurs.
