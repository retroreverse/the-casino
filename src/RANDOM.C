#ifdef GCWINNT
/***************************************************************************
 *   RANDOM.C                                                              *
 *                                                                         *
 *   Random numbers, from a table that is changed with every number drawn. *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   RANDOM.C                                                              *
 *                                                                         *
 *   Random numbers for The Casino.  A table of 55 longs is walked        *
 *   round and round; each number is made from two entries of the table    *
 *   and replaces one of them.  The table is filled from the clock the     *
 *   first time a number is asked for.                                     *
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
#define RNDSIZ 55
#else
static int rndready = 0;          /* 1 = the table is filled (ds13:0000)*/
static int rndpos = 0;            /* next entry of the table            */
static unsigned long rndtab[55];  /* the table                          */
#endif

#ifdef GCWINNT
short rndready=0;                  /* the table is filled                    */
short rndpos=0;                    /* where the last number came from        */
u32 rndtab[RNDSIZ];

short
rndint(                            /* low to high, both included             */
short low,
short high)
#else
/*
Returns a random int from lo to hi inclusive.
*/
int rndint(        /* random int in [lo, hi]               */
           int lo, /*   lowest value                       */
           int hi) /*   highest value                      */
#endif
{
#ifdef GCWINNT
     return(rndlong(low,high));
#else
  return ((int)rndlong((long)lo, (long)hi));
#endif
}

#ifdef GCWINNT
long
rndlong(
long low,
long high)
#else
/*
Returns a random long from lo to hi inclusive.
*/
long rndlong(         /* random long in [lo, hi]              */
             long lo, /*   lowest value                       */
             long hi) /*   highest value                      */
#endif
{
#ifdef GCWINNT
     return(rndnext(high-low)+low);
#else
  return (rndnext(hi - lo) + lo);
#endif
}

#ifdef GCWINNT
long
rndnext(                           /* 0 to limit                             */
long limit)                        /* <0 = fill the table again first        */
#else
/*
Makes the next number, from 0 to limit inclusive.  A negative limit fills
the table again first (regcheck() does so at start-up).
*/
long rndnext(            /* next random number                   */
             long limit) /*   highest value                      */
#endif
{
#ifdef GCWINNT
     short i;
     u32 value;
#else
  int i;
  unsigned long value;
#endif

#ifdef GCWINNT
     if (!rndready || limit < 0) {
          rndready=1;
          rndtab[0]=(now()^0x659F1BB3UL)+1;
          for (i=1 ; i < RNDSIZ ; i++) {
               rndtab[i]=(rotr32(rndtab[i-1],1)^rndtab[0])+1;
          }
          limit=limit < 0 ? -limit : limit;
     }
     value=(rotr32(rndtab[(rndpos+29)%RNDSIZ],1)^rndtab[rndpos])+1;
     rndtab[rndpos]=value;
     rndpos=(rndpos+1)%RNDSIZ;
     return(value%(limit+1));
#else
  if (!rndready || limit < 0) {
    rndready = 1;
    rndtab[0] = (now() ^ 0x659F1BB3L) + 1;
    for (i = 1; i < 55; ++i) {
      rndtab[i] = (rotr32(rndtab[i - 1], 1) ^ rndtab[0]) + 1;
    }
    limit = limit < 0 ? -limit : limit;
  }
  value = (rotr32(rndtab[(rndpos + 29) % 55], 1) ^ rndtab[rndpos]) + 1;
  rndtab[rndpos] = value;
  rndpos = (rndpos + 1) % 55;
  return (value % (limit + 1));
#endif
}
