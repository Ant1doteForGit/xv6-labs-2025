#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Bonus helper test (Part 3):
// Generate mixed workload so kernel-side state-transition logs are easier to observe.

static void short_cpu(void){
  volatile int x = 0;
  for(int i = 0; i < 1500000; i++) x += i;
}

int
main(void)
{
  printf("=== viz_test ===\n");
  printf("Run with your kernel state-transition logging enabled.\n");

  for(int k = 0; k < 3; k++) {
    int pid = fork();
    if(pid == 0) {
      for(int r = 0; r < 5; r++) {
        short_cpu();
        pause(2 + (k % 2));
      }
      exit(0);
    }
  }

  for(int i = 0; i < 3; i++) wait(0);
  printf("viz_test done.\n");
  exit(0);
}
