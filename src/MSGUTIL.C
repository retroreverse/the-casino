#ifdef GCWINNT
/***************************************************************************
 *   MSGUTIL.C                                                             *
 *                                                                         *
 *   prf() and prfmsg() with an argument list.                             *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   MSGUTIL.C                                                             *
 *                                                                         *
 *   Formatted-output helpers for The Casino.  vprf() and vprfmsg()       *
 *   are the versions of prf() and prfmsg() that take the arguments as     *
 *   a list.  Every call goes through regguard() first.                    *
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
vprf(
char *fmt,
va_list args)
#else
/*
Formats text into the kernel's output buffer and moves the buffer
pointer past it, like prf() does.  Called by vprfmsg() and
fatalmsg().  regguard() runs first, on every call.
*/
void vprf(            /* format into the output buffer        */
          char* fmt,  /*   printf-style format                */
          va_list ap) /*   the caller's arguments             */
#endif
{
#ifdef GCWINNT
     regguard();
     vsprintf(prfptr,fmt,args);
     prfptr+=strlen(prfptr);
#else
  /* the registration guard runs on every call */
  regguard();
  /* format into the kernel's output buffer */
  vsprintf(prfptr, fmt, ap);
  /* and move the buffer pointer past the text */
  prfptr += strlen(prfptr);
#endif
}

#ifdef GCWINNT
void
vprfmsg(
short msg,
va_list args)
#else
/*
Takes message number msgno from the module's message file and formats it
with the caller's arguments into the output buffer (through vprf()).
*/
void vprfmsg(            /* vprf() of a message from the .MSG    */
             int msgno,  /*   message number in the .MSG file    */
             va_list ap) /*   the caller's arguments             */
#endif
{
#ifdef GCWINNT
     vprf(getMsgBlk(msg),args);
#else
  /* the message text is the format */
  vprf(getmsg(msgno), ap);
#endif
}
