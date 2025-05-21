#include "kernel/include/types.h"
#include "kernel/include/stat.h"
#include "kernel/include/fcntl.h"

struct stat;
struct rtcdate;
struct sysinfo;
struct tms;
struct utsname;
struct rusage;
struct timeval;
struct timezone;
struct dirent;

// system calls
int fork(void);
int exit(int) __attribute__((noreturn));
int wait(int*);
int pipe(int*);
int write(int fd, const void *buf, int len);
int read(int fd, void *buf, int len);
int close(int fd);
int kill(int pid);
int exec(char*, char**);
int open(const char *filename, int mode);
int fstat(int fd, struct stat*);
int mkdir(const char *dirname);
int chdir(const char *dirname);
int dup(int fd);
int getpid(void);
char* sbrk(int size);
int sleep(int ticks);
int uptime(void);
int test_proc(int);
int dev(int, short, short);
int readdir(int fd, struct stat*);
char* getcwd(char *buf, int size);
int remove(char *filename);
int trace(int mask);
int sysinfo(struct sysinfo *);
int rename(char *old, char *new);
int shutdown(void);
int times(struct tms *tms);
int uname(struct utsname *un);
int wait4(int pid, int *wstatus, int options, struct rusage *rusage);
int clone(unsigned long flags, void* stack, int* ptid, unsigned long tls, int* ctid);
int execve(const char *filename, char *const argv[], char *const envp[]);
int getppid(void);
int sched_yield(void);
int gettimeofday(struct timeval *tv, struct timezone *tz);
int nanosleep(struct timeval * req, struct timeval *rem);
int brk(void *addr);
int openat(int dirfd, const char *pathname, int flags);
void *mmap(void *start, int len, int prot, int flags, int fd, int off);
int munmap(void *start, int len);
int dup3(int oldfd, int newfd);
int pipe2(int fd[2], int flags);
int getdents(int fd, struct dirent *dirp, unsigned long len);
int mkdirat(int dirfd, const char *pathname, int mode);
int unlinkat(const char *pathname);
int mount(const char *special, const char *dir, const char *fstype, unsigned long flags, const void *data);
int umount2(const char *special);

// ulib.c
int stat(const char*, struct stat*);
char* strcpy(char*, const char*);
char* strcat(char*, const char*);
void *memmove(void*, const void*, int);
char* strchr(const char*, char c);
int strcmp(const char*, const char*);
void fprintf(int, const char*, ...);
void printf(const char*, ...);
char* gets(char*, int max);
uint strlen(const char*);
void* memset(void*, int, uint);
void* malloc(uint);
void free(void*);
int atoi(const char*);
int memcmp(const void *, const void *, uint);
void *memcpy(void *, const void *, uint);
