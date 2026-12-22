#include "kernel/types.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if (argc != 2) {
    printf("usage: test_scheduler ticket-count\n");
    exit(1);
  }

  if (settickets(atoi(argv[1])) < 0) {
    printf("test_scheduler: ticket count must be positive\n");
    exit(1);
  }

  for (;;)
    ;
}
