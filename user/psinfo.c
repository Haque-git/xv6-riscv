#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid = 0;

  if (argc != 2) {
    printf("Usage: psinfo PID\n");
    exit(1);
  }

  for (char *s = argv[1]; *s; s++) {
    if (*s < '0' || *s > '9' ||
        pid > (2147483647 - (*s - '0')) / 10) {
      printf("psinfo: invalid PID\n");
      exit(1);
    }
    pid = pid * 10 + (*s - '0');
  }

  if (pid <= 0) {
    printf("psinfo: invalid PID\n");
    exit(1);
  }

  if (psinfo(pid) < 0) {
    printf("psinfo: process not found\n");
    exit(1);
  }

  exit(0);
}
