#ifdef GCWINNT
/***************************************************************************
 *   SPR2.C                                                                *
 *                                                                         *
 *   sprintf() to one of a ring of buffers, so that several results can be *
 *   used at the same time.                                                *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   SPR2.C                                                                *
 *                                                                         *
 *   spr2(), the printf-style front of the text ring of VSPR2.C.           *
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
#define RINGSZ 4096

char *ring=NULL;                   /* the buffers, once they are allocated   */
char *ringcur;                     /* where the next text goes               */
short ringused;                    /* bytes in use before it                 */

char *
vspr2(
char *fmt,
va_list args)
#else
/*
Formats text printf-style into the text ring (VSPR2.C) and returns it.
*/
char* spr2(           /* printf into the string ring          */
           char* fmt, /*   printf-style format                */
           ...)       /*   arguments for the format           */
#endif
{
#ifdef GCWINNT
     char *result;
     short n;
#else
  char* p;
  va_list ap;
#endif

#ifdef GCWINNT
     regguard();
     if (!ring) {
          ring=alcmem(RINGSZ);
          ringcur=ring;
          ringused=0;
     }
     result=ringcur;
     n=vsprintf(ringcur,fmt,args)+1;
     ringused+=n;
     if (ringused > RINGSZ/2) {
          ringcur=ring;
          ringused=0;
     }
     else {
          ringcur+=n;
     }
     return(result);
#else
  va_start(ap, fmt);
  p = vspr2(fmt, ap);
  return (p);
#endif
}
