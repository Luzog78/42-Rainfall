
void n() { system("/bin/cat /home/user/level7/.pass"); }

void m() { puts("Nope"); }

int main(int argc, char **argv) {
  char* ptr = malloc(64);
  strcpy(ptr, argv[1]);
  ((void(*)())ptr)();
  return 0;
}
