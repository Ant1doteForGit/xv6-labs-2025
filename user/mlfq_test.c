#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

// MLFQ behavior probe:
// - CPU-heavy children should tend to be delayed/demoted.
// - I/O-like child (sleep frequently) should remain responsive.

static void cpu_heavy(int rounds) {
  volatile int s = 0;
  for(int r = 0; r < rounds; r++) {
    for(int i = 0; i < 4000000; i++) s ^= (i + r);
  }
  if(s == 7) printf("never\n");
}

static void io_like(int rounds) {
  for(int r = 0; r < rounds; r++) {
    // short CPU burst
    for(volatile int i = 0; i < 300000; i++);
    // simulate blocking I/O
    pause(3);
  }
}

int
main(void)
{
  printf("=== mlfq_test ===\n");
  int st = uptime();

  int p1 = fork();
  if(p1 == 0) {
    printf("[CPU-1 pid=%d] start t=%d\n", getpid(), uptime()-st);
    cpu_heavy(10);
    printf("[CPU-1 pid=%d] done  t=%d\n", getpid(), uptime()-st);
    exit(0);
  }

  int p2 = fork();
  if(p2 == 0) {
    printf("[CPU-2 pid=%d] start t=%d\n", getpid(), uptime()-st);
    cpu_heavy(5);
    printf("[CPU-2 pid=%d] done  t=%d\n", getpid(), uptime()-st);
    exit(0);
  }

  int p3 = fork();
  if(p3 == 0) {
    printf("[IO-1  pid=%d] start t=%d\n", getpid(), uptime()-st);
    io_like(12);
    printf("[IO-1  pid=%d] done  t=%d\n", getpid(), uptime()-st);
    exit(0);
  }

  wait(0); wait(0); wait(0);

  printf("--- mlfq_test done ---\n");
  printf("Total elapsed: %d ticks\n", uptime()-st);
  printf("Inspect logs: IO-like process should stay responsive.\n");
  exit(0);
}
