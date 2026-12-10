#include <stdlib.h>
#include <string.h>
#include <unistd.h>


int main(int argc, char **argv) {
	char buf[0x28 /* (40) */]; /* esp + 0x14 .. esp + 0x3b */
	int n;                     /* esp + 0x3c (immediately after buf[40]) */

	n = atoi(argv[1]);
	if (n > 9)
		return 1;

	memcpy(buf, argv[2], n * 4);
	if (n == 0x574f4c46)
		execl("/bin/sh" /* 0x8048583 */, "sh" /* 0x8048580 */, (char *)NULL);

	return 0;
}
