all:
	cc -Wall -Wextra -Werror calc.c -o calc && ./calc > out

rm:
	rm -f calc

re: rm all
