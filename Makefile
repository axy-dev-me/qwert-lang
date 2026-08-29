run:
	mkdir -p build
	gcc qwert.c -o build/qwert
	build/qwert

clean:
	rm -rf build