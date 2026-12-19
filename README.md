# fm - A file manager

fm is a super simple GUI file manager built for Linux systems
It's main goal is to supply you with a command line based GUI file manager that isn't bloated, takes you to directory A to B, let's you do standard file and IO operations and not use your mouse

fm is written in C++ for the "backend", if you will, which handles the backend, by listing the directories executing your commands properly and stuff like that.
For the frontend, fm uses HTML and Javascript, to display what's the current output and spin up a WebSocket
For the GUI, fm uses webview, which displays localhost:8080, spun up by websocketd to a GUI window

The installation is simple, you just gotta follow these steps:

### 0. Installing the dependencies

Ensure you have make, gcc and webview and pkg-config in your machine
For ENux, run this to install make, gcc and webview pkg-config as root

```sh
pmm install make gcc libwebkit2gtk-4.1 pkg-config
```

### 1. Clone and install

Git clone the repository, compile and then install fm to your system

```sh 
git clone https://github.com/emir-yildirim/fm
cd fm
make
make install
```

And voila, you are done 
