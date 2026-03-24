#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// Simple FCFS-oriented test:
// 1) staggered arrivals via sleep
// 2) each child burns CPU
// 3) observe start/finish ordering from console logs

static void burn(int loops) {
  volatile int x = 1;
  for(int i = 0; i < loops; i++) x = (x * 33) ^ i;
  if(x == 123456) printf("unlikely\n");
}

int
main(void)
{
  printf("=== FCFS_test: staggered arrivals ===\n");

  int start = uptime();
  for(int i = 0; i < 4; i++) {
    int pid = fork();
    if(pid < 0){
      fprintf(2, "fork failed\n");
      exit(1);
    }
    if(pid == 0){
      // stagger arrivals: process i arrives later than i-1
      pause(i * 5);
      int t0 = uptime();
      printf("[PID %d] arrive=%d\n", getpid(), t0 - start);
      burn(22000000 + i * 4000000);
      int t1 = uptime();
      printf("[PID %d] finish=%d (elapsed=%d)\n", getpid(), t1 - start, t1 - t0);
      exit(0);
    }
  }

  for(int i = 0; i < 4; i++) wait(0);
  int end = uptime();

  printf("--- FCFS_test done ---\n");
  printf("Turnaround Time: %d ticks\n", end - start);
  printf("Check whether run order follows arrival order.\n");
  exit(0);
}
