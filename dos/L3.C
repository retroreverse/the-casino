/* Casino: generated from the local naming catalog. */
#include "L3.H"

/*
 * Digest words text.
 * Original address: 0003:0000.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds digest_words_text(unsigned char far *s, int n, digest_u32 value)
{
    int digit;
    digest_u32 v = value, h;
    register int i;
    if (n > 0)
        v = value * n;
    h = pack_word(s);
    for (i = 0; i < 8; i++)
    {
        v *= (h & 15) + 1;
        h >>= 4;
        digit = v >> 28;
        v <<= 4;
        v += digit;
    }
    return regkey(v);
}

/*
 * Regkey.
 * Original address: 0003:00C3.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds regkey(digest_u32 v)
{
    register int i;
    register unsigned char c;
    (*(setmem__digest *)setmem)(digest_text, 9, 0);
    for (i = 0; i < 8; i++)
    {
        switch (i)
        {
        case 0:
        case 5:
        case 6:
        case 7:
            c = v % 26 + 'A';
            switch (c)
            {
            case 'O':
                c = 'P';
                break;
            case 'I':
                c = 'J';
                break;
            }
            digest_text[i] = c;
            break;
        default:
            digest_text[i] = v % 10 + '0';
            break;
        }
        v >>= 4;
    }
    return digest_text;
}

/*
 * Pack word.
 * Original address: 0003:0163.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

digest_u32 far _loadds pack_word(unsigned char far *s)
{
    unsigned char far *p;
    int digit;
    digest_u32 v = (((long)(*(library_state__digest *)&library_state) << 8) << 8) + ((long)(*(library_state__digest *)&library_state) << 8);
    p = s;
    while (*p && *p != '.')
    {
        v *= (*(toupper__digest *)toupper)(*p) + 1;
        digit = v >> 28;
        v <<= 4;
        v += digit;
        p++;
    }
    return v;
}

/*
 * Sha first word.
 * Original address: 0003:0217.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

digest_u32 far _loadds sha_first_word(int n, unsigned char far *s)
{
    digest_hash h;
    sha_init(&h);
    sha_update(&h, n, s);
    sha_final(&h);
    return h.h[0];
}

/*
 * Sha init.
 * Original address: 0003:025A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds sha_init(digest_hash far *h)
{
    register int i;
    for (i = 0; i < 5; i++)
        h->h[i] = digest_initial[i];
    h->low = 0;
    h->high = 0;
}

/*
 * Sha update.
 * Original address: 0003:02AC.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

void far _loadds sha_update(digest_hash far *h, register int count, unsigned char far *s)
{
    if (h->low + ((long)count << 3) < h->low)
        h->high++;
    h->low += (long)count << 3;
    h->high += (long)count >> 29;
    while (count >= 64)
    {
        (*(memcpy__digest *)memcpy)(h->data, s, 64);
        sha_swap_words((digest_u32 far *)h->data, 64);
        sha_transform(h);
        s += 64;
        count -= 64;
    }
    (*(memcpy__digest *)memcpy)(h->data, s, count);
}

/*
 * Sha transform.
 * Original address: 0003:0383.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -Oc

void far _loadds sha_transform(digest_hash far *h)
{
    int i;
    digest_u32 temp, a, b, c, d, e, w[80];
    for (i = 0; i < 16; i++)
        w[i] = ((digest_u32 far *)h->data)[i];
    for (i = 16; i < 80; i++)
        w[i] = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
    a = h->h[0];
    b = h->h[1];
    c = h->h[2];
    d = h->h[3];
    e = h->h[4];
    for (i = 0; i < 80; i++)
    {
        if (i < 20)
            temp = ROL(a, 5) + ((b & c) | (~b & d)) + e + w[i] + 0x5a827999UL;
        else if (i < 40)
            temp = ROL(a, 5) + (b ^ c ^ d) + e + w[i] + 0x6ed9eba1UL;
        else if (i < 60)
            temp = ROL(a, 5) + ((b & c) | (b & d) | (c & d)) + e + w[i] + 0x8f1bbcdcUL;
        else
            temp = ROL(a, 5) + (b ^ c ^ d) + e + w[i] + 0xca62c1d6UL;
        e = d;
        d = c;
        c = ROL(b, 30);
        b = a;
        a = temp;
    }
    h->h[0] += a;
    h->h[1] += b;
    h->h[2] += c;
    h->h[3] += d;
    h->h[4] += e;
}

/*
 * Sha final.
 * Original address: 0003:06F4.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -Oc

#pragma option -O-c

void far _loadds sha_final(digest_hash far *h)
{
    digest_u32 low, high;
    int n;
    low = h->low;
    high = h->high;
    n = (h->low >> 3) & 63;
    h->data[n++] = 0x80;
    if (n > 56)
    {
        (*(setmem__digest *)setmem)(h->data + n, 64 - n, 0);
        sha_swap_words((digest_u32 far *)h->data, 64);
        sha_transform(h);
        (*(setmem__digest *)setmem)(h->data, 56, 0);
    }
    else
        (*(setmem__digest *)setmem)(h->data + n, 56 - n, 0);
    sha_swap_words((digest_u32 far *)h->data, 64);
    ((digest_u32 far *)h->data)[14] = high;
    ((digest_u32 far *)h->data)[15] = low;
    sha_transform(h);
    sha_swap_words((digest_u32 far *)h->data, 20);
}

/*
 * Sha swap words.
 * Original address: 0003:0803.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -Oc

#pragma option -O-c

#pragma option -Oc

void far _loadds sha_swap_words(digest_u32 far *buf, int len)
{
    digest_u32 t;
    register int i;
    len = (unsigned)len >> 2;
    for (i = 0; i < len; i++)
    {
        t = (buf[i] << 16) | (buf[i] >> 16);
        ((digest_u32 far *)buf)[i] = ((t & 0xff00ff00UL) >> 8) | ((t & 0x00ff00ffUL) << 8);
    }
}

/*
 * Reglabel.
 * Original address: 0003:0891.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -Oc

#pragma option -O-c

#pragma option -Oc

void far _loadds reglabel()
{
    if (regdemo)
        (*(spr2__digest *)spr2)(text_value_demo, casino_version);
    else
        (*(spr2__digest *)spr2)(text_arg_arg_other, casino_version, regedition);
}

/* end of the macros of part08[PART08_SEG3=1,TSC_C=1,__BORLANDC__=1040] */
#undef ROL

