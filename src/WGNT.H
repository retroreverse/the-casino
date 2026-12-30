/***************************************************************************
 *   WGNT.H                                                                *
 *                                                                         *
 *   What this module uses of the Borland run-time library, the Worldgroup *
 *   server (WGSERVER.EXE) and its communications library (GALGSBL.DLL).   *
 ***************************************************************************/
#ifndef WGNT_H
#define WGNT_H

#pragma option -a4

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef char *va_list;
typedef void FILE;                 /* Borland run-time file handle           */
typedef struct dfablk DFAFILE;     /* Btrieve data file (SDK, dfaapi.h)      */
typedef struct msgblk *HMCVFILE;   /* message file handle (SDK, mcvapi.h)    */

#define NULL 0
#define EOF (-1)
#define va_start(ap,last) (ap=(char *)&last+4)
#define abs(n) __abs__(n)          /* compiler intrinsic                     */
#define LABS(n) ((n) < 0 ? -(n) : (n))
extern int __abs__(int);

/*--- Borland run-time ----------------------------------------------------*/

extern __declspec(dllimport) char _ctype[];
#define isspace(c) (_ctype[(unsigned char)(c)+1]&1)
#define isdigit(c) (_ctype[(unsigned char)(c)+1]&2)
extern int toupper(int);
extern long atol(char *);
extern unsigned strlen(char *);
extern char *strcat(char *,char *);
extern char *strncpy(char *,char *,unsigned);
extern char *strupr(char *);
extern void *memcpy(void *,void *,unsigned);
extern void *memmove(void *,void *,unsigned);
extern void *memset(void *,int,unsigned);
extern int sprintf(char *,char *,...);
extern int sscanf(char *,char *,...);
extern int vsprintf(char *,char *,va_list);
extern FILE *fopen(char *,char *);
extern int fclose(FILE *);
extern int fgetc(FILE *);
extern int ungetc(int,FILE *);

/*--- Worldgroup structures, up to the last member used here --------------*/

struct clstab {                    /* class of an account                    */
     char fill[96];                /* +00                                    */
     int flags;                    /* +60                                    */
};

#define DAYDBT 0x1000              /* clstab flags                           */

struct user {
     u32 flags;                    /* +00  run-time flags                    */
     u32 tckrst;                   /* +04                                    */
     u32 tckonl;                   /* +08                                    */
     long baud;                    /* +0C                                    */
     int usrcls;                   /* +10  class (6 = on-line and active)    */
     int *keys;                    /* +14                                    */
     int state;                    /* +18  module number in effect           */
     int substt;                   /* +1C  substate                          */
     int lofstt;                   /* +20                                    */
     int usetmr;                   /* +24                                    */
     int minut4;                   /* +28                                    */
     int countr;                   /* +2C                                    */
     int pfnacc;                   /* +30  profanity accumulator             */
     int nazapc;                   /* +34                                    */
     int linlim;                   /* +38                                    */
     int lingo;                    /* +3C                                    */
     int entstt;                   /* +40                                    */
     struct clstab *cltptr;        /* +44  class of the account              */
     void (*polrou)();             /* +48                                    */
     short crdrat;                 /* +4C  credit-consumption rate           */
     char fill[10];                /* +4E                                    */
};

#define WSYMSG 0x2L                /* struct user flags: woken by a message  */
#define OPCHAT 0x10L               /*   chat with the sysop                  */
#define MASTER 0x40L               /*   has the master key                   */
#define NOINJO 0x4000L             /*   invisible                            */
#define INJOIP 0x8000L             /*   injoth() in progress                 */
#define NOGLOB 0x8L              /*   not counted among the users           */

struct usracc {
     char userid[30];              /* +00  user-id                           */
     char psword[10];              /* +1E                                    */
     char usrnam[30];              /* +28                                    */
     char usrad1[30];              /* +46                                    */
     char usrad2[30];              /* +64                                    */
     char usrad3[30];              /* +82                                    */
     char usrad4[30];              /* +A0                                    */
     char usrpho[16];              /* +BE                                    */
     char systyp;                  /* +CE                                    */
     char usrprf;                  /* +CF                                    */
     u8 ansifl;                    /* +D0  ANSI flags                        */
     char scnwid;                  /* +D1                                    */
     u8 scnbrk;                    /* +D2  screen length for page breaks     */
     char scnfse;                  /* +D3                                    */
     char age;                     /* +D4                                    */
     char sex;                     /* +D5  'M' or 'F'                        */
     short credat;                 /* +D6                                    */
     short usedat;                 /* +D8                                    */
     short csicnt;                 /* +DA                                    */
     short flags;                  /* +DC                                    */
     char fill[58];                /* +DE                                    */
     long creds;                   /* +118 credits left                      */
};

#define ANSON 1                    /* usracc ansifl: ANSI is on              */
#define CTNUOS 2                   /* usracc scnbrk value: no page breaks    */

