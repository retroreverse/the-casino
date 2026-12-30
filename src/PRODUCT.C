#ifdef GCWINNT
/***************************************************************************
 *   PRODUCT.C                                                             *
 *                                                                         *
 *   The line in the audit trail about the module that was started.        *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   PRODUCT.C                                                             *
 *                                                                         *
 *   The product line of The Casino, with which the module presents       *
 *   itself.                                                               *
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
show_product_line(
char *name)
#else
/*
Shows "<name> v<label>" and the copyright line, with the year of today's
date, on the status screen.
*/
void show_product_line(            /* show the start-up line           */
                       char* name) /*   name of the module             */
#endif
{
#ifdef GCWINNT
     char *copyright;
#else
  char* copyright;
#endif

#ifdef GCWINNT
     copyright=spr2("Copyright (c)%d Soft Arts Ltd.",1980+((today()>>9)&127));
     usrnum=-1;
     shocst(spr2("%s v%s",name,reglabel()),copyright);
#else
  copyright = spr2("Copyright (c)%d Soft Arts Ltd.",
                   1980 + ((today() >> 9) & 127));
  usrnum = -1;
  shocst(spr2("%s v%s", name, reglabel()), copyright);
#endif
}