/*
 * Show the Casino version and product status at start-up.
 * Original address: 0003:08CA.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

void far _loadds show_product_line(void)
{
    char far *name;
    char far *text;
    name = (char far *)((module__text)module)[casstt];
    if (regdemo)
        text = (*(library_state__text *)&library_state) + 0x35c;
    else
        text = spr2((*(library_state__text *)&library_state) + 0x37c, 1980 + ((today() >> 9) & 127));
    usrnum = -1;
    (*(shocst__text *)shocst)(spr2((*(library_state__text *)&library_state) + 0x39a, name, (*(reglabel__text *)reglabel)()), text);
}

/*
 * Registration adjustment.
 * Original address: 0003:0962.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

long far _loadds registration_adjustment(void)
{
    long value = 0L;
    if (regdemo)
    {
        value = 112256L;
        if (*user_flags & 1)
            value *= 128L;
        value -= 12092L;
        if (!(*user_flags & 2))
            value += 128L;
    }
    return value;
}

/*
 * Set edition.
 * Original address: 0003:09CE.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

void far _loadds set_edition(int far *p)
{
    if (*user_flags & 1)
    {
        regdemo = 0;
        regedition = *p;
        *user_flags |= 2;
    }
}

/*
 * Strip prompt suffix.
 * Original address: 0003:09FC.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

char far _loadds strip_prompt_suffix(char far *start)
{
    char far *p;
    char c;
    register char result = 0;
    if (prfptr > start)
    {
        p = prfptr - 1;
        if (!isspace(c = *p) && *p != ':' && *p != 8)
        {
            result = c;
            *p = 0;
        }
    }
    return result;
}

/*
 * Rndint.
 * Original address: 0003:0A6A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

int far _loadds rndint(int low, int high)
{
    return rndlong((long)low, (long)high);
}

/*
 * Rndlong.
 * Original address: 0003:0A8A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

long far _loadds rndlong(long low, long high)
{
    return rndnext(high - low) + low;
}

/*
 * Rndnext.
 * Original address: 0003:0AB2.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

long far _loadds rndnext(long n)
{
    register int i;
    unsigned long v;
    if (!rng_seeded || n < 0L)
    {
        rng_seeded = 1;
        rng_state[0] = (0x659f1bb3L ^ ((long)now())) + 1;
        for (i = 1; i < 55; i++)
            rng_state[i] = (rotr32(rng_state[i - 1], 1) ^ rng_state[0]) + 1;
        n = n < 0L ? -n : n;
    }
    v = (rng_state[rng_index] ^ rotr32(rng_state[(rng_index + 29) % 55], 1)) + 1;
    rng_state[rng_index] = v;
    rng_index = (rng_index + 1) % 55;
    return v % (n + 1);
}

/*
 * Rotr32.
 * Original address: 0003:0BE4.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

unsigned long far _loadds rotr32(unsigned long value, int count)
{
    register int i;
    int bit;
    i = 0;
    if (i < count)
        do
        {
            bit = value & 1;
            value >>= 1;
            if (bit)
                value |= 0x80000000UL;
            i++;
        } while (i < count);
    return value;
}

/*
 * Rotl32.
 * Original address: 0003:0C2D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

unsigned long far _loadds rotl32(unsigned long value, int count)
{
    register int i;
    int bit;
    i = 0;
    if (i < count)
        do
        {
            bit = (value & 0x80000000UL) ? 1 : 0;
            value <<= 1;
            if (bit)
                value |= 1UL;
            i++;
        } while (i < count);
    return value;
}

/*
 * Keep the vendor's 32-bit carry mask on a 16-bit value (sic).
 * Original address: 0003:0C82.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

unsigned far _loadds rotr16(unsigned value, int count)
{
    int i;
    int bit;
    i = 0;
    if (i < count)
        do
        {
            bit = value & 1;
            value >>= 1;
            if (bit)
                value |= 0x8000;
            i++;
        } while (i < count);
    return value;
}

/*
 * Test the vendor's bit-31 carry mask before shifting a 16-bit value (sic).
 * Original address: 0003:0CB6.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

unsigned far _loadds rotl16(unsigned value, int count)
{
    int i;
    int bit;
    i = 0;
    if (i < count)
        do
        {
            bit = (value & 0x8000) ? 1 : 0;
            value <<= 1;
            if (bit)
                value |= 1;
            i++;
        } while (i < count);
    return value;
}

/*
 * Keep the vendor's 32-bit carry mask on an 8-bit value (sic).
 * Original address: 0003:0CF1.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

unsigned char far _loadds rotr8(unsigned char value, int count)
{
    int i;
    int bit;
    i = 0;
    if (i < count)
        do
        {
            bit = value & 1;
            value >>= 1;
            if (bit)
                value |= 0x8000;
            i++;
        } while (i < count);
    return value;
}

/*
 * Keep the vendor's truncated carry mask on an 8-bit value (sic).
 * Original address: 0003:0D26.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

unsigned char far _loadds rotl8(unsigned char value, int count)
{
    int i;
    int bit;
    i = 0;
    if (i < count)
        do
        {
            bit = (value & (unsigned char)0x8000) ? 1 : 0;
            value <<= 1;
            if (bit)
                value |= 1;
            i++;
        } while (i < count);
    return value;
}

/*
 * Signed text.
 * Original address: 0003:0D60.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

char far *far _loadds signed_text(int n)
{
    return n > 0 ? spr2((*(library_state__text *)&library_state) + 0x3a1, n, (*(library_state__text *)&library_state) + 0x3a5) : (*(library_state__text *)&library_state) + 0x355;
}

/*
 * Unsigned text.
 * Original address: 0003:0D8B.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

char far *far _loadds unsigned_text(register unsigned n)
{
    char far *p;
    char far *result;
    p = result = spr2((*(library_state__text *)&library_state) + 0x3a1, n > 2048 ? 2048 : n, (*(library_state__text *)&library_state) + 0x355);
    while (n-- > 0)
    {
        *p = 0;
        ++p;
    }
    return result;
}

/*
 * Prf text.
 * Original address: 0003:0DE0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

void far _loadds prf_text(char far *format, ...)
{
    va_list args;
    va_start(args, format);
    vprf(format, args);
}

/*
 * Prf message.
 * Original address: 0003:0E0A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

void far _loadds prf_message(int msg, ...)
{
    va_list args;
    va_start(args, msg);
    vprfmsg(msg, args);
}

/*
 * Vprf.
 * Original address: 0003:0E31.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

void far _loadds vprf(char far *format, va_list args)
{
    (*(regguard__text *)regguard)();
    vsprintf(prfptr, format, args);
    prfptr += strlen(prfptr);
}

/*
 * Vprfmsg.
 * Original address: 0003:0E86.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

void far _loadds vprfmsg(int msg, va_list args)
{
    vprf(getmsg(msg), args);
}

/*
 * Format text into the library's rotating buffer.
 * Original address: 0003:0EAA.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

char far *far _loadds spr2(char far *format, ...)
{
    char far *result;
    va_list args;
    va_start(args, format);
    result = vspr2(format, args);
    return result;
}

/*
 * Format an argument list into the next rotating buffer.
 * Original address: 0003:0EE0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

#pragma option -O1

char far *far _loadds vspr2(char far *format, va_list args)
{
    char far *result;
    int size;
    (*(regguard__text *)regguard)();
    if (!ring)
    {
        ring = alcmem(4096);
        ringcur = ring;
        ringused = 0;
    }
    result = ringcur;
    size = 1 + vsprintf(ringcur, format, args);
    ringused += size;
    if (ringused > 2048)
    {
        ringcur = ring;
        ringused = 0;
    }
    else
        ringcur += size;
    return result;
}

/*
 * Pad text.
 * Original address: 0003:0F77.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

char far *far _loadds pad_text(unsigned width, char far *text)
{
    return *text ? spr2((*(library_state__text *)&library_state) + 0x3a7, (width - strlen(text)) / 2, (*(library_state__text *)&library_state) + 0x3a5, text) : (*(library_state__text *)&library_state) + 0x355;
}

/*
 * Msgreprompt.
 * Original address: 0003:0FBE.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O2 -G-

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

#pragma option -O1

#pragma option -Od -O -G-

void far _loadds msgreprompt(int msg, ...)
{
    va_list args;
    va_start(args, msg);
    vprfmsg(msg, args);
    cncall();
    (*(enter_state__text *)enter_state)(usrptr->substt);
}

/* macros of part10[TSC_C=1,__BORLANDC__=1040] */
#define usaptr usaptr

