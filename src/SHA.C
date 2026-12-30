#ifdef GCWINNT
/***************************************************************************
 *   SHA.C                                                                 *
 *                                                                         *
 *   The Secure Hash Algorithm (the first one, of 1993).                   *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   SHA.C                                                              *
 *                                                                         *
 *   The digest a registration key is made from: SHA-1 as first            *
 *   published (SHA-0, without the rotation in the message schedule),      *
 *   of which only the first word is used.                                 *
 *                                                                         *
 **************************************************************************/
#endif

#ifdef GCWINNT
#include "SFALIBI.H"
#else
#include "gcomm.h"
#undef setmem                 /* the routine itself, not the SDK's memset() */
#include "majorbbs.h"
#include "sfalib.h"
#endif

#ifdef GCWINNT
#define ROL(n,bits) (((n)<<(bits))|((n)>>(32-(bits))))
#else
/* the hash a digest starts from (ds10:0000) */
static unsigned long sha_seed[5] = {0x67452301L, 0xEFCDAB89L, 0x98BADCFEL,
                                    0x10325476L, 0xC3D2E1F0L};
#endif

#ifdef GCWINNT
u32 shaseed[5]={
     0x67452301UL,0xEFCDAB89UL,0x98BADCFEUL,0x10325476UL,0xC3D2E1F0UL
};

u32                                /* returns the first 32 of its 160 bits   */
sha_first_word(
short length,
char *text)
#else
/*
First word of the digest of a text.
*/
unsigned long sha_first_word(             /* first word of a digest    */
                             int length,  /*   length of the text      */
                             char* input) /*   the text                */
#endif
{
#ifdef GCWINNT
     struct digest d;
#else
  struct digest ctx;
#endif

#ifdef GCWINNT
     sha_init(&d);
     sha_update(&d,length,text);
     sha_final(&d);
     return(d.h[0]);
#else
  sha_init(&ctx);
  sha_update(&ctx, length, input);
  sha_final(&ctx);
  return (ctx.h[0]);
#endif
}

#ifdef GCWINNT
void
sha_init(
struct digest *d)
#else
/*
Starts a digest.
*/
void sha_init(struct digest* ctx) /* start a digest                  */
#endif
{
#ifdef GCWINNT
     short i;
#else
  int i;
#endif

#ifdef GCWINNT
     for (i=0 ; i < 5 ; i++) {
          d->h[i]=shaseed[i];
     }
     d->count[0]=0;
     d->count[1]=0;
#else
  for (i = 0; i < 5; i++) {
    ctx->h[i] = sha_seed[i];
  }
  ctx->count[0] = 0;
  ctx->count[1] = 0;
#endif
}

#ifdef GCWINNT
void
sha_update(
struct digest *d,
short length,
char *text)
#else
/*
Adds count bytes to a digest.  Whole blocks of 64 bytes are hashed at once;
what is left waits in the block.  (sic) A second call would write over it.
*/
void sha_update(                      /* add text to a digest          */
                struct digest* ctx, /*   the digest                  */
                int count,            /*   number of bytes             */
                char* input)          /*   the bytes                   */
#endif
{
#ifdef GCWINNT
     if (d->count[0]+((long)length<<3) < d->count[0]) {
          d->count[1]++;
     }
     d->count[0]+=(long)length<<3;
     d->count[1]+=(long)length>>29;
     while (length >= 64) {
          memcpy(d->block,text,64);
          sha_swap_words(d->block,64);
          sha_transform(d);
          text+=64;
          length-=64;
     }
     memcpy(d->block,text,length);
#else
  /* the length is counted in bits, in two words */
  if (ctx->count[0] + ((long)count << 3) < ctx->count[0]) {
    ctx->count[1]++;
  }
  ctx->count[0] += (long)count << 3;
  ctx->count[1] += (long)count >> 29;
  while (count >= 64) {
    memcpy(ctx->block, input, 64);
    sha_swap_words(ctx->block, 64);
    sha_transform(ctx);
    input += 64;
    count -= 64;
  }
  memcpy(ctx->block, input, count);
#endif
}

