#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "riscv.h"
#include "spinlock.h"
#include "proc.h"
#include "defs.h"

#define NSEM 16

struct semaphore {
  struct spinlock lock;
  int value;
  int inuse;
};

struct semaphore sems[NSEM];
struct spinlock sem_table_lock;


void
sem_table_init(void)
{
  int i;

  initlock(&sem_table_lock, "sem_table");
  for(i = 0; i < NSEM; i++){
    initlock(&sems[i].lock, "sem");
    sems[i].value = 0;
    sems[i].inuse = 0;
  }
}



int
sem_create(int initial_value)
{
  int i;

  acquire(&sem_table_lock);
  for(i = 0; i < NSEM; i++){
    if(sems[i].inuse == 0){
      sems[i].inuse = 1;
      sems[i].value = initial_value;
      release(&sem_table_lock);
      return i;
    }
  }
  release(&sem_table_lock);
  return -1;
}

int
sem_wait(int id)
{
  if(id < 0 || id >= NSEM)
    return -1;
  if(sems[id].inuse == 0)
    return -1;

  acquire(&sems[id].lock);

  while(sems[id].value <= 0){
    sleep_prepare(&sems[id]);
    release(&sems[id].lock);
    sleep();
    acquire(&sems[id].lock);
  }

  sems[id].value = sems[id].value - 1;

  release(&sems[id].lock);
  return 0;
}


int
sem_signal(int id)
{
  if(id < 0 || id >= NSEM)
    return -1;
  if(sems[id].inuse == 0)
    return -1;

  acquire(&sems[id].lock);

  sems[id].value = sems[id].value + 1;
  wakeup(&sems[id]);

  release(&sems[id].lock);
  return 0;
}
