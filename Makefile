all: dun_gen_v2

dun_gen_v2: dun_gen_v2.cpp
	g++ dun_gen_v2.cpp -o dun_gen_v2 -Wall -Werror -Wpedantic -lncurses

clean:
	rm -f dun_gen_v2 *~