#define user ((user__library)user)

#define module ((module__library)module)

#define prfbuf prfbuf

#define nxtcmd nxtcmd

#define usrnum usrnum

#define outbsz outbsz

#define bturno bturno

#define WORD(o) (*(int near *)(library_state+(o)))

#define PTR(o,t) (*(t far * near *)(library_state+(o)))

#define TEXT(o) ((char far *)(library_state+(o)))

#define flags_ptr PTR(0x13,int)

#define enabled WORD(0x0f)

#define inhibited WORD(0x11)

#define choices edition_choices

#define message_file PTR(0x11d,FILE)

#define database_file PTR(0x12c,FILE)

#define token_buffer ((char near *)(library_state+0x130))

#define user_buffer ((char near *)(library_state+0x230))

#define word_buffer ((char near *)(library_state+0x24e))

/*
 * Fatalmsg.
 * Original address: 0003:0FFD.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds fatalmsg(char far *format, ...)
{
    va_list args;
    clrprf();
    prf(TEXT(0x3ad), module[casstt]);
    va_start(args, format);
    (*(vprf__library *)vprf)(format, args);
    (*(catastro__library *)catastro)(prfbuf);
}

/*
 * Ansirstrxf.
 * Original address: 0003:106D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds ansirstrxf(void)
{
    int saved;
    regguard();
    saved = usaptr->ansi;
    usaptr->ansi = 2;
    rstrxf();
    usaptr->ansi = saved;
}

/*
 * Regcheck.
 * Original address: 0003:10BA.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

FILE far *far _loadds regcheck(char far *name, int msg)
{
    char far *s;
    long turn;
    register int i;
    message_file = 0;
    flags_ptr = (int far *)(library_state + 0x11b);
    *flags_ptr |= 1;
    enabled = 1;
    inhibited = 0;
    clrprf();
    if ((turn = atol(bturno)) != 0)
    {
        message_file = opnmsg((*(spr2__library *)spr2)(TEXT(0x3b2), name));
        prfmsg(msg);
        if (*(s = prfbuf) == 0)
            s = 0;
        if (s || (*(registration_adjustmen__library *)registration_adjustment)() == turn)
        {
            for (i = 0; i < 3; i++)
            {
                if ((!s && (*(registration_adjustmen__library *)registration_adjustment)() == turn) || sameas((*(digest_words_text__library *)digest_words_text)(name, choices[i], turn), s))
                {
                    (*(set_edition__library *)set_edition)(&choices[i]);
                    *flags_ptr &= ~1;
                    break;
                }
            }
        }
    }
    clrprf();
    (*(rndnext__library *)rndnext)(-1L);
    return message_file;
}

/*
 * Regcheck messages.
 * Original address: 0003:11FA.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

FILE far *far _loadds regcheck_messages(char far *name, int far *msgs)
{
    char far *s;
    long turn;
    long value;
    register int i, j;
    flags_ptr = (int far *)(library_state + 0x12a);
    *flags_ptr |= 1;
    enabled = 1;
    inhibited = 0;
    clrprf();
    if ((turn = atol(bturno)) != 0)
    {
        database_file = opnmsg((*(spr2__library *)spr2)(TEXT(0x3b2), name));
        prfmsg(*msgs);
        setmem(library_state + 0x121, 9, 0);
        strncpy(TEXT(0x121), prfbuf, 8);
        if (*(s = TEXT(0x121)) == 0)
            s = 0;
        if (s || (*(registration_adjustmen__library *)registration_adjustment)() == turn)
        {
            i = 0;
            do
            {
                clrprf();
                prf(TEXT(0x39e), (*(spr2__library *)spr2)(TEXT(0x3b9), PTR(2, char)));
                prf(TEXT(0x39e), name);
                prf(TEXT(0x359), choices[i]);
                prf(TEXT(0x39e), (*(spr2__library *)spr2)(TEXT(0x3bd), turn));
                j = 0;
                while (msgs[++j])
                    prfmsg(msgs[j]);
                upper_text(prfbuf);
                value = (*(sha_first_word__library *)sha_first_word)(strlen(prfbuf), prfbuf);
                if ((!s && (*(registration_adjustmen__library *)registration_adjustment)() == turn) || sameas((*(regkey__library *)regkey)(value), s))
                {
                    (*(set_edition__library *)set_edition)(&choices[i]);
                    *flags_ptr &= ~1;
                    break;
                }
                i++;
            } while (i < 3);
        }
    }
    clrprf();
    (*(rndnext__library *)rndnext)(-1L);
    return database_file;
}

/*
 * Showopen.
 * Original address: 0003:142E.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

FILE far *far _loadds showopen(char far *name)
{
    FILE far *f;
    regguard();
    if ((f = fopen(name, TEXT(0x3c3))) != 0)
    {
        btuinj(usrnum, 240);
        cncall();
    }
    return f;
}

/*
 * Showpage.
 * Original address: 0003:147C.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

int far _loadds showpage(FILE far * far * f)
{
    int n;
    char buf[256];
    register int space;
    if ((space = btuoba(usrnum)) == outbsz - 1)
    {
        if ((space = min(space, 1024)) > 256)
        {
            clrprf();
            do
            {
                if ((n = readline(buf, 256, *f)) == 0)
                    break;
                prf(buf);
                space -= n;
            } while (space > 256);
            if (*prfbuf == 0)
            {
                closefile(f);
                return 0;
            }
            xlttxv(prfbuf, outbsz);
            outprf(usrnum);
        }
    }
    btuinj(usrnum, 240);
    return 1;
}

/*
 * Closefile.
 * Original address: 0003:156F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

void far _loadds closefile(FILE far * far * f)
{
    if (*f)
    {
        fclose(*f);
        *f = 0;
    }
}

/*
 * Readline.
 * Original address: 0003:15A7.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

int far _loadds readline(char far *buf, int size, FILE far *f)
{
    int c;
    register int n;
    for (n = 0; n < size - 1;)
    {
        if ((c = fgetc(f)) == EOF)
            break;
        if (c == 13)
        {
            if ((c = fgetc(f)) != 10)
                ungetc(c, f);
            buf[n++] = 13;
            break;
        }
        else
            buf[n++] = c;
    }
    buf[n] = 0;
    return n;
}

/*
 * Regguard.
 * Original address: 0003:161F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

void far _loadds regguard(void)
{
    if (flags_ptr)
    {
        if (*flags_ptr == 1)
        {
            if (enabled && inhibited == 0)
                return;
        }
        else if (*flags_ptr == 2)
            return;
    }
    enabled = 1;
}

/*
 * Integer power.
 * Original address: 0003:165A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

long far _loadds integer_power(int base, int exponent)
{
    long result;
    register int count = exponent;
    regguard();
    result = base;
    while (--count > 0)
        result *= result;
    return result;
}

/*
 * Return the integer square root, using the original search order.
 * Original address: 0003:1696.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

int far _loadds integer_sqrt(long n)
{
    long root, square;
    regguard();
    if ((root = n) > 1)
    {
        do
        {
            root /= 2;
        } while (root * root > n);
        while (root < n)
        {
            square = root * root;
            if (square > n)
            {
                root--;
                break;
            }
            if (square == n)
                break;
            root++;
        }
    }
    return (int)root;
}

/*
 * User output enabled.
 * Original address: 0003:1758.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

int far _loadds user_output_enabled(int unum)
{
    regguard();
    return enabled && ((user[unum].flags & 8) | 0) == 0;
}

/*
 * Upper text.
 * Original address: 0003:1794.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

void far _loadds upper_text(char far *s)
{
    regguard();
    while (*s)
    {
        *s = toupper(*s);
        s++;
    }
}

/*
 * Input empty.
 * Original address: 0003:17C7.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

int far _loadds input_empty(void)
{
    return !input_initial();
}

/*
 * Input initial.
 * Original address: 0003:17DB.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

char far _loadds input_initial(void)
{
    while (isspace(*nxtcmd))
        nxtcmd++;
    return toupper(*nxtcmd);
}

/*
 * Consume command.
 * Original address: 0003:1827.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

int far _loadds consume_command(char far *s)
{
    if (input_initial() && sameas(s, nxtcmd))
    {
        cncall();
        return 1;
    }
    return 0;
}

/*
 * Consume prefix.
 * Original address: 0003:1868.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

int far _loadds consume_prefix(char far *s)
{
    if (input_initial() && sameto(s, nxtcmd))
    {
        nxtcmd += strlen(s);
        return 1;
    }
    return 0;
}

/*
 * Text before.
 * Original address: 0003:18BC.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

char far *far _loadds text_before(char far *s)
{
    char far *saved = nxtcmd;
    register int unused;
    register int n;
    /* Keep the discarded reads: BC31 register-use scoring changes otherwise (sic). */
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    if (input_initial())
    {
        n = 0;
        setmem(token_buffer, 256, 0);
        do
        {
            if (sameto(s, nxtcmd))
            {
                while (--n >= 0)
                {
                    if (!isspace(token_buffer[n]))
                        break;
                    token_buffer[n] = 0;
                }
                return token_buffer;
            }
            token_buffer[n] = *nxtcmd;
            nxtcmd++;
            token_buffer[++n] = 0;
        } while (*nxtcmd);
    }
    nxtcmd = saved;
    return 0;
}

