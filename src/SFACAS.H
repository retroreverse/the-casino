#ifdef GCWINNT
/***************************************************************************
 *   SFACAS.H                                                              *
 *                                                                         *
 *   Record layouts of The Casino NT (SFACAS.DLL 1.00).  The records have  *
 *   the members of the DOS version (LOGCAS 5.10); an int takes 4 bytes    *
 *   here, a pointer is flat and members are aligned.                      *
 ***************************************************************************/
#ifndef SFACAS_H
#define SFACAS_H

#include "WGNT.H"
#include "SFACASM.H"               /* message and option numbers             */

#define MAXCRD   7                 /* most cards in one hand                 */
#define MAXHND   4                 /* most hands of one player (splits)      */
#define DECKSZ   52                /* cards in a deck                        */
#define PLRSIZ   248               /* size of a record in SFACAS.DAT         */

#define ACEHIGH(c) (card_rank(c) == 1 ? 14 : card_rank(c))

/* games, table.game */
#define G_DRAW   0                 /* Five Card Draw                         */
#define G_STUD5  1                 /* Five Card Stud                         */
#define G_STUD7  2                 /* Seven Card Stud                        */
#define G_JACKS  3                 /* Jacks or Better                        */
#define G_BLACK  4                 /* Blackjack                              */

/* phases of a round, table.phase */
#define P_CLOSED 0                 /* nothing happens until someone acts     */
#define P_PICK   1                 /* choose the dealer and the game         */
#define P_GAME   2                 /*   the game may still be changed        */
#define P_SHUFL  3                 /* shuffle for blackjack                  */
#define P_READY  4                 /* cards are ready: ask for the ante      */
#define P_RESHUF 5                 /* shuffle again in the middle of a round */
#define P_REANTE 6                 /* ante again after such a shuffle        */
#define P_ANTE   7                 /* everyone antes                         */
#define P_BJBET  8                 /* blackjack bets                         */
#define P_DEAL   9                 /* deal the cards of this round           */
#define P_BET    10                /* everyone bets                          */
#define P_DISC   11                /* everyone draws                         */
#define P_BJPLAY 12                /* blackjack hands are played             */
#define P_BJDLR  13                /* the blackjack dealer plays             */
#define P_SETTLE 14                /* pay the winners                        */

/* poker hands, hand.category */
#define H_HIGH   1
#define H_PAIR   2
#define H_TWOPR  3
#define H_THREE  4
#define H_STRT   5
#define H_FLUSH  6
#define H_FULL   7
#define H_FOUR   8
#define H_STFL   9
#define H_ROYAL  10

/* struct table, flags */
#define T_WAIT   1                 /* waiting for the player whose turn it is*/
#define T_SHUFL  2                 /* the cards were shuffled                */
#define T_OPENRS 4                 /* someone has openers (Jacks or Better)  */
#define T_ROUND  8                 /* a round is in progress                 */

/* struct hand, flags */
#define S_SEATED 1                 /* sits at the table                      */
#define S_INRND  2                 /* takes part in this round               */
#define S_ACTED  4                 /* has had his turn                       */
#define S_DOUBLE 8                 /* has doubled down                       */

/* struct player, flags */
#define V_EXIT   1                 /* leaves the module                      */
#define V_TALK   2                 /* may talk (TALKKEY)                     */
#define V_PLAY   4                 /* may play (PLAYKEY)                     */
#define V_REAL   8                 /* his chips were bought with credits     */
#define V_NOTE   16                /* gets the free-chips note next second   */
#define V_PROMPT 32                /* needs a new prompt                     */

/* struct player, ansi */
#define A_OFF    1                 /* no ANSI                                */
#define A_ICON   2                 /* ANSI without the IBM suit symbols      */

struct hand {                      /* a place at a table                     */
     int user;                     /* +00  channel, <0 for the house         */
     int table;                    /* +04  table number, 0 = the lounge      */
     int cur;                      /* +08  number of the hand in play        */
     int count;                    /* +0C  cards in it, <0 once it is lost   */
     int *cards;                   /* +10  its cards; <0 is face down        */
     int *sorted;                  /* +14  the same, high cards first        */
     int nhands;                   /* +18  hands held (blackjack splits)     */
     int counts[MAXHND];           /* +1C  count, bet and cards of each hand */
     long bets[MAXHND];            /* +2C                                    */
     int cardset[MAXHND][MAXCRD];  /* +3C                                    */
     int sortset[MAXHND][MAXCRD];  /* +AC                                    */
     int category;                 /* +11C what the hand is worth, H_...     */
     int high;                     /* +120   its high card                   */
     int pair;                     /* +124   rank of the pair, three or four */
     int second;                   /* +128   rank of the second pair         */
     long staked;                  /* +12C chips put in since the last deal  */
     long bet;                     /* +130 chips bet on the hand in play     */
     unsigned flags;               /* +134 S_...                             */
};

struct plrrec {                    /* a record of SFACAS.DAT                 */
     char userid[30];              /* +00  key 0                             */
     double percent;               /* +20  per cent of chips won (key 1)     */
     long won;                     /* +28                                    */
     long lost;                    /* +2C                                    */
     short ansi;                   /* +30  A_...                             */
     char spare[198];              /* +32                                    */
};

