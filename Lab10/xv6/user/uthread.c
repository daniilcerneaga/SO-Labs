#include "kernel/types.h"
#include "user/user.h"

#define MAX_THREAD 4
#define STACK_SIZE 4096

enum thread_state {
  FREE,
  RUNNING,
  RUNNABLE
};

struct context {
  uint64 ra;
  uint64 sp;
  uint64 s0;
  uint64 s1;
  uint64 s2;
  uint64 s3;
  uint64 s4;
  uint64 s5;
  uint64 s6;
  uint64 s7;
  uint64 s8;
  uint64 s9;
  uint64 s10;
  uint64 s11;
};

struct thread {
  char stack[STACK_SIZE] __attribute__((aligned(16)));
  struct context context;
  enum thread_state state;
};

static struct thread threads[MAX_THREAD];
static struct thread *current_thread;
static int completed;

extern void uthread_switch(struct context *, struct context *);

static void
thread_schedule(void)
{
  struct thread *previous = current_thread;
  struct thread *next = 0;
  int current = previous - threads;

  for (int offset = 1; offset <= MAX_THREAD; ++offset) {
    int index = (current + offset) % MAX_THREAD;
    if (threads[index].state == RUNNABLE) {
      next = &threads[index];
      break;
    }
  }

  if (next == 0) {
    printf("uthread: no runnable thread\n");
    exit(1);
  }

  if (previous->state == RUNNING)
    previous->state = RUNNABLE;
  next->state = RUNNING;
  current_thread = next;
  uthread_switch(&previous->context, &next->context);
}

static void
thread_yield(void)
{
  thread_schedule();
}

static void
thread_exit(void)
{
  current_thread->state = FREE;
  completed++;
  thread_schedule();
  printf("uthread: exited thread resumed\n");
  exit(1);
}

static void
thread_create(void (*function)(void))
{
  struct thread *thread = 0;

  for (int i = 1; i < MAX_THREAD; ++i) {
    if (threads[i].state == FREE) {
      thread = &threads[i];
      break;
    }
  }

  if (thread == 0) {
    printf("uthread: no free thread slot\n");
    exit(1);
  }

  uint64 stack_top = (uint64)(thread->stack + STACK_SIZE);
  stack_top &= ~((uint64)15);
  thread->context.ra = (uint64)function;
  thread->context.sp = stack_top;
  thread->state = RUNNABLE;
}

static void
thread_a(void)
{
  for (int i = 0; i < 5; ++i) {
    printf("thread A: %d\n", i);
    thread_yield();
  }
  thread_exit();
}

static void
thread_b(void)
{
  for (int i = 0; i < 5; ++i) {
    printf("thread B: %d\n", i);
    thread_yield();
  }
  thread_exit();
}

static void
thread_c(void)
{
  for (int i = 0; i < 5; ++i) {
    printf("thread C: %d\n", i);
    thread_yield();
  }
  thread_exit();
}

int
main(void)
{
  current_thread = &threads[0];
  current_thread->state = RUNNING;

  thread_create(thread_a);
  thread_create(thread_b);
  thread_create(thread_c);

  while (completed < MAX_THREAD - 1)
    thread_yield();

  printf("uthread: all threads finished\n");
  exit(0);
}
