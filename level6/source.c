
void n() { system("/bin/cat /home/user/level7/.pass"); }

void m() { puts("Nope"); }

int main(int argc, char **argv) {
  char* buffer = malloc(64);
  strcpy(buffer, argv[1]);
  ((void(*)())buffer)();
  return 0;
}
