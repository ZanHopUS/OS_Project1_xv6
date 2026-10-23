#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "user/user.h"

#define MAX_LINE 512

static int
run_command(char *args[], int argc, char *line)
{
  int pid = fork();
  if (pid < 0) {
    fprintf(2, "xargs: fork failed\n");
    return -1;
  }

  if (pid == 0) {
    args[argc] = line;
    args[argc + 1] = 0;
    exec(args[0], args);
    fprintf(2, "xargs: exec %s failed\n", args[0]);
    exit(1);
  }

  if (wait(0) < 0) {
    fprintf(2, "xargs: wait failed\n");
    return -1;
  }
  return 0;
}

int
main(int argc, char *argv[])
{
  if (argc < 2) {
    fprintf(2, "Usage: xargs <command> [args...]\n");
    exit(1);
  }

  char *args[MAXARG];
  int command_argc = argc - 1;
  for (int i = 0; i < command_argc; i++)
    args[i] = argv[i + 1];

  if (command_argc + 1 >= MAXARG) {
    fprintf(2, "xargs: too many command arguments\n");
    exit(1);
  }

  char line[MAX_LINE];
  int line_len = 0;
  char ch;
  int n;

  while ((n = read(0, &ch, 1)) == 1) {
    if (ch != '\n') {
      if (line_len == MAX_LINE - 1) {
        fprintf(2, "xargs: input line too long\n");
        exit(1);
      }
      line[line_len++] = ch;
      continue;
    }

    line[line_len] = '\0';
    if (run_command(args, command_argc, line) < 0)
      exit(1);
    line_len = 0;
  }

  if (n < 0) {
    fprintf(2, "xargs: read failed\n");
    exit(1);
  }

  if (line_len > 0) {
    line[line_len] = '\0';
    if (run_command(args, command_argc, line) < 0)
      exit(1);
  }

  exit(0);
}
