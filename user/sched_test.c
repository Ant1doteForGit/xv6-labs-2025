#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

static void
cpu_burn(int loops)
{
  volatile int x = 0;
  for(int i = 0; i < loops; i++)
    x = (x << 1) ^ i ^ (x >> 1);
  if(x == 42)
    printf("impossible\n");
}

int
main(int argc, char *argv[])
{
  if(argc != 2){
    fprintf(2, "usage: sched_test <q>\n");
    exit(1);
  }

  int q = atoi(argv[1]);
  if(q < 1) q = 1;

  // NOTE:
  // This test program does not directly change kernel quantum through a syscall,
  // because baseline xv6 trees may not expose such syscall.
  // Instructors/students can still run this test with different q values after
  // setting q in the provided kernel code.
  printf("=== RR Scheduler Test (q=%d) ===\n", q);

  int n = 4;
  int global_start = uptime();

  for(int i = 0; i < n; i++) {
    int pid = fork();
    if(pid < 0){
      fprintf(2, "fork failed\n");
      exit(1);
    }
    if(pid == 0){
      int st = uptime();
      printf("[PID %d] CPU-bound process started\n", getpid());
      cpu_burn(25000000 + i * 5000000);
      int ed = uptime();
      printf("[PID %d] elapsed: %d ticks\n", getpid(), ed - st);
      exit(0);
    }
  }

  for(int i = 0; i < n; i++)
    wait(0);

  int global_end = uptime();
  printf("--- Test Complete ---\n");
  printf("Turnaround Time: %d ticks\n", global_end - global_start);
  printf("Average Waiting Time: (use provided kernel RR instrumentation output)\n");
  exit(0);
}
