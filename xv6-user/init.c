// init: The initial user-level program

#include "kernel/include/types.h"
#include "kernel/include/stat.h"
#include "kernel/include/file.h"
#include "kernel/include/fcntl.h"
#include "kernel/include/sysnum.h"
#include "xv6-user/user.h"
#include "kernel/include/sbi.h"

#define __asm_syscall(...) \
    __asm__ __volatile__("ecall\n\t" \
                         : "=r"(a0) \
                         : __VA_ARGS__ \
                         : "memory"); \
    return a0; 

static inline long __syscall0(long n) 
{ 
  register long a7 __asm__("a7") = n; 
  register long a0 __asm__("a0"); 
  __asm_syscall("r"(a7)) 
} 


char *argv[] = { 0 };
char *tests[] = {
  "brk",
  "chdir",
  "clone",
  "close",
  "dup2",
  "dup",
  "execve",
  "exit",
  "fork",
  "fstat",
  "getcwd",
  "getdents",
  "getpid",
  "getppid",
  "gettimeofday",
  "mkdir_",
  "mmap",
  "mount",
  "munmap",
  "openat",
  "open",
  "pipe",
  "read",
  "sleep",
  "times",
  "umount",
  "uname",
  "unlink",
  "wait",
  "waitpid",
  "write",
  "yield"
};

int counts =  sizeof(tests) / sizeof((tests)[0]);

int
main(void)
{
  int pid, wpid;

  // if(open("console", O_RDWR) < 0){
  //   mknod("console", CONSOLE, 0);
  //   open("console", O_RDWR);
  // }
  dev(O_RDWR, CONSOLE, 0);
  dup(0);  // stdout
  dup(0);  // stderr

  for(int i = 0; i < counts; i++){
    printf("init: starting ");
    printf(tests[i]);
    printf("\n");
    pid = fork();
    if(pid < 0){
      printf("init: fork failed\n");
      exit(1);
    }
    if(pid == 0){
      exec(tests[i], argv);
      printf("init: exec ");
      printf(tests[i]);
      printf(" failed\n");
      exit(1);
    }

    for(;;){
      // this call to wait() returns if the shell exits,
      // or if a parentless process exits.
      wpid = wait((int *) 0);
      if(wpid == pid){
        // the shell exited; restart it.
        break;
      } else if(wpid < 0){
        printf("init: wait returned an error\n");
        exit(1);
      } else {
        // it was a parentless process; do nothing.
      }
    }
  }
  // __syscall0(SYS_shutdown);
  shutdown();
  return 0;
}
