#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

#define NCHILD 4
#define ITERS  3

int
readcounter(void)
{
  int v = 0;
  int fd = open("counter", O_RDONLY);
  if(fd >= 0){
    read(fd, &v, sizeof(v));
    close(fd);
  }
  return v;
}

void
writecounter(int v)
{
  int fd = open("counter", O_WRONLY | O_CREATE | O_TRUNC);
  write(fd, &v, sizeof(v));
  close(fd);
}

int
main(int argc, char *argv[])
{
  int uselock = !(argc > 1 && strcmp(argv[1], "nolock") == 0);

  writecounter(0);
  printf("qlocktest: %d procs x %d increments, lock %s\n",
         NCHILD, ITERS, uselock ? "ON" : "OFF");

  for(int i = 0; i < NCHILD; i++){
    int pid = fork();
    if(pid < 0){
      printf("fork failed\n");
      exit(1);
    }
    if(pid == 0){
      for(int j = 0; j < ITERS; j++){
        if(uselock && qacquire(0) < 0){ printf("qacquire failed\n"); exit(1); }
        int me = getpid();
        printf("pid %d: ENTER critical section\n", me);
        int v = readcounter();
        pause(1);
        writecounter(v + 1);
        printf("pid %d: LEAVE critical section (counter=%d)\n", me, v + 1);
        if(uselock && qrelease(0) < 0){ printf("qrelease failed\n"); exit(1); }
      }
      exit(0);
    }
  }
  for(int i = 0; i < NCHILD; i++)
    wait(0);

  printf("final counter = %d, expected = %d -> %s\n", readcounter(), NCHILD * ITERS,
         readcounter() == NCHILD * ITERS ? "OK" : "LOST UPDATES");
  exit(0);
}
