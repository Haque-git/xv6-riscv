#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int state = 0;

  if (argc != 2) {
    printf("Usage: psfilter <state>\n");
    printf("1 - USED\n");
    printf("2 - SLEEPING\n");
    printf("3 - RUNNABLE\n");
    printf("4 - RUNNING\n");
    printf("5 - ZOMBIE\n");
    exit(1);
  }

  for (char *s = argv[1]; *s; s++) {
    if (*s < '0' || *s > '9' ||
        state > (2147483647 - (*s - '0')) / 10) {
      printf("Error: Invalid process state.\n");
      exit(1);
    }
    state = state * 10 + (*s - '0');
  }

  if (state < 1 || state > 5) {
    printf("Error: Invalid process state.\n");
    exit(1);
  }

  int count = psfilter(state);
  if (count < 0) {
    printf("Error: Invalid process state.\n");
    exit(1);
  }

  if (count == 0)
    printf("No matching processes found.\n");
  printf("Total matching processes: %d\n", count);

  exit(0);
}
