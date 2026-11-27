#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

void
test_print_order(void)
{
  int sem;
  int pid;

  printf("=== Test 1: print order ===\n");

  sem = sem_init(0);   

  pid = fork();
  if(pid == 0){
    
    pause(20);
    printf("child: finished my work, signaling\n");
    sem_signal(sem);
    exit(0);
  }

  
  printf("parent: waiting for child...\n");
  sem_wait(sem);
  printf("parent: child signaled, I can continue\n");
  wait(0);
}


void
test_bounded_access(void)
{
  int sem;         
  int print_sem;   
  int i;
  int pid;

  printf("=== Test 2: bounded access (max 2 inside) ===\n");

  sem = sem_init(2);       
  print_sem = sem_init(1);  

  for(i = 0; i < 5; i++){
    pid = fork();
    if(pid == 0){
      
      sem_wait(print_sem);
      printf("child %d: trying to enter\n", i);
      sem_signal(print_sem);

      sem_wait(sem);

      sem_wait(print_sem);
      printf("child %d: ENTERED\n", i);
      sem_signal(print_sem);

      pause(20);                     

      sem_wait(print_sem);
      printf("child %d: leaving\n", i);
      sem_signal(print_sem);

      sem_signal(sem);
      exit(0);
    }
  }

  
  for(i = 0; i < 5; i++){
    wait(0);
  }
}

int
main(void)
{
  test_print_order();
  test_bounded_access();
  printf("all tests done\n");
  exit(0);
}