/*
 * Accept user.
 * Original address: 0003:1994.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds accept_user(int(far *accept)(char far *), int far *number)
{
    char far *result;
    int test;
    register int len;
    register int value;
    value = 0;
    result = 0;
    if (input_initial())
    {
        for (len = 0; nxtcmd[len] && isuidc(nxtcmd[len]); len++)
            ;
        if (len > 29)
            len = 29;
        for (; len > 0; len--)
        {
            if (nxtcmd[len] == 0 || nxtcmd[len] == ' ')
            {
                stzcpy(user_buffer, nxtcmd, len + 1);
                makhdl(user_buffer);
                if ((test = accept(user_buffer)) > 0)
                {
                    nxtcmd += len;
                    value = test;
                    result = user_buffer;
                    break;
                }
            }
        }
    }
    if (number)
        *number = value;
    return result;
}

/*
 * Peek word.
 * Original address: 0003:1A89.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds peek_word(void)
{
    char far *saved = nxtcmd;
    char far *result = next_word();
    nxtcmd = saved;
    return result;
}

/*
 * Next word.
 * Original address: 0003:1AD0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

char far *far _loadds next_word(void)
{
    register int unused;
    register int n;
    /* Keep the discarded reads: BC31 register-use scoring changes otherwise (sic). */
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    (void)unused;
    n = 0;
    if (input_initial())
    {
        if (isalpha(*nxtcmd))
        {
            do
            {
                word_buffer[n] = *nxtcmd;
                nxtcmd++;
                n++;
            } while (n < 255 && isalpha(*nxtcmd));
        }
        else if (isdigit(*nxtcmd))
        {
            do
            {
                word_buffer[n] = *nxtcmd;
                nxtcmd++;
                n++;
            } while (n < 255 && isdigit(*nxtcmd));
        }
        else
        {
            word_buffer[n] = *nxtcmd;
            nxtcmd++;
            n++;
        }
    }
    word_buffer[n] = 0;
    return word_buffer;
}

