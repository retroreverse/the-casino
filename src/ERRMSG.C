#ifdef GCWINNT
/***************************************************************************
 *   ERRMSG.C                                                              *
 *                                                                         *
 *   Take the server down with a message.                                  *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   ERRMSG.C                                                              *
 *                                                                         *
 *   Fatal-error helper for The Casino.  fatalmsg() writes the module's   *
 *   name and the text into the output buffer and hands the buffer to      *
 *   catastro(), which shuts the system down.                              *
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
fatalmsg(
char *fmt,...)
#else
/*
Fatal error: clears the output buffer, writes "<module name>: " and the
caller's text into it, and passes the whole buffer to catastro(), which
does not return.
*/
void fatalmsg(           /* report a fatal error and shut down   */
              char* fmt, /*   printf-style format                */
              ...)       /*   arguments for the format           */
#endif
{
#ifdef GCWINNT
     va_list args;
#else
  va_list ap;
#endif

#ifdef GCWINNT
     clrprf();
     prf("%s: ",module[casstt]->descrp);
     va_start(args,fmt);
     vprf(fmt,args);
     catastro(prfbuf);
#else
  /* begin a new output text */
  clrprf();
  /* with the module's name */
  prf("%s: ", module[casstt]->descrp);
  /* then the caller's text */
  va_start(ap, fmt);
  vprf(fmt, ap);
  /* report it and shut the system down */
  catastro(prfbuf);
#endif
}