#ifdef GCWINNT
void
sha_transform(
struct digest *d)
#else
/*
Hashes one block of 64 bytes: 80 rounds in four groups of 20.
*/
void sha_transform(struct digest* ctx) /* hash one block             */
#endif
{
#ifdef GCWINNT
     u32 a,b,c,e,f,temp,w[80];
     short i;
#else
  int i;
  unsigned long temp, a, b, c, d, e, w[80];
#endif

#ifdef GCWINNT
     for (i=0 ; i < 16 ; i++) {
          w[i]=d->block[i];
     }
     for (i=16 ; i < 80 ; i++) {
          w[i]=w[i-3]^w[i-8]^w[i-14]^w[i-16];
     }
     a=d->h[0];
     b=d->h[1];
     c=d->h[2];
     e=d->h[3];
     f=d->h[4];
     for (i=0 ; i < 80 ; i++) {
          if (i < 20) {
               temp=ROL(a,5)+((b&c)|(~b&e))+f+w[i]+0x5A827999UL;
          }
          else if (i < 40) {
               temp=ROL(a,5)+(b^c^e)+f+w[i]+0x6ED9EBA1UL;
          }
          else if (i < 60) {
               temp=ROL(a,5)+((b&c)|(b&e)|(c&e))+f+w[i]+0x8F1BBCDCUL;
          }
          else {
               temp=ROL(a,5)+(b^c^e)+f+w[i]+0xCA62C1D6UL;
          }
          f=e;
          e=c;
          c=ROL(b,30);
          b=a;
          a=temp;
     }
     d->h[0]+=a;
     d->h[1]+=b;
     d->h[2]+=c;
     d->h[3]+=e;
     d->h[4]+=f;
#else
  /* the 16 words of the block are spread out to 80 */
  for (i = 0; i < 16; ++i) {
    w[i] = ctx->block[i];
  }
  for (i = 16; i < 80; ++i) {
    w[i] = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
  }
  a = ctx->h[0];
  b = ctx->h[1];
  c = ctx->h[2];
  d = ctx->h[3];
  e = ctx->h[4];
  for (i = 0; i < 80; ++i) {
    if (i < 20) {
      temp = ((a << 5) | (a >> 27)) + ((b & c) | (~b & d)) + e + w[i] +
             0x5A827999L;
    } else if (i < 40) {
      temp = ((a << 5) | (a >> 27)) + (b ^ c ^ d) + e + w[i] + 0x6ED9EBA1L;
    } else if (i < 60) {
      temp = ((a << 5) | (a >> 27)) + ((b & c) | (b & d) | (c & d)) + e +
             w[i] + 0x8F1BBCDCL;
    } else {
      temp = ((a << 5) | (a >> 27)) + (b ^ c ^ d) + e + w[i] + 0xCA62C1D6L;
    }
    e = d;
    d = c;
    c = (b << 30) | (b >> 2);
    b = a;
    a = temp;
  }
  ctx->h[0] += a;
  ctx->h[1] += b;
  ctx->h[2] += c;
  ctx->h[3] += d;
  ctx->h[4] += e;
#endif
}

#ifdef GCWINNT
void
sha_final(
struct digest *d)
#else
/*
Ends a digest: the end mark 0x80, zeros up to the last 8 bytes, the length
in bits, and the last block is hashed.
*/
void sha_final(struct digest* ctx) /* end a digest                   */
#endif
{
#ifdef GCWINNT
     u32 low,high;
     short n;
#else
  unsigned long low, high;
  int count;
#endif

#ifdef GCWINNT
     low=d->count[0];
     high=d->count[1];
     n=(d->count[0]>>3)&63;
     ((u8 *)d->block)[n++]=0x80;
     if (n > 56) {
          memset((char *)d->block+n,0,64-n);
          sha_swap_words(d->block,64);
          sha_transform(d);
          memset(d->block,0,56);
     }
     else {
          memset((char *)d->block+n,0,56-n);
     }
     sha_swap_words(d->block,64);
     d->block[14]=high;
     d->block[15]=low;
     sha_transform(d);
     sha_swap_words(d->block,20);
#else
  low = ctx->count[0];
  high = ctx->count[1];
  count = (int)((ctx->count[0] >> 3) & 0x3F);
  ((unsigned char*)ctx->block)[count++] = 0x80;
  if (count > 56) {
    /* no room for the length: it goes into a block of its own */
    setmem((char*)ctx->block + count, 64 - count, 0);
    sha_swap_words(ctx->block, 64);
    sha_transform(ctx);
    setmem(ctx->block, 56, 0);
  } else {
    setmem((char*)ctx->block + count, 56 - count, 0);
  }
  sha_swap_words(ctx->block, 64);
  ctx->block[14] = high;
  ctx->block[15] = low;
  sha_transform(ctx);
  /* (sic) the block, not the hash, is swapped back */
  sha_swap_words(ctx->block, 20);
#endif
}

#ifdef GCWINNT
void
sha_swap_words(                    /* turn round the bytes of 32-bit numbers */
u32 *data,
short length)                      /* in bytes                               */
#else
/*
Reverses the byte order of every long in a buffer.
*/
void sha_swap_words(                     /* reverse the bytes of longs */
                    unsigned long* data, /*   the longs                */
                    int length)          /*   length in bytes          */
#endif
{
#ifdef GCWINNT
     short i;
     u32 n;
#else
  int i;
  unsigned long t;
#endif

#ifdef GCWINNT
     length=(unsigned)length>>2;
     for (i=0 ; i < length ; i++) {
          n=(data[i]<<16)|(data[i]>>16);
          data[i]=((n&0xFF00FF00UL)>>8)|((n&0x00FF00FFUL)<<8);
     }
#else
  length = (unsigned)length >> 2;
  for (i = 0; i < length; ++i) {
    t = (data[i] << 16) | (data[i] >> 16);
    data[i] = ((t & 0xFF00FF00L) >> 8) | ((t & 0x00FF00FFL) << 8);
  }
#endif
}
