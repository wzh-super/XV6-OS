
#include "include/types.h"
#include "include/riscv.h"
#include "include/param.h"
#include "include/memlayout.h"
#include "include/spinlock.h"
#include "include/proc.h"
#include "include/syscall.h"
#include "include/timer.h"
#include "include/kalloc.h"
#include "include/string.h"
#include "include/printf.h"
#include "include/sbi.h"
#include "include/vm.h"


extern int exec(char *path, char **argv);

uint64
sys_exec(void)
{
  char path[FAT32_MAX_PATH], *argv[MAXARG];
  int i;
  uint64 uargv, uarg;

  if(argstr(0, path, FAT32_MAX_PATH) < 0 || argaddr(1, &uargv) < 0){
    return -1;
  }
  memset(argv, 0, sizeof(argv));
  for(i=0;; i++){
    if(i >= NELEM(argv)){
      goto bad;
    }
    if(fetchaddr(uargv+sizeof(uint64)*i, (uint64*)&uarg) < 0){
      goto bad;
    }
    if(uarg == 0){
      argv[i] = 0;
      break;
    }
    argv[i] = kalloc();
    if(argv[i] == 0)
      goto bad;
    if(fetchstr(uarg, argv[i], PGSIZE) < 0)
      goto bad;
  }

  int ret = exec(path, argv);

  for(i = 0; i < NELEM(argv) && argv[i] != 0; i++)
    kfree(argv[i]);

  return ret;

 bad:
  for(i = 0; i < NELEM(argv) && argv[i] != 0; i++)
    kfree(argv[i]);
  return -1;
}

uint64
sys_exit(void)
{
  int n;
  if(argint(0, &n) < 0)
    return -1;
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_getppid(void)
{
  return myproc()->parent->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  if(argaddr(0, &p) < 0)
    return -1;
  return wait(p);
}

uint64
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

uint64
sys_trace(void)
{
  int mask;
  if(argint(0, &mask) < 0) {
    return -1;
  }
  myproc()->tmask = mask;
  return 0;
}

uint64
sys_shutdown(void)
{
  sbi_shutdown();
  return 0;
}

struct tms {
  long tms_utime;  
	long tms_stime;  
	long tms_cutime; 
	long tms_cstime; 
};

//暂时没读到进程时间
uint64
sys_times(void)
{
  uint64 addr;
  if(argaddr(0, &addr) < 0) {
    return -1;
  }
  struct tms *tms = (struct tms *)addr;
  // tms->tms_utime = myproc()->uticks;
  // tms->tms_stime = myproc()->sticks;
  // tms->tms_cutime = myproc()->cuticks;
  // tms->tms_cstime = myproc()->csticks;
  tms->tms_utime = 0;
  tms->tms_stime = 0;
  tms->tms_cutime = 0;
  tms->tms_cstime = 0;
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

struct utsname {
	char sysname[65];
	char nodename[65];
	char release[65];
	char version[65];
	char machine[65];
	char domainname[65];
};

uint64
sys_uname(void)
{
  uint64 addr;
  if(argaddr(0, &addr) < 0) {
    return -1;
  }
  struct utsname *un = (struct utsname *)addr;
  strncpy(un->sysname, "xv6",65);
  strncpy(un->nodename, "wzh's_xv6_machine",65);
  strncpy(un->release, "test",65);
  strncpy(un->version, "2025_spring",65);
  strncpy(un->machine, "riscv64",65);
  strncpy(un->domainname, "",65);
  return 0;
}

struct rusage {
  int ru_utime;  
  int ru_stime;  
  int ru_maxrss; 
  int ru_ixrss;  
  int ru_idrss;  
  int ru_isrss;  
  int ru_minflt; 
  int ru_majflt; 
  int ru_nswap;  
  int ru_inblock;
  int ru_oublock;
  int ru_msgsnd; 
  int ru_msgrcv; 
  int ru_nsignals;
  int ru_nvcsw;  
  int ru_nivcsw;
};

uint64
sys_execve(void)
{
  char path[FAT32_MAX_PATH], *argv[MAXARG];
  int i;
  uint64 uargv, uarg;

  if(argstr(0, path, FAT32_MAX_PATH) < 0 || argaddr(1, &uargv) < 0){
    return -1;
  }
  memset(argv, 0, sizeof(argv));
  for(i=0;; i++){
    if(i >= NELEM(argv)){
      goto bad;
    }
    if(fetchaddr(uargv+sizeof(uint64)*i, (uint64*)&uarg) < 0){
      goto bad;
    }
    if(uarg == 0){
      argv[i] = 0;
      break;
    }
    argv[i] = kalloc();
    if(argv[i] == 0)
      goto bad;
    if(fetchstr(uarg, argv[i], PGSIZE) < 0)
      goto bad;
  }

  int ret = exec(path, argv);

  for(i = 0; i < NELEM(argv) && argv[i] != 0; i++)
    kfree(argv[i]);

  return ret;

 bad:
  for(i = 0; i < NELEM(argv) && argv[i] != 0; i++)
    kfree(argv[i]);
  return -1;
}

uint64
sys_sched_yield(void)
{
  yield();
  return 0;
}

struct timeval {
  uint64 sec;
  uint64 usec;
};
struct timezone {
  int tz_minuteswest;
  int tz_dsttime;
};
uint64
sys_gettimeofday(void){
  uint64 addr;
  if(argaddr(0, &addr) < 0) {
    return -1;
  }
  struct timeval tv;
  uint64 tmp=r_time();
  tv.sec=tmp/1000000;
  tv.usec=tmp%1000000;
  if(copyout2(addr, (char *)&tv, sizeof(tv)) < 0) {
    return -1;
  }
  return 0;
}

uint64
sys_nanosleep(void){
  uint64 req;
  if(argaddr(0, &req) < 0) {
    return -1;
  }
  struct timeval *tv = (struct timeval *)req;
  uint64 sec = tv->sec;
  uint64 usec = tv->usec;
  uint64 xticks=sec*5+usec/200000;
  uint64 ticks0;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < xticks){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_brk(void){
  uint64 addr;
  if(argaddr(0, &addr) < 0) {
    return -1;
  }
  if(addr == 0){
    return myproc()->sz;
  }
  if(growproc(addr-myproc()->sz) < 0){
    return -1;
  }
  return myproc()->sz;
}