/*
 * Database step.
 * Original address: 0003:1BD2.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

int far _loadds database_step(void far *record, int count, int key)
{
    register int remaining = count, keynum = key;
    if (qrybtv(0, keynum, 62))
    {
        do
        {
            gabbtv(record, absbtv(), keynum);
        } while (--remaining >= 0 && qnpbtv(56));
        return remaining < 0;
    }
    return 0;
}

/*
 * Duration text.
 * Original address: 0003:1C2F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -G-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds duration_text(unsigned long seconds)
{
    unsigned long minutes = seconds / 60UL;
    return (*(spr2__library *)spr2)(TEXT(0x3c6), minutes / 60UL, minutes % 60UL);
}

/* end of the macros of part10[TSC_C=1,__BORLANDC__=1040] */
#undef usaptr

#undef user

#undef module

#undef prfbuf

#undef nxtcmd

#undef usrnum

#undef outbsz

#undef bturno

#undef WORD

#undef PTR

#undef TEXT

#undef flags_ptr

#undef enabled

#undef inhibited

#undef choices

#undef message_file

#undef database_file

#undef token_buffer

#undef user_buffer

#undef word_buffer

/* macros of part11[PART11_SEG3=1,TSC_C=1,__BORLANDC__=1040] */
#define user_location_format ((*(library_state__users *)&library_state)+0x3d0)

