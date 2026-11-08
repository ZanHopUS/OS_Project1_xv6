#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  int pid;
  struct procinfo info;

  if(argc == 1) {
    pid = getpid();
  } else if(argc == 2) {
    pid = atoi(argv[1]);
  } else {
    fprintf(2, "Usage: test_procinfo [pid]\n");
    exit(1);
  }

  if(procinfo(pid, &info) < 0) {
    fprintf(2, "procinfo: PID %d not found\n", pid);
    exit(1);
  }

  printf("pid=%d ppid=%d state=%d sz=%d name=%s\n",
         info.pid, info.ppid, info.state, (int)info.sz, info.name);
  exit(0);
}
