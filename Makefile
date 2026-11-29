clean:
	rm -rf ytsearch
debug:
	gcc -g -Wall -Wextra -o ytsearch src/main.c src/request.c src/parser.c src/tui.c src/helper.c src/mpvipc.c -lcurl -lcjson
static:
	gcc -static -O2 -o ytsearch   src/main.c src/request.c src/parser.c src/tui.c src/helper.c src/mpvipc.c -I/usr/local/include -L/usr/local/lib -lcjson -L/usr/local/lib -lcurl -lssh2 -lidn2 -lssl -lbrotlidec -lbrotlicommon -lzstd -lnghttp2 -lpsl -lcrypto -lz -lssl -lcrypto -lz -lzstd -lcrypto -lz -lssh2 -lz -lgpg-error -lidn2 -lunistring -lssl -lcrypto -ldl -pthread -lz -lbrotlidec -lbrotlicommon -lzstd -pthread -lnghttp2 -lpsl

