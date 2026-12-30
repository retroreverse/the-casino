#ifdef GCWINNT
/***************************************************************************
 *   REPROMPT.C                                                            *
 *                                                                         *
 *   A message about wrong input, and the prompt again.                    *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   REPROMPT.C                                                            *
 *                                                                         *
 *   Message helper for The Casino.  msgreprompt() sends a message from   *
 *   the .MSG file and then puts the player back at the prompt of the      *
 *   state he is in.                                                       *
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
msgreprompt(
short msg,...)
#else
/*
Sends message number msgno (with its arguments) to the player, takes the
rest of the input line away with cncall() and re-displays the prompt of his
current substate.
*/
void msgreprompt(           /* send a message, then re-prompt       */
                 int msgno, /*   message number in the .MSG file    */
                 ...)       /*   arguments for the message's %s etc */
#endif
{
#ifdef GCWINNT
     va_list args;
#else
  va_list ap;
#endif

#ifdef GCWINNT
     va_start(args,msg);
     vprfmsg(msg,args);
     cncall();
     show_prompt(usrptr->substt);
#else
  va_start(ap, msgno);
  vprfmsg(msgno, ap);
  cncall();
  show_prompt(usrptr->substt);
#endif
}
