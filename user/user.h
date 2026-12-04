#define SBRK_ERROR ((char *)-1)

struct stat;

// system calls
int fork(void);
int exit(int) __attribute__((noreturn));
int wait(int *);
int pipe(int *);
int write(int, const void *, int);
int read(int, void *, int);
int close(int);
int kill(int);
int exec(const char *, char **);
int open(const char *, int);
int mknod(const char *, short, short);
int unlink(const char *);
int fstat(int fd, struct stat *);
int link(const char *, const char *);
int mkdir(const char *);
int chdir(const char *);
int dup(int);
int getpid(void);
char *sys_sbrk(int, int);
int pause(int);
int uptime(void);

// spining donut...
int donutspin(void);

// who am i?
int whoamiu(void);

// uptime controle
int uptime_controle(void);

// write "TEST" function
int test();

// random function
int rand(void);

// one by one read the variable
int readint(void);

// input the pi number
int test_pi(void);

// CPU usage
int user_usage(void);
int cusage_ctrl(void); // CPU Usage Control

// color tests
void print_color(void);
void color_test(void);
void screen_test(void);

// The calculation will be performed here,
// and only on the user's end.
int calculator(void);
int add(int A, int B);
int sub(int A,int B);
int mul(int A, int B);
int div(int A, int B);
int mod(int A, int B);

// page test for user space
int upagetest(void);

// core data for user space
int hartid(void);

// // Arcanum
// int dominusU(void);
// int usorU(void);
// int tiroU(void);
// int whoamiU(void);

// user data
// void userdata(void);

// ulib.c
int stat(const char *, struct stat *);
char *strcpy(char *, const char *);
void *memmove(void *, const void *, int);
char *strchr(const char *, char c);
int strcmp(const char *, const char *);
char *gets(char *, int max);
uint strlen(const char *); // uint
void *memset(void *, int,uint); // uint
int atoi(const char *);
int memcmp(const void *, const void *, uint); // uint
void *memcpy(void *, const void *, uint); // uint
char *sbrk(int);
char *sbrklazy(int);

// printf.c
void fprintf(int, const char *, ...) __attribute__((format(printf, 2, 3)));
void printf(const char *, ...) __attribute__((format(printf, 1, 2)));

// umalloc.c
void *malloc(uint); // uint
void free(void *);
