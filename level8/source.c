#include <stdio.h>
#include <stdlib.h>
#include <string.h>


char *auth; /* 0x08049aac */
char *service; /* 0x08049ab0 */


int main(void) {
	char buf[0x80 /* (128) */];

	while (1) {
		printf("%p, %p \n", auth, service);

		if (fgets(buf, sizeof(buf), stdin) == NULL) {
			break;
		}

		if (strncmp(buf, "auth ", 5) == 0) {
			auth = malloc(4);
			*(int *) auth = 0; // Sets the first 4 bytes of the allocated chunk to 0
			                   // Same as `auth[0..3] = '\0'`

			if (strlen(buf + 5) <= 0x1e /* (30) */) {
				strcpy((char *) auth, buf + 5);
			}
		}

		if (strncmp(buf, "reset", 5) == 0) {
			free(auth);
		}

		if (strncmp(buf, "service", 6) == 0) {
			service = strdup(buf + 7);
		}

		if (strncmp(buf, "login", 5) == 0) {
			if (auth[0x20 /* (32) */] != 0) {
				system("/bin/sh");
			} else {
				fwrite("Password:\n", 1, 10, stdout);
			}
		}
	}

	return 0;
}
