#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int n = 0;
  int created = 0;
  int i;

  if (argc != 2) {
    printf("Usage: pstest N\n");
    exit(1);
  }

  for (char *s = argv[1]; *s; s++) {
    if (*s < '0' || *s > '9' ||
        n > (2147483647 - (*s - '0')) / 10) {
      printf("Error: Number of children must be between 1 and 5.\n");
      exit(1);
    }
    n = n * 10 + (*s - '0');
  }

  if (n < 1 || n > 5) {
    printf("Error: Number of children must be between 1 and 5.\n");
    exit(1);
  }

  printf("Creating %d child processes...\n", n);

  for (i = 0; i < n; i++) {
    int pid = fork();
    if (pid < 0) {
      printf("Fork failed.\n");
      break;
    }
    if (pid == 0) {
      printf("Child created. PID: %d\n", getpid());
      sleep(200);
      exit(0);
    }
    created++;
  }

  for (i = 0; i < created; i++)
    wait(0);

  printf("All child processes have terminated.\n");
  exit(0);
}
