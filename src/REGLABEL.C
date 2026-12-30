#ifdef GCWINNT
/***************************************************************************
 *   REGLABEL.C                                                            *
 *                                                                         *
 *   The version of the module.                                            *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   REGLABEL.C                                                            *
 *                                                                         *
 *   The registration label of The Casino.  reglabel() gives the text     *
 *   shown in the start-up line: the version, then "-DEMO" when the        *
 *   copy is not registered or the edition (the player limit) when         *
 *   there is one.  version_number() gives the version as a number for     *
 *   the registration key.                                                 *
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
char *vertxt;

char *
reglabel(void)                     /* "1.00-DEMO", "1.00-8" or "1.00"        */
#else
/*
Returns the label of this copy: "1.00-DEMO" for a copy that is not
registered, "1.00-2" for a registered one with a limit of 2 players, "1.00"
for one without a limit.  The text lives in the ring of VSPR2.C, so it is
good until a few more strings are built.
*/
char* reglabel(void) /* label of this copy                   */
#endif
{
#ifdef GCWINNT
     if (regdemo) {
          return(spr2("%s-DEMO",vertxt));
     }
     if (regedition > 0) {
          return(spr2("%s-%d",vertxt,regedition));
     }
     return(spr2("%s",vertxt));
#else
  /* a demo copy: say so in the label */
  if (regdemo) {
    return (spr2("%s-DEMO", vertxt));
  }
  /* the edition's player limit */
  if (regedition > 0) {
    return (spr2("%s-%d", vertxt, regedition));
  }
  return (spr2("%s", vertxt));
#endif
}

#ifdef GCWINNT
long
version_number(void)               /* the digits of the version: 100         */
#else
/*
Returns the digits of the version text as a number: 100 for "1.00".
*/
long version_number(void) /* version text as a number             */
#endif
{
#ifdef GCWINNT
     char *s;
     long n;
#else
  char* s;
  long n = 0;
#endif

#ifdef GCWINNT
     n=0;
     for (s=vertxt ; *s ; s++) {
          if (isdigit(*s)) {
               n=n*10+((u8)*s-'0');
          }
     }
     return(n);
#else
  for (s = vertxt; *s; ++s) {
    if (isdigit(*s)) {
      n = n * 10 + (*s - '0');
    }
  }
  return (n);
#endif
}
