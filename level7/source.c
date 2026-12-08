#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


struct entry {
	int id;
	char *buf;
};

char c[0x44];


int m(void) {
	time_t t = time(NULL);

	/* If 0x80486e0 holds stdout */
	return fprintf(*(FILE **)0x80486e0, c, t);
}


int main(int argc, char **argv) {
	struct entry *first = malloc(8);
	first->id = 1;
	first->buf = malloc(8);

	struct entry *second = malloc(8);
	second->id = 2;
	second->buf = malloc(8);

	strcpy(first->buf, argv[1]);
	strcpy(second->buf, argv[2]);

	FILE *f = fopen("/home/user/level8/.pass", "r");
	fgets(c, 0x44, f);

	puts("~~");

	return 0;
}
