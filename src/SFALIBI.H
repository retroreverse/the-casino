/* SFALIBI.H: what the library sources share among themselves. */
#ifndef SFALIBI_H
#define SFALIBI_H

#include "WGNT.H"
#include "SFALIB.H"

struct digest {                    /* SHA.C: a digest being made             */
     u32 h[5];                     /* +00  running hash                      */
     u32 count[2];                 /* +14  length in bits, low half first    */
     u32 block[16];                /* +1C  the block being filled            */
};

/* ROTATE.C: rotate the bits of a number */
extern u32 rotr32(u32 value,short count);
extern u32 rotl32(u32 value,short count);
extern u16 rotr16(u16 value,short count);
extern u16 rotl16(u16 value,short count);
extern u8 rotr8(u8 value,short count);
extern u8 rotl8(u8 value,short count);

/* SHA.C: the digest that a registration key is made of */
extern u32 sha_first_word(short length,char *text);
extern void sha_init(struct digest *d);
extern void sha_update(struct digest *d,short length,char *text);
extern void sha_transform(struct digest *d);
extern void sha_final(struct digest *d);
extern void sha_swap_words(u32 *data,short length);

/* SHOWFILE.C */
extern short readline(char *line,short size,FILE *fp);

/* PROMPT.C */
extern short show_prompt(short substt);

/* REGCHECK.C */
extern char *regkey(u32 value);
extern short find_key_edition(char *name,char *entered);
extern void set_edition(short *edition,short clear);

/* the module's own: every module of this vendor defines these */
extern short casstt;               /* its module number                      */
extern char *hostname;             /* the host it is made for                */
extern char mdfname[];             /* its .MDF file                          */

#endif
