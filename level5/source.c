void o() {
  system("/bin/sh");
  exit(1);
}

void n() {
  char buff[512];
  fgets(buff, sizeof(buff), stdin);
  printf(buff);
  exit(1);
}

int main() {
  n();
  return 0;
}