struct module {                    /* module interface block                 */
     char descrp[25];              /* +00  name in the main menu             */
     int (*lonrou)();              /* +1C  user logon                        */
     int (*sttrou)();              /* +20  input                             */
     void (*stsrou)();             /* +24  status input                      */
     int (*injrou)();              /* +28                                    */
     int (*lofrou)();              /* +2C  user logoff                       */
     void (*huprou)();             /* +30  hangup                            */
     void (*mcurou)();             /* +34  midnight cleanup                  */
     void (*dlarou)();             /* +38  delete account                    */
     void (*finrou)();             /* +3C  shutdown                          */
};

/*--- Worldgroup server (WGSERVER.EXE) ------------------------------------*/

#define HOST extern __declspec(dllimport)
HOST int status;                   /* channel status                         */
HOST int errcod;                   /* exit code of the server                */
HOST struct user *usrptr;          /* current user                           */
HOST struct user *othusp;          /* the user of othusn                     */
HOST struct usracc *usaptr;        /* current user's account                 */
HOST int inplen;                   /* length of the input                    */
HOST int outbsz;                   /* output buffer size                     */
HOST char *nxtcmd;                 /* next command character                 */
HOST int nterms;                   /* number of channels                     */
HOST int othusn;                   /* another channel                        */
HOST int pfnlvl;                   /* profanity of the input                 */
HOST char *prfbuf;                 /* output text buffer                     */
HOST char *prfptr;                 /* its end                                */
HOST struct module **module;       /* the modules                            */
HOST char *margv[];                /* input word starts                      */
HOST char *margn[];                /* input word ends                        */
HOST int margc;                    /* input word count                       */
HOST int usrnum;                   /* current channel                        */
HOST char *vdaptr;                 /* its work area                          */
HOST char input[];                 /* the input line                         */

extern short register_module(struct module *);
extern void register_textvar(char *,char *(*)(void));
extern void dclvda(int);
extern char *vdaoff(int);
extern struct user *usroff(int);
extern struct usracc *uacoff(int);
extern void curusr(int);
extern int hasmkey(int);
extern void rtkick(int,void (*)(void));
extern void dfsthn(void);
extern void shocst(char *,char *,...);
extern void catastro(char *);
extern u16 now(void);
extern u16 today(void);
extern char *alcmem(unsigned);
extern char *alczer(unsigned);
extern char *alcdup(char *);
extern void stzcpy(char *,char *,int);
extern short sameas(char *,char *);
extern short sameto(char *,char *);
extern char *l2as(long);

/* credits */
extern short crdusr(char *,char *,int,int);
extern int odedcrd(int,long,int,int);
extern int otstcrd(int,long,int);

/* input */
extern void bgncnc(void);
extern int endcnc(void);
extern u8 cncchr(void);
extern char *cncall(void);
extern void rstrin(void);

/* output */
extern void clrprf(void);
extern void prf(char *,...);
extern void prfmsg(int,...);
extern void outprf(int);
extern void rstrxf(void);
extern void stansi(void);
extern void xlttxv(char *,int);

/* options, message and .MDF files */
extern HMCVFILE opnmsg(char *);
extern void clsmsg(HMCVFILE);
extern void setmbk(HMCVFILE);
extern char *getMsgBlk(int);
extern int numopt(int,int,int);
extern long lngopt(int,long,long);
extern short ynopt(int);
extern int chropt(int);
extern char *stgopt(int);
extern char *gmdnam(char *);
extern char *scnmdf(char *,char *);

/* Btrieve data files */
extern DFAFILE *dfaOpen(char *,int,int);
extern void dfaClose(DFAFILE *);
extern void dfaSetBlk(DFAFILE *);
extern short dfaQuery(void *,int,int);
extern short dfaQueryNP(int);
extern short dfaAcqLock(void *,void *,int,int,int);
extern void dfaGetAbsLock(void *,long,int,int);
extern long dfaAbs(void);
extern void dfaUpdate(void *);
extern void dfaInsert(void *);

/*--- communications (GALGSBL.DLL) ----------------------------------------*/

HOST char bturno[];                /* BBS registration number                */

extern void btuinj(int,int);
extern short btuoba(int);
extern int btucmd(int,char *);
extern void btuclo(int);

/*--- names of the DOS source for host routines ---------------------------*/

#define setmem(p,n,c) memset(p,c,n)
#define movmem(s,d,n) memmove(d,s,n)
#define setbtv(p) dfaSetBlk(p)
#define qrybtv(k,n,o) dfaQuery(k,n,o)
#define qeqbtv(k,n) dfaQuery(k,n,55)
#define qhibtv(n) dfaQuery(NULL,n,63)
#define qprbtv() dfaQueryNP(57)
#define obtbtv(d,k,n,o) dfaAcqLock(d,k,n,o,0)
#define gabbtv(d,a,k) dfaGetAbsLock(d,a,k,0)
#define absbtv() dfaAbs()
#define updbtv(p) dfaUpdate(p)
#define insbtv(p) dfaInsert(p)

#endif
