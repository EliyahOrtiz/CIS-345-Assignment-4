#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"
#include "qlock.h"

#define NQLOCK 8
struct qlock qtable[NQLOCK];

void
initqlock(struct qlock *q, char *name)
{
  initlock(&q->lk, name);
  q->locked = 0;
}

void
acquireq(struct qlock *q)
{
  acquire(&q->lk);
  while(q->locked){
    sleep_prepare(q);
    release(&q->lk);
    sleep();
    acquire(&q->lk);
  }
  q->locked = 1;
  release(&q->lk);
}

void
releaseq(struct qlock *q)
{
  acquire(&q->lk);
  q->locked = 0;
  wakeup(q);
  release(&q->lk);
}

void
qlockinit(void)
{
  for(int i = 0; i < NQLOCK; i++)
    initqlock(&qtable[i], "qlock");
}

uint64
sys_qacquire(void)
{
  int id;
  argint(0, &id);
  if(id < 0 || id >= NQLOCK)
    return -1;
  acquireq(&qtable[id]);
  return 0;
}

uint64
sys_qrelease(void)
{
  int id;
  argint(0, &id);
  if(id < 0 || id >= NQLOCK)
    return -1;
  releaseq(&qtable[id]);
  return 0;
}
