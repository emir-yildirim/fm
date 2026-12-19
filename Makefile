all:
	mkdir -p build/web
	make -C src
	make -C gui
	cp src/main build/main
	cp gui/fm build/fm
	cp frontend/index.html build/web/index.html

clear:
	rm -rf build

clean:
	rm -rf build

install:
	mkdir -p /usr/share/fm
	cp -r build/* /usr/share/fm
	cp fm /usr/bin/fm