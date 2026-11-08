#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/param.h"
#include "kernel/fcntl.h"
#include "kernel/fs.h"
#include "user/user.h"

#define TREE_MAX_DEPTH 30

struct tree_frame {
  int fd;
  int n;
  uint path_len;
  uint base_len;
  uint offset;
  struct dirent de;
  struct stat st;
  char child_name[DIRSIZ + 1];
};

static struct tree_frame tree_frames[TREE_MAX_DEPTH + 1];

static int
tree_open_node(char *path, char *name, int depth, int *files, int *directories)
{
  uint separator;
  struct tree_frame *frame;

  if(depth > TREE_MAX_DEPTH){
    fprintf(2, "tree: maximum depth (%d) exceeded at %s\n",
            TREE_MAX_DEPTH, path);
    return -1;
  }

  frame = &tree_frames[depth];
  if((frame->fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "tree: cannot open %s\n", path);
    return -1;
  }
  if(fstat(frame->fd, &frame->st) < 0){
    fprintf(2, "tree: cannot stat %s\n", path);
    close(frame->fd);
    return -1;
  }

  for(int i = 0; i < depth; i++)
    printf("  ");
  printf("%s%s\n", name, frame->st.type == T_DIR ? "/" : "");

  if(frame->st.type != T_DIR){
    (*files)++;
    close(frame->fd);
    frame->fd = -1;
    return 0;
  }

  (*directories)++;
  frame->path_len = strlen(path);
  separator = frame->path_len == 0 || path[frame->path_len - 1] != '/';
  if(frame->path_len + separator + DIRSIZ + 1 > MAXPATH){
    fprintf(2, "tree: path too long\n");
    close(frame->fd);
    return -1;
  }

  char *p = path + frame->path_len;
  if(separator)
    *p++ = '/';
  frame->base_len = p - path;
  frame->offset = 0;
  return 0;
}

static int
tree_resume_directory(char *path, struct tree_frame *frame)
{
  uint skipped;

  if((frame->fd = open(path, O_RDONLY)) < 0){
    fprintf(2, "tree: cannot reopen %s\n", path);
    return -1;
  }
  for(skipped = 0; skipped < frame->offset; skipped += sizeof(frame->de)){
    if(read(frame->fd, &frame->de, sizeof(frame->de)) != sizeof(frame->de)){
      fprintf(2, "tree: cannot read %s\n", path);
      close(frame->fd);
      frame->fd = -1;
      return -1;
    }
  }
  return 0;
}

static int
tree_walk(char *path, int *files, int *directories)
{
  int depth = 0;
  struct tree_frame *frame;

  if(tree_open_node(path, path, depth, files, directories) < 0)
    return -1;
  if(tree_frames[depth].fd < 0)
    return 0;

  for(;;){
    frame = &tree_frames[depth];
    frame->n = read(frame->fd, &frame->de, sizeof(frame->de));
    if(frame->n == 0){
      close(frame->fd);
      frame->fd = -1;
      if(depth == 0)
        return 0;
      depth--;
      path[tree_frames[depth].base_len] = '\0';
      if(tree_resume_directory(path, &tree_frames[depth]) < 0)
        return -1;
      continue;
    }
    if(frame->n != sizeof(frame->de)){
      fprintf(2, "tree: cannot read %s\n", path);
      close(frame->fd);
      return -1;
    }
    frame->offset += sizeof(frame->de);
    if(frame->de.inum == 0 || strcmp(frame->de.name, ".") == 0 ||
       strcmp(frame->de.name, "..") == 0)
      continue;

    memmove(frame->child_name, frame->de.name, DIRSIZ);
    frame->child_name[DIRSIZ] = '\0';
    memmove(path + frame->base_len, frame->child_name, DIRSIZ + 1);

    close(frame->fd);
    frame->fd = -1;
    depth++;
    if(tree_open_node(path, tree_frames[depth - 1].child_name, depth,
                      files, directories) < 0)
      return -1;
    if(tree_frames[depth].fd < 0){
      depth--;
      path[tree_frames[depth].base_len] = '\0';
      if(tree_resume_directory(path, &tree_frames[depth]) < 0)
        return -1;
    }
  }
}

int
main(int argc, char *argv[])
{
  int files = 0;
  int directories = 0;
  char path[MAXPATH];
  char *arg = argc < 2 ? "." : argv[1];

  if(strlen(arg) >= sizeof(path)){
    fprintf(2, "tree: path too long\n");
    exit(1);
  }
  strcpy(path, arg);

  if(tree_walk(path, &files, &directories) < 0)
    exit(1);

  printf("Directories: %d, Files: %d\n", directories, files);
  exit(0);
}
