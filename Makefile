all:
	g++ -Wall -Wextra AlmacenamientoCont.cpp -o cont

run: all
	./cont