struct player {                    /* work area of a channel                 */
     struct plrrec rec;            /* +00                                    */
     struct hand hand;             /* +F8                                    */
     int next;                     /* +230 next channel at the same table    */
     long chips;                   /* +234                                   */
     int timer;                    /* +238 seconds left for his turn         */
     char prompt;                  /* +23C default answer of the last menu   */
     FILE *fp;                     /* +240 the instructions being shown      */
     unsigned flags;               /* +244 V_...                             */
};

struct dealer {                    /* an artificial player (AFPNnn options)  */
     char name[16];                /* +00                                    */
     char gender;                  /* +10  'M' or 'F'                        */
     int skill;                    /* +14  0-9                               */
};

struct action {                    /* an action word (CMNDnn messages)       */
     char name[13];                /* +00                                    */
     int self;                     /* +10  message to the player             */
     int others;                   /* +14  message to everyone else          */
};

struct table {                     /* a table; table 0 is the lounge         */
     int game;                     /* +00  G_...                             */
     int *deck;                    /* +04  cards 1-52, NDECKS decks          */
     int ndecks;                   /* +08  decks in use                      */
     int left;                     /* +0C  cards not dealt yet               */
     struct dealer *house;         /* +10  artificial player sitting here    */
     struct hand hand;             /* +14    his place                       */
     int phase;                    /* +14C P_...                             */
     int dealer;                   /* +150 channel of the dealer, -1 house   */
     int opener;                   /* +154 channel that starts the round     */
     int turn;                     /* +158 channel whose turn it is          */
     long opened;                  /* +15C the opening bet                   */
     long tocall;                  /* +160 total bet of this round           */
     long ante;                    /* +164                                   */
     long pot;                     /* +168                                   */
     long minopen;                 /* +16C what this table has seen: opening */
     long avgopen;                 /* +170   bets,                           */
     long maxopen;                 /* +174                                   */
     long minbet;                  /* +178   all bets                        */
     long avgbet;                  /* +17C                                   */
     long maxbet;                  /* +180                                   */
     long minraise;                /* +184   and raises                      */
     long avgraise;                /* +188                                   */
     long maxraise;                /* +18C                                   */
     int mood;                     /* +190 how the house bets, 0-3           */
     int round;                    /* +194 betting rounds so far             */
     int raises;                   /* +198 raises in this one                */
     int hurry;                    /* +19C grows until the dealer goes on    */
     int first;                    /* +1A0 first channel at the table        */
     unsigned flags;               /* +1A4 T_...                             */
};

struct command {                   /* a word of the game                     */
     char *name;
     int (*rou)(void);
};

struct helpitem {                  /* a help topic                           */
     char *name;
     int msg;
};

#endif
#else
/***************************************************************************
 *   SFACAS.H                                                              *
 *                                                                         *
 *   Record layouts of The Casino for Worldgroup 3 DOS (SFACAS.DLL).  An   *
 *   int takes 2 bytes, a pointer is far and members are not aligned.      *
 ***************************************************************************/
#ifndef SFACAS_H
#define SFACAS_H

#include "SFACASM.H"               /* message and option numbers             */

#define MAXCRD   7                 /* most cards in one hand                 */
#define MAXHND   4                 /* most hands of one player (splits)      */
#define DECKSZ   52                /* cards in a deck                        */
#define PLRSIZ   252               /* size of a record in SFACAS.DAT         */

#define LABS(n) ((n) < 0 ? -(n) : (n))
#define ACEHIGH(c) (card_rank(c) == 1 ? 14 : card_rank(c))

/* games, table.game */
#define G_DRAW   0                 /* Five Card Draw                         */
#define G_STUD5  1                 /* Five Card Stud                         */
#define G_STUD7  2                 /* Seven Card Stud                        */
#define G_JACKS  3                 /* Jacks or Better                        */
#define G_BLACK  4                 /* Blackjack                              */

/* phases of a round, table.phase */
#define P_CLOSED 0                 /* nothing happens until someone acts     */
#define P_PICK   1                 /* choose the dealer and the game         */
#define P_GAME   2                 /*   the game may still be changed        */
#define P_SHUFL  3                 /* shuffle for blackjack                  */
#define P_READY  4                 /* cards are ready: ask for the ante      */
#define P_RESHUF 5                 /* shuffle again in the middle of a round */
#define P_REANTE 6                 /* ante again after such a shuffle        */
#define P_ANTE   7                 /* everyone antes                         */
#define P_BJBET  8                 /* blackjack bets                         */
#define P_DEAL   9                 /* deal the cards of this round           */
#define P_BET    10                /* everyone bets                          */
#define P_DISC   11                /* everyone draws                         */
#define P_BJPLAY 12                /* blackjack hands are played             */
#define P_BJDLR  13                /* the blackjack dealer plays             */
#define P_SETTLE 14                /* pay the winners                        */

/* poker hands, hand.category */
#define H_HIGH   1
#define H_PAIR   2
#define H_TWOPR  3
#define H_THREE  4
#define H_STRT   5
#define H_FLUSH  6
#define H_FULL   7
#define H_FOUR   8
#define H_STFL   9
#define H_ROYAL  10

