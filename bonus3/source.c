#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>


int main(int argc, char **argv) {
	FILE *fp;                   /* esp + 0x9c */
	char buf[0x84 /* (132) */]; /* esp + 0x18 .. esp + 0x9b (33 dwords zeroed) */

	fp = fopen("/home/user/end/.pass" /* 0x80486f2 */, "r" /* 0x80486f0 */);
	memset(buf, 0, 0x84 /* (132) */);

	if (fp == NULL || argc != 2) {
		return -1;
	}

	/* Read up to 66 bytes into buf[0..0x41] and force NUL at buf[0x41] (esp + 0x59) */
	fread(buf, 1, 0x42 /* (66) */, fp);
	buf[0x41 /* (65) */] = '\0';

	/* Unbounded signed index: writes '\0' at buf[atoi(argv[1])] */
	buf[atoi(argv[1])] = '\0';

	/* Read up to 65 bytes into buf[0x42 .. 0x82] */
	fread(buf + 0x42 /* (66) */, 1, 0x41 /* (65) */, fp);
	fclose(fp);

	if (strcmp(buf, argv[1]) == 0) {
		execl("/bin/sh" /* 0x804870a */, "sh" /* 0x8048707 */, (char *)NULL);
	} else {
		puts(buf + 0x42 /* (66) */);
	}

	return 0;
}
