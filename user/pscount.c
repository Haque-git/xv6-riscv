#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
  printf("Total allocated processes: %d\n", pscount());
  exit(0);
}