/* struct table, flags */
#define T_WAIT   1                 /* waiting for the player whose turn it is*/
#define T_SHUFL  2                 /* the cards were shuffled                */
#define T_OPENRS 4                 /* someone has openers (Jacks or Better)  */
#define T_ROUND  8                 /* a round is in progress                 */

/* struct hand, flags */
#define S_SEATED 1                 /* sits at the table                      */
#define S_INRND  2                 /* takes part in this round               */
#define S_ACTED  4                 /* has had his turn                       */
#define S_DOUBLE 8                 /* has doubled down                       */

/* struct player, flags */
#define V_EXIT   1                 /* leaves the module                      */
#define V_TALK   2                 /* may talk (TALKKEY)                     */
#define V_PLAY   4                 /* may play (PLAYKEY)                     */
#define V_REAL   8                 /* his chips were bought with credits     */
#define V_NOTE   16                /* gets the free-chips note next second   */
#define V_PROMPT 32                /* needs a new prompt                     */

/* struct player, ansi */
#define A_OFF    1                 /* no ANSI                                */
#define A_ICON   2                 /* ANSI without the IBM suit symbols      */

struct hand {                      /* a place at a table                     */
     int user;                     /*  channel, <0 for the house             */
     int table;                    /*  table number, 0 = the lounge          */
     int cur;                      /*  number of the hand in play            */
     int count;                    /*  cards in it, <0 once it is lost       */
     int *cards;                   /*  its cards; <0 is face down            */
     int *sorted;                  /*  the same, high cards first            */
     int nhands;                   /*  hands held (blackjack splits)         */
     int counts[MAXHND];           /*  count, bet and cards of each hand     */
     long bets[MAXHND];            /*                                        */
     int cardset[MAXHND][MAXCRD];  /*                                        */
     int sortset[MAXHND][MAXCRD];  /*                                        */
     int category;                 /* what the hand is worth, H_...          */
     int high;                     /*   its high card                        */
     int pair;                     /*   rank of the pair, three or four      */
     int second;                   /*   rank of the second pair              */
     long staked;                  /* chips put in since the last deal       */
     long bet;                     /* chips bet on the hand in play          */
     unsigned flags;               /* S_...                                  */
};

struct plrrec {                    /* a record of SFACAS.DAT                 */
     char userid[30];              /*  key 0                                 */
     double percent;               /*  per cent of chips won (key 1)         */
     long won;                     /*                                        */
     long lost;                    /*                                        */
     short ansi;                   /*  A_...                                 */
     char spare[204];              /*                                        */
};

struct player {                    /* work area of a channel                 */
     struct plrrec rec;            /*                                        */
     struct hand hand;             /*                                        */
     int next;                     /* next channel at the same table         */
     long chips;                   /*                                        */
     int timer;                    /* seconds left for his turn              */
     char prompt;                  /* default answer of the last menu        */
     FILE *fp;                     /* the instructions being shown           */
     unsigned flags;               /* V_...                                  */
};

struct dealer {                    /* an artificial player (AFPNnn options)  */
     char name[16];                /*                                        */
     char gender;                  /*  'M' or 'F'                            */
     int skill;                    /*  0-9                                   */
};

struct action {                    /* an action word (CMNDnn messages)       */
     char name[13];                /*                                        */
     int self;                     /*  message to the player                 */
     int others;                   /*  message to everyone else              */
};

struct table {                     /* a table; table 0 is the lounge         */
     int game;                     /*  G_...                                 */
     int *deck;                    /*  cards 1-52, NDECKS decks              */
     int ndecks;                   /*  decks in use                          */
     int left;                     /*  cards not dealt yet                   */
     struct dealer *house;         /*  artificial player sitting here        */
     struct hand hand;             /*    his place                           */
     int phase;                    /* P_...                                  */
     int dealer;                   /* channel of the dealer, -1 house        */
     int opener;                   /* channel that starts the round          */
     int turn;                     /* channel whose turn it is               */
     long opened;                  /* the opening bet                        */
     long tocall;                  /* total bet of this round                */
     long ante;                    /*                                        */
     long pot;                     /*                                        */
     long minopen;                 /* what this table has seen: opening      */
     long avgopen;                 /*   bets,                                */
     long maxopen;                 /*                                        */
     long minbet;                  /*   all bets                             */
     long avgbet;                  /*                                        */
     long maxbet;                  /*                                        */
     long minraise;                /*   and raises                           */
     long avgraise;                /*                                        */
     long maxraise;                /*                                        */
     int mood;                     /* how the house bets, 0-3                */
     int round;                    /* betting rounds so far                  */
     int raises;                   /* raises in this one                     */
     int hurry;                    /* grows until the dealer goes on         */
     int first;                    /* first channel at the table             */
     unsigned flags;               /* T_...                                  */
};

struct command {                   /* a word of the game                     */
     char *name;
     int (*rou)(void);
};

struct helpitem {                  /* a help topic                           */
     char *name;
     int msg;
};

#endif
#endif
