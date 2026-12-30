#ifdef GCWINNT
/***************************************************************************
 *   SFALIB.H                                                              *
 *                                                                         *
 *   The Soft Arts library: date and time text, registration, the file     *
 *   pager, random numbers and formatted text.                             *
 ***************************************************************************/
#ifndef SFALIB_H
#define SFALIB_H

#include "WGNT.H"

/* REGCHECK.C, REGLABEL.C: registration */
extern char *vertxt;               /* version, "1.00"                        */
extern short regdemo;              /* 1 = no valid registration key          */
extern short regedition;           /* most users at a time, 0 = no limit     */
extern HMCVFILE regcheck(char *name,short *messages,short lookup);
extern void regguard(void);
extern char *reglabel(void);
extern long version_number(void);
extern void show_product_line(char *name);

/* DATETIME.C: text of the present date and time */
extern char *date_text(short style);
extern char *time_text(short style);
extern char *weekday_text(short style);

/* SPR2.C, MSGUTIL.C, REPROMPT.C, ERRMSG.C: text */
extern char *spr2(char *fmt,...);
extern char *vspr2(char *fmt,va_list args);
extern void vprf(char *fmt,va_list args);
extern void vprfmsg(short msg,va_list args);
extern void msgreprompt(short msg,...);
extern void fatalmsg(char *fmt,...);
extern void ansirstrxf(void);
extern char *upper_text(char *s);

/* SHOWFILE.C: show a text file page by page */
extern FILE *showopen(char *name);
extern short showpage(FILE **fpp);
extern void closefile(FILE **fpp);

/* RANDOM.C: random numbers */
extern short rndint(short low,short high);
extern long rndlong(long low,long high);
extern long rndnext(long limit);


#endif
#else
/***************************************************************************
 *   SFALIB.H                                                              *
 *                                                                         *
 *   The Soft Arts library: date and time text, registration, the file     *
 *   pager, random numbers and formatted text.  Include it after gcomm.h   *
 *   and majorbbs.h.                                                       *
 ***************************************************************************/
#ifndef SFALIB_H
#define SFALIB_H

#include <stdarg.h>

struct digest {                    /* SHA.C: a digest being made             */
     unsigned long h[5];           /* +00  running hash                      */
     unsigned long count[2];       /* +14  length in bits, low half first    */
     unsigned long block[16];      /* +1C  the block being filled            */
};

/* the module's own: every module of this vendor defines these */
extern char *hostname;             /* the host it is made for                */
extern int casstt;                 /* its module number                      */
extern char mdfname[];             /* its .MDF file                          */

/* REGCHECK.C, REGLABEL.C, PRODUCT.C: registration */
#ifndef REGCHECK_C                 /* (that file defines them)               */
extern char *vertxt;               /* version, "1.00"                        */
extern int regdemo;                /* 1 = no valid registration key          */
extern int regedition;             /* most users at a time, 0 = no limit     */
#endif
extern HMCVFILE regcheck(char *name,int *messages,int lookup);
extern char *regkey(unsigned long value);
extern int find_key_edition(char *name,char *entered);
extern void set_edition(int *edition,int clear);
extern void regguard(void);
extern char *reglabel(void);
extern long version_number(void);
extern void show_product_line(char *name);

/* DATETIME.C: text of the present date and time */
extern char *date_text(int style);
extern char *time_text(int style);
extern char *weekday_text(int style);

/* SPR2.C, ANSIRSTR.C, MSGUTIL.C, REPROMPT.C, PROMPT.C, ERRMSG.C: text */
extern char *spr2(char *fmt,...);
extern char *vspr2(char *fmt,va_list args);
extern void vprf(char *fmt,va_list args);
extern void vprfmsg(int msg,va_list args);
extern void msgreprompt(int msg,...);
extern void show_prompt(int substt);
extern void fatalmsg(char *fmt,...);
extern void ansirstrxf(void);
extern char *upper_text(char *s);

/* SHOWFILE.C: show a text file page by page */
extern FILE *showopen(char *name);
extern int showpage(FILE **fpp);
extern void closefile(FILE **fpp);
extern int readline(char *line,int size,FILE *fp);

/* RANDOM.C: random numbers */
extern int rndint(int low,int high);
extern long rndlong(long low,long high);
extern long rndnext(long limit);

/* ROTATE.C: rotate the bits of a number */
extern unsigned long rotr32(unsigned long value,int count);
extern unsigned long rotl32(unsigned long value,int count);
extern unsigned rotr16(unsigned value,int count);
extern unsigned rotl16(unsigned value,int count);
extern unsigned char rotr8(unsigned char value,int count);
extern unsigned char rotl8(unsigned char value,int count);

/* SHA.C: the digest that a registration key is made of */
extern unsigned long sha_first_word(int length,char *text);
extern void sha_init(struct digest *d);
extern void sha_update(struct digest *d,int length,char *text);
extern void sha_transform(struct digest *d);
extern void sha_final(struct digest *d);
extern void sha_swap_words(unsigned long *data,int length);

#endif
#endif
