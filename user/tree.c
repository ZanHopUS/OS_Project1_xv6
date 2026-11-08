#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "user/user.h"

static int
tree_recursive(char *path, char *name, int depth, int *files, int *directories)
{
  char buf[MAXPATH];
  char child_name[DIRSIZ + 1];
  char *p;
  int fd;
  int result = 0;
  int n;
  uint path_len;
  uint separator;
  struct dirent de;
  struct stat st;

  if((fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "tree: cannot open %s\n", path);
    return -1;
  }
  if(fstat(fd, &st) < 0){
    fprintf(2, "tree: cannot stat %s\n", path);
    close(fd);
    return -1;
  }

  for(int i = 0; i < depth; i++)
    printf("  ");
  printf("%s%s\n", name, st.type == T_DIR ? "/" : "");

  if(st.type != T_DIR){
    (*files)++;
    close(fd);
    return 0;
  }

  (*directories)++;
  path_len = strlen(path);
  separator = path_len == 0 || path[path_len - 1] != '/';
  if(path_len + separator + DIRSIZ + 1 > sizeof(buf)){
    fprintf(2, "tree: path too long\n");
    close(fd);
    return -1;
  }

  strcpy(buf, path);
  p = buf + path_len;
  if(separator)
    *p++ = '/';

  while((n = read(fd, &de, sizeof(de))) == sizeof(de)){
    if(de.inum == 0 || strcmp(de.name, ".") == 0 ||
       strcmp(de.name, "..") == 0)
      continue;

    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = '\0';
    memmove(child_name, de.name, DIRSIZ);
    child_name[DIRSIZ] = '\0';

    if(tree_recursive(buf, child_name, depth + 1, files, directories) < 0)
      result = -1;
  }

  if(n != 0){
    fprintf(2, "tree: cannot read %s\n", path);
    result = -1;
  }
  close(fd);
  return result;
}

int
main(int argc, char *argv[])
{
  int files = 0;
  int directories = 0;
  char *path = argc < 2 ? "." : argv[1];

  if(tree_recursive(path, path, 0, &files, &directories) < 0)
    exit(1);

  printf("Directories: %d, Files: %d\n", directories, files);
  exit(0);
}
