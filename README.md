# nerv-watch

Linux filesystem event watcher in C++ using `sys/inotify.h` and POSIX `read`/`close`.

## Usage

```bash
make
./nerv-watch <path>
```

## Build

```bash
git clone https://github.com/XcrusoX/nerv-watch.git
cd nerv-watch
make
```

## Behavior

- Initializes an `inotify` instance and watches `<path>` for `IN_CREATE`, `IN_MODIFY`, and `IN_DELETE`.
- Reads aligned `inotify_event` records in a loop (retrying `EINTR`) and prints tagged events to `stdout`.
