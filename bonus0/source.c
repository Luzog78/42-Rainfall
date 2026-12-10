#include <stdio.h>
#include <string.h>
#include <unistd.h>


void p(char *dest, const char *prompt) {
	char buf[0x1000 /* (4096) */];

	puts(prompt);
	read(0, buf, sizeof(buf));

	/* Replaces first '\n' with '\0' (crashes with SIGSEGV if no '\n' is present) */
	*strchr(buf, '\n') = '\0';

	/* Copies up to 20 bytes; does not guarantee a trailing '\0' if input >= 20 chars */
	return strncpy(dest, buf, 0x14 /* (20) */);
}


void pp(char *out) {
	char part1[0x14 /* (20) */]; /* ebp - 0x30 .. ebp - 0x1c */
	char part2[0x14 /* (20) */]; /* ebp - 0x1c .. ebp - 0x08 */

	p(part1, " - "); /* 0x80486a0 */
	p(part2, " - "); /* 0x80486a0 */

	strcpy(out, part1); /* Vulnerable if part1 is not null-terminated */

	/**
	 * 0x08048566 <+72>:    movl   $0xffffffff,-0x3c(%ebp)   ; max scan count = -1
	 * 0x0804856d <+79>:    mov    %eax,%edx                 ; %edx = out
	 * 0x0804856f <+81>:    mov    $0x0,%eax                 ; search byte = '\0'
	 * 0x08048574 <+86>:    mov    -0x3c(%ebp),%ecx
	 * 0x08048577 <+89>:    mov    %edx,%edi                 ; %edi = out
	 * 0x08048579 <+91>:    repnz scas %es:(%edi),%al        ; find '\0' in out
	 * 0x0804857b <+93>:    mov    %ecx,%eax
	 * 0x0804857d <+95>:    not    %eax
	 * 0x0804857f <+97>:    sub    $0x1,%eax                 ; %eax = equivalent strlen(out)
	*/
	unsigned int len = strlen(out);

	out[len] = ' ';
	out[len + 1] = '\0'; /* Appends 2 bytes (0x0020 at 0x80486a4): " " */

	return strcat(out, part2); /* Vulnerable if part2 is not null-terminated */
}


int main(void) {
	char buf[0x2a /* (42) */]; /* esp + 0x16 up to saved/aligned frame */

	pp(buf);
	puts(buf);

	return 0;
}