#define debug_channel_format ((*(library_state__users *)&library_state)+0x3d8)

#define debug_no_channel ((*(library_state__users *)&library_state)+0x3dd)

#define debug_message_format ((*(library_state__users *)&library_state)+0x3e0)

/*
 * Find user.
 * Original address: 0003:1C7E.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma pack(1)

int far _loadds find_user(int exact, char far *name, int hidden)
{
    register int i;
    register int first;
    int count;
    count = 0;
    first = -1;
    for (i = 0; i < nterms; i++)
    {
        if (user_visible(i, hidden))
        {
            if ((*(sameas__users *)sameas)(name, othuap->userid))
                return 1;
            if (exact == 0 && (*(sameto__users *)sameto)(name, othuap->userid))
            {
                if (first < 0)
                    first = i;
                ++count;
            }
        }
    }
    if (first >= 0)
        select_other_user(first);
    return count;
}

/*
 * User visible.
 * Original address: 0003:1D1C.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma pack(1)

int far _loadds user_visible(int number, int hidden)
{
    register int n = number;
    if (n >= 0 && user[n].class > 3 && (*(isuidc__users *)isuidc)((*(uacoff__users *)uacoff)(n)->userid[0]) &&
        (hidden || !(user[n].flags & 0x4000L)))
    {
        select_other_user(n);
        return 1;
    }
    return 0;
}

/*
 * Select other user.
 * Original address: 0003:1D94.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma pack(1)

void far _loadds select_other_user(int n)
{
    othusn = n;
    othusp = &user[n];
    othuap = (*(uacoff__users *)uacoff)(othusn);
    othexp = (*(extoff__users *)extoff)(othusn);
}

/*
 * Describe the user's module or menu location.
 * Original address: 0003:1E0E.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma pack(1)

char far *far _loadds user_location(int n)
{
    char far *name;
    struct users_menu
    {
        char name[0x218]; /* +0x00 */
        char optit[1];    /* +0x218 */
    };
    typedef char layout_8_0[(offsetof(struct users_menu, name) == 0x0) ? 1 : -1];
    typedef char layout_8_1[(offsetof(struct users_menu, optit) == 0x218) ? 1 : -1];
    typedef char layout_8_size[(sizeof(struct users_menu) == 0x219) ? 1 : -1];
    struct users_menu far *m;
    name = module[user[n].state];
    if (user[n].state == 0)
    {
        m = (struct users_menu far *)(*(mnuoff__users *)mnuoff)(n);
        if (m->optit[0])
            name = m->optit;
        if (m->name[0])
            name = (*(spr2__users *)spr2)(user_location_format, name, m->name);
    }
    return name;
}

/*
 * Debug text.
 * Original address: 0003:1EBA.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma pack(1)

void far _loadds debug_text(char far *fmt, ...)
{
    char far *message;
    char far *prefix;
    va_list args;
    va_start(args, fmt);
    message = (*(vspr2__users *)vspr2)(fmt, args);
    if (usrnum >= 0 && usrnum < nterms)
        prefix = (*(spr2__users *)spr2)(debug_channel_format, channel[usrnum]);
    else
        prefix = debug_no_channel;
    (*(btuxmt__users *)btuxmt)(nterms - 1, (*(spr2__users *)spr2)(debug_message_format, prefix, message));
}
