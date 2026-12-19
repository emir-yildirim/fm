#include "webview.h"

#include <iostream>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

int main() {
    pid_t server = fork();

    if (server < 0) {
        perror("fork");
        return 1;
    }

    const char *main_path = "../src/main";

    if (server == 0) {
        chdir("/home/emir/fullstack/fm/frontend");
        execlp("websocketd", "websocketd", "--port=8080", "--staticdir=.", main_path, (char*)nullptr);
        perror("websocketd");
        _exit(1);
    }

    sleep(1);

    {
        webview::webview w(true, nullptr);

        w.set_title("fm - A file manager");
        w.set_size(900, 600, WEBVIEW_HINT_NONE);
        w.navigate("http://127.0.0.1:8080/");
        w.run();
    }

    kill(server, SIGTERM);
    waitpid(server, nullptr, 0);

    return 0;
}