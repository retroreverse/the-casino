#ifdef GCWINNT
/***************************************************************************
 *   ROTATE.C                                                              *
 *                                                                         *
 *   Rotate the bits of a number.  The bit that comes back in is always bit*
 *   31 (or tested there), so only the 32-bit routines do what they say.   *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   ROTATE.C                                                              *
 *                                                                         *
 *   Bit rotation for The Casino: values of 32, 16 and 8 bits rotated     *
 *   right or left by a number of places.  Only rotr32() is used, by       *
 *   the random-number generator.  The five others are linked in with      *
 *   it.                                                                   *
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
u32
rotr32(
u32 value,
short count)
#else
/*
Rotates a 32-bit value right by count places.
*/
unsigned long rotr32(                     /* rotate 32 bits right      */
                     unsigned long value, /*   value                   */
                     int count)           /*   places                  */
#endif
{
#ifdef GCWINNT
     int i,bit;
#else
  int i, bit;
#endif

#ifdef GCWINNT
     for (i=0 ; i < count ; i++) {
          bit=value&1;
          value>>=1;
          if (bit) {
               value|=0x80000000UL;
          }
     }
     return(value);
#else
  for (i = 0; i < count; i++) {
    /* the bit that drops off comes back at the top */
    bit = (int)(value & 1);
    value >>= 1;
    if (bit) {
      value |= 0x80000000L;
    }
  }
  return (value);
#endif
}

#ifdef GCWINNT
u32
rotl32(
u32 value,
short count)
#else
/*
Rotates a 32-bit value left by count places.
*/
unsigned long rotl32(                     /* rotate 32 bits left       */
                     unsigned long value, /*   value                   */
                     int count)           /*   places                  */
#endif
{
#ifdef GCWINNT
     int i,bit;
#else
  int i, bit;
#endif

#ifdef GCWINNT
     for (i=0 ; i < count ; i++) {
          bit=(value&0x80000000UL) ? 1 : 0;
          value<<=1;
          if (bit) {
               value|=1;
          }
     }
     return(value);
#else
  for (i = 0; i < count; i++) {
    /* the bit that drops off comes back at the bottom */
    bit = (value & 0x80000000L) ? 1 : 0;
    value <<= 1;
    if (bit) {
      value |= 1;
    }
  }
  return (value);
#endif
}

#ifdef GCWINNT
u16
rotr16(
u16 value,
short count)
#else
/*
The 16-bit version of rotr32().  (sic) The top bit is set with the 32-bit
constant, so it is lost: the routine only shifts.
*/
unsigned rotr16(                /* rotate 16 bits right                */
                unsigned value, /*   value                             */
                int count)      /*   places                            */
#endif
{
#ifdef GCWINNT
     int i,bit;
#else
  int i, bit;
#endif

#ifdef GCWINNT
     for (i=0 ; i < count ; i++) {
          bit=value&1;
          value>>=1;
          if (bit) {
               value|=0x80000000UL;
          }
     }
     return(value);
#else
  for (i = 0; i < count; i++) {
    bit = value & 1;
    value >>= 1;
    if (bit) {
      value |= 0x8000;
    }
  }
  return (value);
#endif
}

#ifdef GCWINNT
u16
rotl16(
u16 value,
short count)
#else
/*
The 16-bit version of rotl32().  (sic) The test uses the 32-bit constant,
so it is never true: the routine only shifts.
*/
unsigned rotl16(                /* rotate 16 bits left                 */
                unsigned value, /*   value                             */
                int count)      /*   places                            */
#endif
{
#ifdef GCWINNT
     int i,bit;
#else
  int i, bit;
#endif

#ifdef GCWINNT
     for (i=0 ; i < count ; i++) {
          bit=((u32)value&0x80000000UL) ? 1 : 0;
          value<<=1;
          if (bit) {
               value|=1;
          }
     }
     return(value);
#else
  for (i = 0; i < count; i++) {
    bit = (value & 0x8000) ? 1 : 0;
    value <<= 1;
    if (bit) {
      value |= 1;
    }
  }
  return (value);
#endif
}

#ifdef GCWINNT
u8
rotr8(
u8 value,
short count)
#else
/*
The 8-bit version of rotr32(), with the same mistake as rotr16().
*/
unsigned char rotr8(                     /* rotate 8 bits right        */
                    unsigned char value, /*   value                    */
                    int count)           /*   places                   */
#endif
{
#ifdef GCWINNT
     int i,bit;
#else
  int i, bit;
#endif

#ifdef GCWINNT
     for (i=0 ; i < count ; i++) {
          bit=value&1;
          value>>=1;
          if (bit) {
               value|=0x80000000UL;
          }
     }
     return(value);
#else
  for (i = 0; i < count; i++) {
    bit = value & 1;
    value >>= 1;
    if (bit) {
      value |= 0x8000;
    }
  }
  return (value);
#endif
}

#ifdef GCWINNT
u8
rotl8(
u8 value,
short count)
#else
/*
The 8-bit version of rotl32(), with the same mistake as rotl16().
*/
unsigned char rotl8(                     /* rotate 8 bits left         */
                    unsigned char value, /*   value                    */
                    int count)           /*   places                   */
#endif
{
#ifdef GCWINNT
     int i,bit;
#else
  int i, bit;
#endif

#ifdef GCWINNT
     for (i=0 ; i < count ; i++) {
          bit=(value&(u8)0x80000000UL) ? 1 : 0;
          value<<=1;
          if (bit) {
               value|=1;
          }
     }
     return(value);
#else
  for (i = 0; i < count; i++) {
    bit = (value & (unsigned char)0x8000) ? 1 : 0;
    value <<= 1;
    if (bit) {
      value |= 1;
    }
  }
  return (value);
#endif
}
