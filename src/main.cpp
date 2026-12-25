#include <mpv/client.h>

#include <cstdio>
#include <cstring>
#include <unistd.h>

namespace {

void usage(FILE* out) {
    std::fprintf(out, "Usage: producer | svid\n"
                      "Play a video stream from standard input.\n"
                      "Space: pause/resume; f: fullscreen; q: quit.\n");
}

bool set_option(mpv_handle* player, const char* name, const char* value) {
    const int result = mpv_set_option_string(player, name, value);
    if (result < 0) {
        std::fprintf(stderr, "svid: cannot set %s: %s\n", name,
                     mpv_error_string(result));
        return false;
    }
    return true;
}

} // namespace

int play() {
    mpv_handle* player = mpv_create();
    if (!player) {
        std::fprintf(stderr, "svid: unable to create player\n");
        return 1;
    }

    // libmpv has no terminal input by default; enable the window's keyboard
    // bindings while keeping its controls and on-screen messages out of view.
    if (!set_option(player, "input-default-bindings", "yes") ||
        !set_option(player, "input-vo-keyboard", "yes") ||
        !set_option(player, "load-scripts", "no") ||
        !set_option(player, "osc", "no") ||
        !set_option(player, "osd-level", "0") ||
        !set_option(player, "title", "svid")) {
        mpv_terminate_destroy(player);
        return 1;
    }

    int result = mpv_initialize(player);
    if (result < 0) {
        std::fprintf(stderr, "svid: cannot initialize player: %s\n",
                     mpv_error_string(result));
        mpv_terminate_destroy(player);
        return 1;
    }

    const int input = dup(STDIN_FILENO);
    if (input < 0) {
        std::perror("svid: cannot duplicate standard input");
        mpv_terminate_destroy(player);
        return 1;
    }
    char input_url[64];
    std::snprintf(input_url, sizeof(input_url), "fd://%d", input);
    const char* command[] = {"loadfile", input_url, nullptr};
    result = mpv_command(player, command);
    if (result < 0) {
        std::fprintf(stderr, "svid: cannot load input: %s\n",
                     mpv_error_string(result));
        mpv_terminate_destroy(player);
        close(input);
        return 1;
    }

    int status = 0;
    for (;;) {
        const mpv_event* event = mpv_wait_event(player, -1);
        if (event->event_id == MPV_EVENT_END_FILE) {
            const auto* end = static_cast<const mpv_event_end_file*>(event->data);
            if (end->reason == MPV_END_FILE_REASON_ERROR) {
                std::fprintf(stderr, "svid: playback failed: %s\n",
                             mpv_error_string(end->error));
                status = 1;
            }
            break;
        }
        if (event->event_id == MPV_EVENT_SHUTDOWN) {
            break;
        }
    }

    mpv_terminate_destroy(player);
    close(input);
    return status;
}

#ifdef __APPLE__
int run_macos_player();
#endif

int main(int argc, char** argv) {
    if (argc == 2 && (std::strcmp(argv[1], "--help") == 0 ||
                      std::strcmp(argv[1], "-h") == 0)) {
        usage(stdout);
        return 0;
    }
    if (argc != 1) {
        usage(stderr);
        return 2;
    }
    if (isatty(STDIN_FILENO)) {
        std::fprintf(stderr, "svid: expected a video stream on standard input\n");
        usage(stderr);
        return 2;
    }
#ifdef __APPLE__
    return run_macos_player();
#else
    return play();
#endif
}
