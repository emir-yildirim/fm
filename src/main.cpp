#include <iostream>
#include <unistd.h>
#include <cstdlib>
#include <sys/stat.h>
#include <dirent.h>
#include <vector>
#include <sstream>
#include <fcntl.h>
#include <fstream>

#define clear() cout << "\e[1;1H\e[2J";

using namespace std;

int ls() {

    DIR *dir = opendir(".");

    if (!dir) {
        perror("fm");
        return 1;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_name[0] == '.') continue;
        cout << entry->d_name << "  ";
    }

    cout << endl << endl;

    closedir(dir);

    return 0;
}

void fm() {
    cout << "fm - A file manager" << endl;
    cout << "-------------------\n" << endl;
}

struct command {
    string raw;
    vector<string> parts;

    bool empty() const { return parts.empty(); }
    size_t size() const { return parts.size(); }

    string& operator[](size_t i) { return parts[i]; }
    const string& operator[](size_t i) const { return parts[i]; }

    const string* at_or_null(size_t i) const {
        return i < parts.size() ? &parts[i] : nullptr;
    }

    vector<string> tail(size_t from = 1) const {
        if (from >= parts.size()) return {};
        return vector<string>(parts.begin() + from, parts.end());
    }
};

command parse(const string &line) {
    command args;
    args.raw = line;

    istringstream stream(line);
    string arg;
    while (stream >> arg)
        args.parts.push_back(arg);

    return args;
}

int main() {

    fflush(stdout);
    fflush(stderr);

    if (dup2(STDOUT_FILENO, STDERR_FILENO) == -1) {
        perror("fm: Failed to stream stderr to stdout");
        return 1;
    }

    fm();
    ls();

    string args;

    for (;;) {

        cout << "> ";
        getline(cin, args);

        command argv = parse(args);
        if (argv.empty()) return 0;

        if (argv[0] == "cd") {
            if (argv.at_or_null(1) && !argv[1].empty()) {
                if (chdir(argv[1].c_str()) != 0) {
                    perror("fm: Failed to cd");
                }
            } else {
                cout << "fm: Don't know where to cd to" << endl;
            }
            fm();
            ls();
        } else if (argv[0] == "mkdir") {
            if (argv.at_or_null(1) && !argv[1].empty()) {
                if (mkdir(argv[1].c_str(), 0755) != 0) {
                    perror("fm: Failed to mkdir");
                }
            } else {
                cout << "fm: Don't know which dir to mkdir" << endl;
            }
            fm();
            ls();
        } else if (argv[0] == "rmdir") {
            if (argv.at_or_null(1) && !argv[1].empty()) {
                if (rmdir(argv[1].c_str()) != 0) {
                    perror("fm: Failed to rmdir");
                }
            } else {
                cout << "fm: Don't know which dir to rmdir" << endl;
            }
            fm();
            ls();
        } else if (argv[0] == "touch") {
            if (argv.at_or_null(1) && !argv[1].empty()) {
                FILE *file = fopen(argv[1].c_str(), "w");
                if (file == NULL) {
                    cout << "fm: Failed to create file" << endl;
                }
                fclose(file);
            } else {
                cout << "fm: Don't know which file to touch" << endl;
            }
            fm();
            ls();
        } else if (argv[0] == "rm") {
            if (argv.at_or_null(1) && !argv[1].empty()) {
                if (unlink(argv[1].c_str()) != 0) {
                    perror("fm: Failed to remove file");
                }
            } else {
                cout << "fm: Don't know which file to rm" << endl;
            }
            fm();
            ls();
        } else if (argv[0] == "cp") {
            if (argv.at_or_null(1) && !argv[1].empty()) {
                if (argv.at_or_null(2) && !argv[2].empty()) {
                    ifstream target(argv[1], ios::binary);
                    ofstream destination(argv[2], ios::binary);
                    if (!target || !destination) {
                        cout << "fm: Failed to open file(s)" << endl;
                    }
                    destination << target.rdbuf();
                    fm();
                    ls();
                } else {
                    cout << "fm: Don't know the destination" << endl;
                }
            } else {
                cout << "fm: Don't know the target" << endl;
            }

        } else if (argv[0] == "mv") {
            if (argv.at_or_null(1) && !argv[1].empty()) {
                if (argv.at_or_null(2) && !argv[2].empty()) {
                    if (rename(argv[1].c_str(), argv[2].c_str()) != 0) {
                        perror("fm: Failed to mv");
                    }
                } else {
                    cout << "fm: Don't know newpath" << endl;
                }
            } else {
                cout << "fm: Don't know oldpath" << endl;
            }
            fm();
            ls();
        } else if (argv[0] == "symlink") {
            if (argv.at_or_null(1) && !argv[1].empty()) {
                if (argv.at_or_null(2) && !argv[2].empty()) {
                    if (symlink(argv[1].c_str(), argv[2].c_str()) != 0) {
                        perror("fm: Failed to symlink");
                    }
                } else {
                    cout << "fm: Don't know linkpath" << endl;
                }
            } else {
                cout << "fm: Don't know target" << endl;
            }
            fm();
            ls();
        } else if (argv[0] == "clear") {
            clear();
            fm();
            ls();
        } else if (argv[0] == "exit") {
            _exit(0);
        }
    }

    return 0;
}