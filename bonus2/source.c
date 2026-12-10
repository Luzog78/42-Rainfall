#include <stdio.h>
#include <stdlib.h>
#include <string.h>


int language = 0; /* 0x08049988 */

/* 0x4c (76) bytes = 0x28 (40) for first field + 0x20 (32) for second field + 4 bytes padding */
struct user_data {
	char first[0x28 /* (40) */];
	char second[0x20 /* (32) */];
	char pad[4];
};


void greetuser(struct user_data data) {
	char greeting[0x48 /* (72) */]; /* ebp - 0x48 */

	if (language == 0) {
		strcpy(greeting, "Hello "); /* 0x8048710 */
	} else if (language == 1) {
		strcpy(greeting, "Hyvää päivää "); /* 0x8048717 */
	} else if (language == 2) {
		strcpy(greeting, "Goedemiddag! "); /* 0x804872a */
	}

	/* Appends data.first; if data.first is 40 chars without '\0', reads into data.second too */
	strcat(greeting, data.first);
	puts(greeting);
}


int main(int argc, char **argv) {
	struct user_data data = {0}; /* 19 dwords = 76 bytes at esp + 0x50 */
	char *lang;

	if (argc != 3) {
		return 1;
	}

	/* strncpy does not null-terminate if input length >= width */
	strncpy(data.first, argv[1], 0x28 /* (40) */);
	strncpy(data.second, argv[2], 0x20 /* (32) */);

	lang = getenv("LANG" /* 0x8048738 */);
	if (lang != NULL) {
		if (memcmp(lang, "fi" /* 0x804873d */, 2) == 0) {
			language = 1;
		} else if (memcmp(lang, "nl" /* 0x8048740 */, 2) == 0) {
			language = 2;
		}
	}

	greetuser(data);
	return 0;
}
