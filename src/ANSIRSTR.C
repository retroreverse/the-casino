#ifdef GCWINNT
/***************************************************************************
 *   ANSIRSTR.C                                                            *
 *                                                                         *
 *   rstrxf() without page breaks, and some small routines.                *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   ANSIRSTR.C                                                            *
 *                                                                         *
 *   Output translation for The Casino.  ansirstrxf() runs the            *
 *   kernel's rstrxf() with the user's page-break length set to            *
 *   "continuous" (CTNUOS) and puts the user's setting back afterwards.    *
 *                                                                         *
 **************************************************************************/
#endif

#ifdef GCWINNT
#include "SFALIBI.H"
#else
#include "gcomm.h"
#include "majorbbs.h"
#include "sfalib.h"
#endif

#ifdef GCWINNT
void
ansirstrxf(void)
#else
/*
Runs rstrxf() (the kernel's translation of the user's output stream)
with the screen-break length in the user's account set to CTNUOS (continuous
output, as the SDK's own sources do around rstrxf()), and puts the
user's own setting back afterwards.
*/
void ansirstrxf(void) /* rstrxf() with page breaks off        */
#endif
{
#ifdef GCWINNT
     short saved;
#else
  int saved;
#endif

#ifdef GCWINNT
     regguard();
     saved=usaptr->scnbrk;
     usaptr->scnbrk=CTNUOS;
     rstrxf();
     usaptr->scnbrk=saved;
#else
  /* the registration guard runs on every call */
  regguard();
  /* keep the user's screen-break setting */
  saved = usaptr->scnbrk;
  /* continuous output: no page breaks */
  usaptr->scnbrk = CTNUOS;
  /* translate the output */
  rstrxf();
  /* put the setting back */
  usaptr->scnbrk = saved;
#endif
}
#ifdef GCWINNT

char *
spr2(                              /* sprintf() to a buffer of its own       */
char *fmt,...)
{
     va_list args;

     va_start(args,fmt);
     return(vspr2(fmt,args));
}

char *                             /* returns its end                        */
upper_text(                        /* turn text into capitals                */
char *s)
{
     regguard();
     while (*s) {
          *s=toupper((u8)*s);
          s++;
     }
     return(s);
}
#endif
