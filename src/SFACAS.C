#ifdef GCWINNT
/***************************************************************************
 *   SFACAS.C                                                              *
 *                                                                         *
 *   The Casino for Worldgroup NT, version 1.00 (Soft Arts Ltd.):  poker   *
 *   and blackjack tables for the users on line, with artificial players.  *
 ***************************************************************************/
#else
/***************************************************************************
 *   SFACAS.C                                                              *
 *                                                                         *
 *   The Casino for Worldgroup 3 DOS (Soft Arts Ltd.):  poker and          *
 *   blackjack tables for the users on line, with artificial players.      *
 ***************************************************************************/
#endif

#ifndef GCWINNT
#include "gcomm.h"
#include "majorbbs.h"
#endif
#include "SFACAS.H"
#include "SFALIB.H"

/*--- functions, in the order of the source -------------------------------*/

void check_serial(void);
void select_user(int chan);
void load_actions(void);
void load_dealers(void);
int cas_sttrou(void);
void enter_state(int state);
void menu_command(void);
void enter_casino(void);
void leave_casino(void);
void leave_table(void);
void unlink_user(void);
void go_to_table(int number);
int sit_down(void);
void show_top_players(void);
void update_percentage(void);
void game_command(void);
void send_prompts(void);
int in_casino(int chan);
int may_talk(int tell);
int do_action(void);
char *possessive(int chan);
int do_command(void);
int cmd_help(void);
int cmd_ansi(void);
int cmd_ante(void);
int cmd_buy(void);
int cmd_call(void);
int cmd_cards(void);
void show_everyone(void);
int show_all_hands(int chan);
int cmd_chips(void);
int cmd_credits(void);
int cmd_exit(void);
int cmd_fold(void);
void fold_hand(int msg);
int cmd_game(void);
int cmd_pass(void);
int cmd_players(void);
int cmd_pot(void);
int cmd_shuffle(void);
int cmd_sit(void);
int cmd_status(void);
int cmd_table(void);
int cmd_time(void);
int play_turn(void);
int bet_command(void);
int bet_ok(long amount);
int over_limit(long amount);
long bet_limit(void);
void copy_cards(struct hand *h);
int discard_command(void);
int may_surrender(void);
int may_double(void);
int may_split(void);
int blackjack_command(void);
void next_hand(void);
int first_word_is(char *word);
void take_hit(void);
int in_round(void);
int first_active(int chan);
int last_active(int chan);
int next_active(int chan);
int next_user(int chan);
int is_seated(int chan);
int is_playing(int chan);
int card_rank(int card);
int card_suit(int card);
void change_game(int game);
void shuffle_deck(void);
void cut_deck(void);
void count_deck(void);
void clear_all_hands(void);
void clear_hand(struct hand *h);
void pick_hand(struct hand *h,int number);
int free_table(int number);
int house_is_down(void);
char *player_name(int chan);
char *dealer_name(int chan);
int is_hidden(int chan);
int seat_house(void);
void new_deck(void);
int draw_card(int facedn);
void reset_hand(struct hand *h);
void show_room(void);
char *whereabouts(int chan);
int count_players(int which,int house,int hidden);
void list_separator(int n,int count);
void cash_in(void);
void log_exchange(int sold,long chips);
void audit_house(void);
void audit_line(char *text);
void house_bets(int opening);
long house_amount(void);
int house_picks_game(void);
void set_ante(void);
long average_chips(void);
void open_bet(long amount);
void raise_bet(long amount);
void place_bet(long amount);
void give_chips(int chan,long amount);
void house_loses(long amount);
void next_bj_bet(void);
int cards_down(struct hand *h);
void turn_up(struct hand *h);
int hands_left(int all);
void next_bj_play(void);
void dealer_plays(void);
char *points_text(struct hand *h);
int bj_points(struct hand *h,int all,int low);
int next_to_act(void);
void next_ante(void);
void next_bet(void);
int may_bet(void);
void next_discard(void);
void house_discards(void);
int is_blackjack(struct hand *h);
void deal_blackjack(void);
void deal_round(void);
void deal_cards(int down,int up);
int last_round(void);
void settle_round(void);
void end_round(void);
void check_house(void);
void check_ppvsap(void);
void dismiss_house(void);
int house_may_play(int nreal,int game);
void pass_deal(void);
void new_dealer(int chan);
int best_hand(int all);
int better_cards(int chan,int other,int all);
void show_hand_to_table(struct hand *h,int big);
void show_cards_to_table(struct hand *h,int big);
int show_own_hand(void);
int show_hand(struct hand *h,int chan,int big);
void tell_hand(struct hand *h,int own,char *shown);
void draw_hand(struct hand *h,int chan,int own,int big);
void draw_big(struct hand *h,int chan,int own);
void draw_big_line(int line,int count,int down,int own);
void draw_small(struct hand *h,int chan,int own);
void pick_symbols(int chan);
char *rank_symbol(int pos);
char *suit_symbol(int pos);
char *hand_text(struct hand *h);
char *a_rank(int rank);
char *ranks_text(int rank);
char *card_text(int card);
void sort_cards(int n,int *cards);
void rank_hand(struct hand *h,int all);
int longest_run(int n,int *cards,int *high,int suit);
int holds_card(int n,int *cards,int rank,int suit);
int most_of_suit(int n,int *cards,int *suit);
void start_turn(void);
void ask_turn(void);
void ask_blackjack(void);
void set_phase(int phase);
void start_phase(int newdeal);
void end_turn(int chan);
char *chips_text(long chips);
void tell_user(int msg,...);
void tell_others(int msg,...);
void tell_table(int msg,...);
void send_to(int chan);
void send_table(int chan,int other);
int is_number(char *s);
void drop_broke(void);
void start_round(void);
void tick_every_second(void);
void clear_table(int msg);
void reset_table(void);
int deck_is_low(void);
void run_tables(void);
int count_casino(void);
int is_dealer(int chan);
int in_lounge(void);
int is_turn(int chan);
struct player *plroff(int chan);
struct hand *handoff(int chan);
char *txv_blackjack(void);
char *txv_highest(void);
void cas_stsrou(void);
void cas_mcurou(void);
void cas_huprou(void);
void cas_finrou(void);
#ifdef GCWINNT
void init__sfacas(void);
#else
void EXPORT init__sfacas(void);
#endif

/*--- the module's data ---------------------------------------------------*/

char version[]="1.00";
char mdfname[]="SFACAS.MDF";
struct module casmod={
     "",NULL,cas_sttrou,cas_stsrou,NULL,NULL,cas_huprou,cas_mcurou,NULL,
     cas_finrou
};
char *gamenames[]={
     "Five Card Draw","Five Card Stud","Seven Card Stud","Jacks or Better",
     "Blackjack"
};
char *ranknames[]={
     "","ace","deuce","three","four","five","six","seven","eight","nine",
     "ten","jack","queen","king","ace"
};
char *suitnames[]={"hearts","clubs","diamonds","spades"};
long serial=0;
#ifdef GCWINNT
short regmsgs[]={ACTCOD,0};
#else
int regmsgs[]={ACTCOD,0};
#endif

char *hostname;
#ifdef GCWINNT
short casstt;
#else
int casstt;
#endif
int useansi;                       /* this user's terminal shows ANSI        */
int useibm;                        /*   and the IBM suit symbols             */
int shown[MAXCRD];                 /* the hand being drawn                   */
char *surstg;                      /* SCHSTG                                 */
char *ptsblj;                      /* SCRBLJ                                 */
char *ptspts;                      /* SCRPTS                                 */
char *ptshnd;                      /* WHWRKW                                 */
char *pmtcmd;
char *pmtinp;
int surchg;
int numfch;
int hsepct;
int gbldbt;
int cstpch;
int artpfr;
int ppvsap;
int frcafp;
int numtbl;
int bljtbl;
int ndecks;
int maxppt;
int maxabt;
int betfct;
int ulbrpg;
int raslmt;
#ifdef GCWINNT
int rsptim;
#else
int rspsec;
#endif
int aprspt;
int logxch;
int logwls;
int ndealers;
int nactions;
int category;
int highcard;
int paircard;
int seccard;
long houselost;
long maxlos;
#ifdef GCWINNT
int exclbj;
#else
long exclbj;
#endif
struct action *actions;
struct plrrec *toprec;
struct table *tables;
struct table *tbl;
struct dealer *dealers;
struct player *plr;
struct player *othplr;
struct hand *hnd;
struct hand *othhnd;
HMCVFILE casmb;
DFAFILE *casbb;

#ifndef GCWINNT
extern int WGSEXP errcod;         /* exit code of the server                */

#endif
/***************************************************************************
 *   Start-up and options                                                  *
 ***************************************************************************/

#ifdef GCWINNT
void                               /* the module's entry point               */
#else
void EXPORT                        /* the module's entry point               */
#endif
init__sfacas(void)
{
     int i;

#ifdef GCWINNT
     hostname="WG3NT";
#else
     hostname="WG3D";
#endif
     vertxt=version;
     casmb=regcheck("SFACAS",regmsgs,0);
     stzcpy(casmod.descrp,gmdnam(mdfname),25);
     casstt=register_module(&casmod);
     serial=atol(bturno);
     register_textvar("SFACAS_BJT",txv_blackjack);
     register_textvar("SFACAS_HTN",txv_highest);
     surchg=numopt(SURCHG,-32767,32767);
     surstg=stgopt(SCHSTG);
     hsepct=numopt(HSEPCT,0,100);
     gbldbt=ynopt(GBLDBT);
     cstpch=numopt(CSTPCH,0,32767);
     if (regdemo) {
          cstpch=0;
     }
     numfch=numopt(NUMFCH,0,32767);
     houselost=0;
     maxlos=lngopt(MAXLOS,0L,1000000L);
     exclbj=ynopt(EXCLBJ);
     artpfr=ynopt(ARTPFR);
     ppvsap=ynopt(PPVSAP);
     frcafp=ynopt(FRCAFP);
     if (regdemo) {
          frcafp=1;
     }
     numtbl=numopt(NUMTBL,1,99)+1;
     bljtbl=numopt(BLJTBL,1,99);
     ndecks=numopt(NDECKS,1,8);
     maxppt=numopt(MAXPPT,1,6);
     if (regdemo) {
          maxppt=2;
     }
     maxabt=numopt(MAXABT,0,32767);
     betfct=numopt(BETFCT,0,32767);
     ulbrpg=ynopt(ULBRPG);
     raslmt=numopt(RASLMT,0,32767);
#ifdef GCWINNT
     rsptim=numopt(RSPTIM,0,32767);
#else
     rspsec=numopt(RSPTIM,0,32767);
#endif
     aprspt=numopt(APRSPT,1,32767);
     pmtcmd=stgopt(PMTCMD);
     pmtinp=stgopt(PMTINP);
     logxch=ynopt(LOGXCH);
     logwls=ynopt(LOGWLS);
     ptsblj=stgopt(SCRBLJ);
     ptspts=stgopt(SCRPTS);
     ptshnd=stgopt(WHWRKW);
     load_actions();
     load_dealers();
     tables=(struct table *)alczer(numtbl*sizeof(struct table));
     for (i=0 ; i < numtbl ; i++) {
          tbl=tables+i;
          tbl->deck=(int *)alczer(ndecks*DECKSZ*sizeof(int));
          reset_table();
     }
     toprec=(struct plrrec *)alcmem(PLRSIZ);
     casbb=dfaOpen("SFACAS.DAT",PLRSIZ,NULL);
     dclvda(sizeof(struct player));
     rtkick(1,tick_every_second);
     rtkick(aprspt,run_tables);
     rtkick(600,check_serial);
     show_product_line(casmod.descrp);
}

void                               /* every 10 minutes: is this still the BBS*/
check_serial(void)                 /*   the program was registered for?      */
{
#ifdef GCWINNT
     short key=20;
#else
     int key=20;
#endif

     if (!regdemo && atol(bturno) != serial) {
          dfaSetBlk(casbb);
#ifdef GCWINNT
          if (dfaQuery(&key,20,55)) {
#else
          if (dfaQueryEQ(&key,20)) {
#endif
          }
     }
     rtkick(600,check_serial);
}

void
select_user(                       /* make a channel the current one         */
int chan)                          /*   <0 for the artificial player         */
{
     if (chan < 0) {
          usrnum=chan;
          plr=NULL;
          hnd=&tbl->hand;
     }
     else {
          curusr(chan);
          plr=(struct player *)vdaptr;
          hnd=&plr->hand;
          tbl=tables+hnd->table;
     }
}

void
load_actions(void)                 /* read the action words from the .MCV    */
{
#ifdef GCWINNT
     int msg,i;
#endif
     char *text;
#ifndef GCWINNT
     int i,msg;
#endif

     nactions=0;
     for (msg=CMND01 ; strlen(getMsgBlk(msg)) ; msg+=3) {
          nactions++;
     }
     actions=(struct action *)alczer(nactions*sizeof(struct action));
     for (i=0,msg=CMND01 ; i < nactions ; i++,msg+=3) {
          if (strlen(text=getMsgBlk(msg))) {
               stzcpy(actions[i].name,text,13);
               actions[i].self=msg+1;
               actions[i].others=msg+2;
          }
     }
}

void
load_dealers(void)                 /* read the artificial players            */
{
#ifdef GCWINNT
     int msg,i;
#endif
     char *text;
#ifndef GCWINNT
     int i,msg;
#endif

     ndealers=0;
     for (msg=AFPN01 ; strlen(getMsgBlk(msg)) ; msg+=3) {
          ndealers++;
     }
     dealers=(struct dealer *)alcmem(ndealers*sizeof(struct dealer));
     for (i=0,msg=AFPN01 ; i < ndealers ; i++,msg+=3) {
          if (strlen(text=getMsgBlk(msg))) {
               stzcpy(dealers[i].name,text,16);
               dealers[i].gender=chropt(msg+1);
               dealers[i].skill=numopt(msg+2,0,9);
          }
     }
}

/***************************************************************************
 *   The menu, and entering and leaving the casino                         *
 ***************************************************************************/

int
cas_sttrou(void)                   /* a line of input, or an injected message*/
{
     setmbk(casmb);
     select_user(usrnum);
     if (usrptr->flags&OPCHAT) {
          cas_huprou();
          return(0);
     }
#ifdef GCWINNT
     if (usrptr->flags&WSYMSG) {
          if (usrptr->flags&INJOIP) {
#else
     if (usrptr->flags&INJOIP) {
          if (usrptr->flags&ABOIP) {
#endif
               switch (usrptr->substt) {
               case RDFILE:
                    closefile(&plr->fp);
                    enter_state(CASPMT);
                    break;
               default:
                    enter_state(usrptr->substt);
#ifdef GCWINNT
                    break;
#endif
               }
          }
          else {
               enter_state(usrptr->substt);
          }
     }
     else {
          switch (usrptr->substt) {
          case RDFILE:
               btuclo(usrnum);
               closefile(&plr->fp);
               enter_state(CASPMT);
               break;
          case INGAME:
               game_command();
               break;
          default:
               do {
                    bgncnc();
                    if (margc == 0) {
                         switch (usrptr->substt) {
                         default:
                              if (plr->prompt) {
                                   input[0]=plr->prompt;
                                   input[1]='\0';
                                   margv[0]=input;
                                   margn[0]=input+1;
                                   margc=1;
                                   inplen=1;
                                   bgncnc();
                              }
                              else {
                                   enter_state(usrptr->substt);
                              }
#ifdef GCWINNT
                              break;
#endif
                         }
                    }
                    else if (sameto("?",nxtcmd)) {
                         switch (usrptr->substt) {
                         case CASPMT:
                              enter_state(CASMNU1);
                              break;
                         default:
                              enter_state(usrptr->substt);
#ifdef GCWINNT
                              break;
#endif
                         }
                         cncall();
                    }
                    else if (sameas("x",nxtcmd)) {
                         switch (usrptr->substt) {
                         case CASPMT:
                              prfmsg(EXICAS);
                              plr->flags|=V_EXIT;
                              break;
                         default:
                              enter_state(CASPMT);
#ifdef GCWINNT
                              break;
#endif
                         }
                         cncall();
                    }
                    else {
                         switch (usrptr->substt) {
                         case 0:
                              cncchr();
                              if (hasmkey(TALKKEY)) {
                                   plr->flags|=V_TALK;
                              }
                              if (hasmkey(PLAYKEY)) {
                                   plr->flags|=V_PLAY;
                              }
                              enter_state(CASMNU1);
                              break;
                         case CASPMT:
                              menu_command();
                              break;
                         default:
                              fatalmsg("Sub-state Error");
#ifdef GCWINNT
                              break;
#endif
                         }
                    }
               } while (!endcnc());
#ifdef GCWINNT
               break;
#endif
          }
     }
     prf("");
     send_to(usrnum);
     send_prompts();
     return(!(plr->flags&V_EXIT));
}

void
enter_state(                       /* show a menu or prompt                  */
int state)
{
     char *start,*last;

     start=prfptr;
     switch (state) {
     case CASMNU1:
          prfmsg(state,reglabel(),((today()>>9)&127)+1980,
                 surchg ? surstg : "");
          state=CASPMT;
          break;
     default:
          prfmsg(state);
          break;
     }
     usrptr->substt=state;
     plr->prompt='\0';
     if (prfptr > start) {
          last=prfptr-1;
          if (!isspace(*last) && *last != ':' && *last != '\b') {
               plr->prompt=*last;
               *last='\0';
          }
     }
}

void
menu_command(void)                 /* a choice from the main menu            */
{
     int c;

     switch (c=cncchr()) {
     case 'I':
          if ((plr->fp=showopen("SFACAS.INS")) == NULL) {
               msgreprompt(INSFNF);
          }
          else {
               enter_state(RDFILE);
          }
          break;
     case 'T':
          show_top_players();
          break;
     case 'P':
#ifdef GCWINNT
          setbtv(casbb);
          if (!obtbtv(plr,usaptr,0,5)) {
#else
          dfaSetBlk(casbb);
          if (!dfaAcqEQ(plr,usaptr,0)) {
#endif
               setmem(plr,PLRSIZ,0);
               movmem(usaptr,plr,30);
               if (!(usaptr->ansifl&ANSON)) {
                    plr->rec.ansi|=A_OFF+A_ICON;
               }
#ifdef GCWINNT
               insbtv(plr);
#else
               dfaInsert(plr);
#endif
          }
          enter_casino();
          break;
     default:
          msgreprompt(*nxtcmd == '\0' ? BADSEL : BADCMD,c);
          break;
     }
}

void
enter_casino(void)
{
     if (regedition > 0 && count_casino() >= regedition) {
          prfmsg(PLRLIM);
          enter_state(CASPMT);
     }
     else {
          usrptr->substt=INGAME;
          if ((plr->rec.ansi&A_OFF) && (usaptr->ansifl&ANSON)) {
               btucmd(usrnum,"]");
          }
          ansirstrxf();
          if (plr->flags&V_PLAY) {
               if (surchg) {
                    usrptr->crdrat+=surchg;
                    prfmsg(SCNOTE,surchg);
               }
               plr->chips=numfch;
               plr->flags|=V_NOTE;
               tell_user(HELLO,usaptr);
          }
          else {
               tell_user(HLONKY,usaptr);
          }
          plr->flags&=~V_REAL;
          hnd->table=-1;
          hnd->user=usrnum;
          reset_hand(hnd);
          go_to_table(0);
          cncall();
     }
}

void
leave_casino(void)
{
     if (in_lounge()) {
          tell_others(PLREXI,usaptr);
     }
     else {
          leave_table();
          tell_others(LVHURY,usaptr);
     }
     unlink_user();
     update_percentage();
#ifdef GCWINNT
     setbtv(casbb);
     if (obtbtv(NULL,plr,0,5)) {
          updbtv(plr);
#else
     dfaSetBlk(casbb);
     if (dfaAcqEQ(NULL,plr,0)) {
          dfaUpdate(plr);
#endif
     }
     stansi();
     rstrxf();
     cash_in();
     if (surchg) {
          usrptr->crdrat-=surchg;
          prfmsg(SCOVER);
     }
     enter_state(CASPMT);
}

void
leave_table(void)                  /* let the game go on without this user   */
{
     if (count_players(1,1,1) > 1) {
          if (is_turn(usrnum)) {
               end_turn(usrnum);
               switch (tbl->phase) {
               case P_BET:
               case P_DISC:
                    fold_hand(0);
                    break;
               }
               tbl->turn=next_active(usrnum);
          }
          if (tbl->opener == usrnum) {
               tbl->opener=last_active(usrnum);
          }
          if (is_dealer(usrnum)) {
               pass_deal();
          }
     }
}

void
unlink_user(void)                  /* take the user off his table's list     */
{
     int *link;

     link=&tbl->first;
     while (*link != usrnum) {
          link=&plroff(*link)->next;
     }
     *link=plr->next;
     reset_hand(hnd);
}

void
go_to_table(                       /* move to a table, or 0 = the lounge     */
int number)
{
     int old;

     if ((old=hnd->table) >= 0) {
          if (number == 0) {
               tell_others(WOVLNG,usaptr);
               tell_user(RTNLNG);
          }
          else {
               tell_others(WOVTBL,usaptr,number);
               tell_user(GOVTBL,number);
          }
          if (old > 0) {
               leave_table();
          }
          unlink_user();
     }
     reset_hand(hnd);
     hnd->table=number;
     tbl=tables+number;
     plr->next=tbl->first;
     tbl->first=usrnum;
     if (in_lounge()) {
          if (old >= 0) {
               tell_others(CTOLNG,usaptr);
          }
          else {
               tell_others(PLRENT,usaptr);
          }
     }
     else if (sit_down()) {
          tell_others(COTSAT,usaptr);
     }
     else {
          tell_others(CTOTBL,usaptr);
     }
     show_room();
}

int                                /* returns 1 if he sits now               */
sit_down(void)
{
     hnd->flags&=~S_SEATED;
#ifdef GCWINNT
     if (usrptr->flags&NOINJO) {
#else
     if (usrptr->flags&INVISB) {
#endif
          tell_user(NOSINV);
     }
     else if (plr->chips > 0) {
          if (count_players(1,1,1) < maxppt) {
               if (count_players(1,1,1) > 0) {
                    if (free_table(0) && (plr->flags&V_REAL)) {
                         tell_user(TBLISF);
                    }
                    else if (!free_table(0) && !(plr->flags&V_REAL)) {
                         tell_user(TBLISP);
                    }
                    else {
                         hnd->flags|=S_SEATED;
                         if (in_round()) {
                              tell_user(DLTINX);
                         }
                    }
               }
               else {
                    hnd->flags|=S_SEATED;
                    if (frcafp) {
                         seat_house();
                    }
                    if (hnd->table < bljtbl) {
                         tbl->game=G_DRAW;
                         tbl->dealer=usrnum;
                         tbl->opener=usrnum;
                         new_deck();
                         set_phase(P_PICK);
                    }
                    else {
                         tbl->game=G_BLACK;
                         tbl->dealer=-1;
                         tbl->opener=-1;
                         if (seat_house()) {
                              new_deck();
                              set_phase(P_PICK);
                         }
                         else {
                              tell_user(NODLRA);
                         }
                    }
               }
          }
          else {
               tell_user(NOSAVL);
          }
     }
     else {
          tell_user(SPCTTR);
     }
     if (hnd->flags&S_SEATED) {
          return(1);
     }
     return(0);
}

void
show_top_players(void)
{
     int n;

#ifdef GCWINNT
     setbtv(casbb);
#else
     dfaSetBlk(casbb);
#endif
     toprec->percent=0;
#ifdef GCWINNT
     if (!regdemo && qrybtv(&toprec->percent,1,58)) {
#else
     if (!regdemo && dfaQueryGT(&toprec->percent,1)) {
#endif
          n=0;
#ifdef GCWINNT
          qhibtv(1);
#else
          dfaQueryHI(1);
#endif
          prfmsg(TOPHDR);
          do {
#ifdef GCWINNT
               gabbtv(toprec,absbtv(),1);
#else
               dfaAbsRec(toprec,1);
#endif
               if (toprec->percent == 0) {
                    break;
               }
               prfmsg(n == 0 ? TOPPLR : TOPLIN,toprec,
                      spr2("%ld",toprec->won),spr2("%ld",toprec->lost),
                      spr2("%6.02f",toprec->percent));
#ifdef GCWINNT
          } while (qprbtv() && ++n < 10);
#else
          } while (dfaQueryPR() && ++n < 10);
#endif
     }
     else {
          msgreprompt(NOSYET);
     }
     enter_state(CASPMT);
}

void
update_percentage(void)            /* chips won, per cent of all exchanged   */
{
     double total;

     total=plr->rec.won+plr->rec.lost;
     if (total > 0) {
          plr->rec.percent=plr->rec.won/total*100.0F;
     }
     else {
          plr->rec.percent=0;
     }
}

/***************************************************************************
 *   Input in the casino                                                   *
 ***************************************************************************/

void
game_command(void)                 /* a line of input in the casino          */
{
     if (margc == 0) {
          show_room();
          if (is_turn(usrnum)) {
               ask_turn();
          }
          else if (is_dealer(usrnum) &&
                   (!in_round() || tbl->phase == P_RESHUF)) {
               if (!(tbl->flags&T_SHUFL)) {
                    tell_user(YOUDLR,usaptr);
               }
               else {
                    tell_user(ANTBEG,gamenames[tbl->game],usaptr);
               }
          }
     }
     else if (usrptr->pfnacc > 12) {
          btuinj(usrnum,1);
     }
     else if (pfnlvl > 1) {
          if (usrptr->pfnacc > 7) {
               tell_user(RAUNCH);
          }
          else {
               tell_user(PFNWRD);
          }
     }
     else if (!do_action() && !do_command() && may_talk(1)) {
          if (count_players(0,1,0) > 1) {
               rstrin();
               tell_others(FMPLYR,usaptr,input);
               tell_user(SAIDIT);
          }
          else {
               show_room();
          }
     }
}

void
send_prompts(void)                 /* prompt everyone who got a message      */
{
     int i;

     clrprf();
     for (i=0 ; i < nterms ; i++) {
          if (in_casino(i)) {
               if (othplr->flags&V_PROMPT) {
                    othplr->flags&=~V_PROMPT;
                    prf(othplr->timer > 0 ? pmtinp : pmtcmd);
                    outprf(i);
               }
          }
     }
}

int
in_casino(                         /* is this channel in the casino?         */
int chan)
{
     if (usroff(chan)->usrcls == 6 && usroff(chan)->state == casstt &&
         usroff(chan)->substt == INGAME) {
          othplr=plroff(chan);
          othhnd=handoff(chan);
          return(1);
     }
     return(0);
}

int
may_talk(
int tell)                          /* 1 = tell him why not                   */
{
     if (!(plr->flags&V_TALK)) {
          if (tell) {
               tell_user(NOTALK);
          }
          return(0);
     }
     if (is_hidden(usrnum)) {
          if (tell) {
               tell_user(UINVIS);
          }
          return(0);
     }
     return(1);
}

int
do_action(void)                    /* an action word, such as "laugh"        */
{
     int i;

     if (may_talk(0) && margc == 1) {
          for (i=0 ; i < nactions ; i++) {
               if (sameas(margv[0],actions[i].name)) {
                    tell_others(actions[i].others,usaptr,possessive(usrnum));
                    tell_user(actions[i].self);
                    return(1);
               }
          }
     }
     return(0);
}

char *
possessive(
int chan)
{
     char sex;

     if (chan < 0) {
          sex=tbl->house->gender;
     }
     else {
          sex=uacoff(chan)->sex;
     }
     return(sex == 'M' ? "his" : "her");
}

struct command commands[]={
     {"?",cmd_help},
     {"ansi",cmd_ansi},
     {"ante",cmd_ante},
     {"buy",cmd_buy},
     {"call",cmd_call},
     {"cards",cmd_cards},
     {"chips",cmd_chips},
     {"credits",cmd_credits},
     {"exit",cmd_exit},
     {"fold",cmd_fold},
     {"game",cmd_game},
     {"help",cmd_help},
     {"pass",cmd_pass},
     {"players",cmd_players},
     {"pot",cmd_pot},
     {"quit",cmd_exit},
     {"shuffle",cmd_shuffle},
     {"sit",cmd_sit},
     {"status",cmd_status},
     {"table",cmd_table},
     {"time",cmd_time},
     {"x",cmd_exit}
};
#define NCMDS (sizeof(commands)/sizeof(struct command))

int
do_command(void)                   /* a command word, with or without a "/"  */
{
     int i;

     for (i=0 ; i < NCMDS ; i++) {
          if (sameas(margv[0],commands[i].name) ||
              (margv[0][0] == '/' && margv[0][1] &&
               sameto(margv[0]+1,commands[i].name))) {
               return((*commands[i].rou)());
          }
     }
     return(play_turn());
}

struct helpitem helpitems[]={
     {"?",HLPAVL},
     {"ansi",HLPANS},
     {"betting",HLPBET},
     {"buy",HLPBUY},
     {"cards",HLPCAR},
     {"commands",HLPCOM},
     {"discard",HLPDIS},
     {"folding",HLPFOL},
     {"games",HLPGAM},
     {"general",HLPGEN},
     {"passing",HLPPAS},
     {"quitting",HLPQUI},
     {"ranks",HLPRAN},
     {"shuffle",HLPSHU},
     {"blackjack",HLPBLJ},
     {"draw",HLPDRA},
     {"jacks",HLPJAC},
     {"stud",HLPSTU},
     {"tables",HLPTAB},
     {"talking",HLPTAL}
};
#define NHELPS (sizeof(helpitems)/sizeof(struct helpitem))

int
cmd_help(void)
{
     int i,topic;

     topic=0;
     if (margc > 1) {
          for (i=0 ; i < NHELPS ; i++) {
               if (sameto(margv[1],helpitems[i].name)) {
                    topic=i;
                    break;
               }
          }
     }
     tell_user(helpitems[topic].msg,helpitems[topic].name);
     return(1);
}

int
cmd_ansi(void)                     /* ANSI [on|off|color]                    */
{
     int msg;

     msg=0;
     if (margc == 1) {
          msg=ANSION;
     }
     else if (margc == 2) {
          if (sameas(margv[1],"color")) {
               msg=ANSICON;
          }
          else if (sameas(margv[1],"on")) {
               msg=ANSION;
          }
          else if (sameas(margv[1],"off")) {
               msg=ANSIOFF;
          }
     }
     if (msg == 0) {
          return(0);
     }
     plr->rec.ansi&=~(A_OFF+A_ICON);
     switch (msg) {
     case ANSIOFF:
          plr->rec.ansi|=A_OFF;
          btucmd(usrnum,"]");
          break;
     case ANSICON:
          plr->rec.ansi|=A_ICON;
     default:
          btucmd(usrnum,"[");
#ifdef GCWINNT
          break;
#endif
     }
     tell_user(msg);
     return(1);
}

int
cmd_ante(void)                     /* ANTE <chips>: the dealer sets the ante */
{
     long amount;

     if (is_dealer(usrnum)) {
          if (in_round()) {
               tell_user(ANTSET);
          }
          else if (!(tbl->flags&T_SHUFL)) {
               tell_user(SHFFST);
          }
          else if (margc == 2 && is_number(margv[1])) {
               if (count_players(1,1,1) == 1) {
                    tell_user(NON2PL);
               }
               else if ((amount=atol(margv[1])) > plr->chips) {
                    tell_user(NOTECH);
               }
               else if (amount < 1) {
                    tell_user(ANTCPS);
               }
               else if (maxabt > 0 && amount > maxabt) {
                    tell_user(ANTNOG,chips_text(maxabt));
               }
               else {
                    check_ppvsap();
                    start_round();
                    set_phase(P_ANTE);
#ifdef GCWINNT
                    tbl->ante=amount;
                    place_bet(amount);
#else
                    place_bet(tbl->ante=amount);
#endif
                    tell_others(TOSSIN,usaptr,chips_text(amount));
                    tell_user(OKUBET,chips_text(amount));
                    hnd->flags|=S_ACTED;
               }
          }
          else {
               tell_user(ANTCPS);
          }
     }
     else {
          tell_user(DLRCMD);
     }
     return(1);
}

int
cmd_buy(void)                      /* BUY <chips> with credits               */
{
#ifdef GCWINNT
     long amount,had,cost;
#else
     long had,amount,cost;
#endif

     if (!(plr->flags&V_PLAY)) {
          tell_user(NOPLAY);
     }
     else if ((hnd->flags&S_SEATED) && free_table(0)) {
          tell_user(NOBAFT);
     }
     else if (margc == 2 && is_number(margv[1])) {
          if (cstpch > 0) {
               amount=atol(margv[1]);
               had=plr->chips;
               if (!(plr->flags&V_REAL)) {
                    had=0;
               }
               if (had+amount > 0) {
                    if ((cost=amount*cstpch) > 0) {
                         if (odedcrd(usrnum,cost,!gbldbt,0)) {
                              if (!(plr->flags&V_REAL)) {
                                   plr->chips=0;
                              }
                              plr->chips+=amount;
                              plr->flags|=V_REAL;
                              log_exchange(0,amount);
                              tell_others(PLRBCH,usaptr,usaptr);
                              tell_user(GIVCHP,chips_text(amount));
                         }
                         else {
                              tell_user(NOTENO,cstpch);
                         }
                    }
                    else {
                         tell_user(TOOMNY);
                    }
               }
               else {
                    tell_user(TOMCOH);
               }
          }
          else {
               tell_user(NOBCHP);
          }
     }
     else {
          tell_user(BUYCMF,cstpch);
     }
     return(1);
}

int
cmd_call(void)                     /* CALL: bet what the others did          */
{
     long amount;

     if (margc == 1) {
          if (is_turn(usrnum) && tbl->phase == P_BET) {
#ifdef GCWINNT
               amount=tbl->tocall-hnd->staked;
               if (bet_ok(amount)) {
#else
               if (bet_ok(amount=tbl->tocall-hnd->staked)) {
#endif
                    tell_others(TOSSIN,usaptr,chips_text(amount));
                    tell_user(OKUBET,chips_text(amount));
                    place_bet(amount);
                    end_turn(usrnum);
               }
          }
          else {
               tell_user(INAPPC);
          }
          return(1);
     }
     return(0);
}

int
cmd_cards(void)                    /* CARDS [all|dealer|<player>]            */
{
     int chan;
     char *name;

     if (margc == 1) {
          if (!show_own_hand()) {
               tell_user(NOCRDS);
          }
     }
     else if (sameas(margv[1],"all")) {
          if (!show_all_hands(usrnum)) {
               tell_user(NOBHSC);
          }
     }
     else {
          rstrin();
          name=NULL;
          chan=tbl->first;
          do {
               if (is_seated(chan)) {
                    if (sameto(margv[1],player_name(chan))) {
                         name=player_name(chan);
                         break;
                    }
                    if (is_dealer(chan) && sameas(margv[1],"dealer")) {
                         name=player_name(chan);
                         break;
                    }
               }
          } while ((chan=next_user(chan)) != tbl->first);
          if (name) {
               if (!show_hand(handoff(chan),usrnum,1)) {
                    tell_user(NOCRDSO,name);
               }
          }
          else {
               tell_user(NOSPLR,margv[1]);
          }
     }
     return(1);
}

void
show_everyone(void)                /* show every user the hands in play      */
{
     int chan;

     chan=tbl->first;
     do {
          show_all_hands(chan);
     } while ((chan=next_user(chan)) != tbl->first);
}

int                                /* returns the number of hands shown      */
show_all_hands(                    /* show one user the hands in play        */
int chan)
{
#ifdef GCWINNT
     int n,first,i;
#else
     int first,i,n;
#endif

     n=0;
     first=i=first_active(tbl->dealer);
     do {
          if (i != chan) {
               n+=show_hand(handoff(i),chan,0);
          }
     } while ((i=next_active(i)) != first);
     n+=show_hand(handoff(chan),chan,0);
     return(n);
}

int
cmd_chips(void)
{
     if (margc == 1) {
          tell_user(NUMCHP,chips_text(plr->chips));
          return(1);
     }
     return(0);
}

int
cmd_credits(void)
{
     if (margc == 1) {
          if (usaptr->creds >= 0) {
               tell_user(CRDAVL,spr2("%ld",usaptr->creds));
          }
          else {
               tell_user(CRDEBT,spr2("%ld",-usaptr->creds));
          }
#ifdef GCWINNT
          if (usrptr->cltptr->flags&DAYDBT) {
#else
          if (usrptr->cltptr->flags&CRDXMT) {
#endif
               tell_user(XFMCRD);
          }
          return(1);
     }
     return(0);
}

int
cmd_exit(void)                     /* to the lounge, or from there out       */
{
     if (margc == 1) {
          if (in_lounge()) {
               leave_casino();
          }
          else if (strlen(margv[0]) == 1 && hnd->bet > 0) {
               tell_user(QUINOW);
          }
          else {
               go_to_table(0);
          }
          return(1);
     }
     return(0);
}

int
cmd_fold(void)
{
     if (margc == 1) {
          if (is_playing(usrnum) && tbl->game != G_BLACK) {
               if (is_turn(usrnum)) {
                    switch (tbl->phase) {
                    case P_BET:
                    case P_DISC:
                         fold_hand(OKUFOLD);
                         end_turn(usrnum);
                         break;
                    default:
                         tell_user(INAPPC);
                         break;
                    }
               }
               else {
                    tell_user(NOUTRN);
               }
          }
          else {
               tell_user(INAPPC);
          }
          return(1);
     }
     return(0);
}

void
fold_hand(
int msg)                           /* message for the player, 0 = none       */
{
     tell_others(FOLDED,player_name(usrnum));
     if (usrnum >= 0 && msg > 0) {
          tell_user(msg);
     }
     clear_hand(hnd);
     hnd->flags&=~S_INRND;
}

int
cmd_game(void)                     /* GAME fcd|fcs|scs|job                   */
{
     if (is_dealer(usrnum)) {
          if (in_round()) {
               tell_user(NOCDUP);
          }
          else if (margc == 2) {
               if (sameas(margv[1],"FCD")) {
                    change_game(G_DRAW);
               }
               else if (sameas(margv[1],"FCS")) {
                    change_game(G_STUD5);
               }
               else if (sameas(margv[1],"SCS")) {
                    change_game(G_STUD7);
               }
               else if (sameas(margv[1],"JOB")) {
                    change_game(G_JACKS);
               }
               else {
                    tell_user(GAMCMF);
               }
          }
          else {
               tell_user(GAMCMF);
          }
     }
     else {
          tell_user(DLRCMD);
     }
     return(1);
}

int
cmd_pass(void)                     /* pass a turn, or the deal               */
{
     if (margc == 1) {
          if (in_round()) {
               if (is_turn(usrnum)) {
                    switch (tbl->phase) {
                    case P_REANTE:
                    case P_ANTE:
                    case P_BJBET:
                         tell_others(SITOUT,usaptr);
                         tell_user(OKUOUT);
                         hnd->flags&=~S_INRND;
                         end_turn(usrnum);
                         break;
                    case P_DISC:
                         tell_others(NOTDSC,usaptr);
                         tell_user(NODISC);
                         end_turn(usrnum);
                         break;
                    case P_BET:
                         if (tbl->tocall == 0) {
                              tell_others(PASSES,usaptr);
                              tell_user(OKUPAS);
                              end_turn(usrnum);
                              break;
                         }
                    default:
                         tell_user(INAPPC);
                         break;
                    }
               }
               else {
                    tell_user(INAPPC);
               }
          }
          else if (is_dealer(usrnum)) {
               if ((tbl->dealer=next_active(usrnum)) == usrnum) {
                    tell_user(NOBPAS);
               }
               else {
                    prfmsg(PASSDL,usaptr,player_name(tbl->dealer));
                    send_table(usrnum,tbl->dealer);
                    prfmsg(NEWDLR,player_name(tbl->dealer));
                    send_table(tbl->dealer,-1);
                    if (tbl->dealer < 0) {
                         set_phase(P_GAME);
                    }
                    else {
                         prfmsg(PASSDU,usaptr);
                         send_to(tbl->dealer);
                         set_phase(P_PICK);
                    }
               }
          }
          else {
               tell_user(INAPPC);
          }
          return(1);
     }
     return(0);
}

int
cmd_players(void)                  /* list the users in the casino           */
{
     int table;

     if (margc == 1) {
          for (othusn=0,othusp=usroff(othusn) ; othusn < nterms ;
               othusn++,othusp++) {
               if (in_casino(othusn) &&
                   (usrnum == othusn || !is_hidden(othusn))) {
                    if ((table=othhnd->table) == 0) {
                         prf(" %-29s ... Lounge\r",uacoff(othusn));
                    }
                    else {
                         prf(" %-29s ... Table %2d",uacoff(othusn),table);
                         if (free_table(table)) {
                              prf(" (FREE)");
                         }
                         if (!is_seated(othusn)) {
                              prf(" (spectator)");
                         }
                         prf("\r");
                    }
               }
          }
          send_to(usrnum);
          return(1);
     }
     return(0);
}

int
cmd_pot(void)
{
     if (margc == 1) {
          if (in_lounge()) {
               tell_user(INAPPC);
          }
          else if (!in_round()) {
               tell_user(GHBGUN);
          }
          else if (tbl->game == G_BLACK) {
               tell_user(NOPBLJ);
          }
          else {
               tell_user(NCHPOT,chips_text(tbl->pot));
          }
          return(1);
     }
     return(0);
}

int
cmd_shuffle(void)
{
     if (margc == 1) {
          if (is_dealer(usrnum)) {
               if (in_round() && tbl->phase != P_RESHUF) {
                    tell_user(NOSGIP);
               }
               else {
                    shuffle_deck();
                    tell_others(DLRSHF,usaptr);
                    tell_user(OKCSHF);
                    if (tbl->phase == P_RESHUF) {
                         set_phase(P_REANTE);
                    }
                    else if (count_players(1,1,1) == 1) {
                         if (seat_house()) {
                              tell_user(ANTBEG,gamenames[tbl->game],usaptr);
                         }
                    }
                    else {
                         tell_user(ANTBEG,gamenames[tbl->game],usaptr);
                    }
               }
          }
          else {
               tell_user(DLRCMD);
          }
          return(1);
     }
     return(0);
}

int
cmd_sit(void)
{
     if (margc == 1) {
          if (in_lounge()) {
               tell_user(NOTINL);
          }
          else if (hnd->flags&S_SEATED) {
               tell_user(ALRSIT);
          }
          else if (sit_down()) {
               tell_others(SATDWN,usaptr);
          }
          return(1);
     }
     return(0);
}

int
cmd_status(void)                   /* what the house made (Sysop only)       */
{
     if ((char)((usrptr->flags&MASTER) ? 1 : 0)) {
          if (houselost > 0) {
               tell_user(HSEDWN,chips_text(houselost));
          }
          else if (houselost < 0) {
               tell_user(HSEUP,chips_text(-houselost));
          }
          else {
               tell_user(HSEVEN);
          }
          return(1);
     }
     return(0);
}

int
cmd_table(void)                    /* TABLE <number>: go to a table          */
{
     int table;

     if (margc == 2 && is_number(margv[1])) {
          if ((table=atol(margv[1])) > 0 && table < numtbl) {
               if (table == hnd->table) {
                    tell_user(ALRATT);
               }
               else if (plr->chips == 0 && tables[table].first < 0) {
                    tell_user(TABLMT);
               }
               else if (table >= bljtbl && (plr->flags&V_REAL) &&
                        !house_may_play(1,G_BLACK)) {
                    tell_user(NODLRA);
               }
               else {
                    go_to_table(table);
               }
          }
          else {
               tell_user(TBLNOX,numtbl-1);
          }
     }
     else {
          tell_user(TBLCMF,numtbl-1,bljtbl,numtbl-1);
     }
     return(1);
}

int
cmd_time(void)
{
     if (margc == 1) {
          tell_user(CURTIM,time_text(19),weekday_text(6),date_text(21));
          return(1);
     }
     return(0);
}

/***************************************************************************
 *   Bets, draws and blackjack turns                                       *
 ***************************************************************************/

int
play_turn(void)                    /* input that is no command word          */
{
     if (is_turn(usrnum)) {
          switch (tbl->phase) {
          case P_DISC:
               return(discard_command());
          case P_REANTE:
          case P_ANTE:
          case P_BJBET:
          case P_BET:
               return(bet_command());
          case P_BJPLAY:
               return(blackjack_command());
          }
     }
     return(0);
}

int
bet_command(void)                  /* a number of chips                      */
{
     long amount,call;

     if (margc == 1 && is_number(margv[0])) {
          if (bet_ok(amount=atol(margv[0]))) {
               switch (tbl->phase) {
               case P_REANTE:
               case P_ANTE:
                    tell_others(TOSSIN,usaptr,chips_text(amount));
                    tell_user(OKUBET,chips_text(amount));
                    break;
               case P_BJBET:
                    tell_others(OBJBET,usaptr,chips_text(amount));
                    tell_user(PBJBET,chips_text(amount));
                    break;
               default:
                    if (tbl->tocall > 0) {
                         call=tbl->tocall-hnd->staked;
                         if (amount > call) {
                              if (raslmt > 0 && ++tbl->raises > raslmt) {
                                   --tbl->raises;
                                   tell_user(NOMRAS,raslmt);
                                   return(1);
                              }
                              tell_others(RAISES,usaptr,chips_text(call),
                                          chips_text(amount-call));
                              tell_user(OKURAS,chips_text(call),
                                        chips_text(amount-call));
                              raise_bet(amount-call);
                         }
                         else {
                              tell_others(TOSSIN,usaptr,chips_text(amount));
                              tell_user(OKUBET,chips_text(amount));
                         }
                    }
                    else {
                         tell_others(OPNSBT,usaptr,chips_text(amount));
                         tell_user(OKUBET,chips_text(amount));
                         open_bet(amount);
#ifndef GCWINNT
                         break;
#endif
                    }
#ifdef GCWINNT
                    break;
#endif
               }
               place_bet(amount);
               end_turn(usrnum);
          }
          return(1);
     }
     return(0);
}

int                                /* returns 0, and says why, if it is not  */
bet_ok(                            /* is this a proper bet?                  */
long amount)
{
     long call;

     if (amount < 1 || amount > plr->chips) {
          tell_user(NOTECH);
          return(0);
     }
     switch (tbl->phase) {
     case P_REANTE:
     case P_ANTE:
          if (amount != tbl->ante) {
               tell_user(ANTSIG,chips_text(tbl->ante));
               return(0);
          }
          break;
     case P_BJBET:
          if (over_limit(amount)) {
               tell_user(MAXBJB,chips_text(bet_limit()));
               return(0);
          }
          break;
     default:
          call=tbl->tocall-hnd->staked;
          if (amount < call) {
               tell_user(ATLCAL,chips_text(call));
               return(0);
          }
          if (amount > call && over_limit(amount-call)) {
               tell_user(BETOHI,chips_text(bet_limit()));
               return(0);
          }
          break;
     }
     return(1);
}

int
over_limit(
long amount)
{
     long limit;

     if ((limit=bet_limit()) > 0 && amount > limit) {
          return(1);
     }
     return(0);
}

long                               /* returns 0 if there is none             */
bet_limit(void)
{
     if (tbl->house || !ulbrpg) {
          if (tbl->ante > 0) {
               if (betfct > 0) {
                    return(tbl->ante*betfct);
               }
          }
          else {
               return(maxabt);
          }
     }
     return(0);
}

void
copy_cards(                        /* the hand that is drawn or changed next */
struct hand *h)
{
     movmem(h->cards,shown,MAXCRD*sizeof(int));
}

int                                /* returns 0 if this is not such a line   */
discard_command(void)              /* positions of the cards to draw, "135"  */
{
#ifdef GCWINNT
     int i,n,max,bad,ace;
#endif
     char *s;
#ifndef GCWINNT
     int i,n,bad,max,ace;
#endif

     n=0;
     bad=0;
     ace=0;
     copy_cards(hnd);
     for (i=0 ; i < hnd->count ; i++) {
          if (card_rank(shown[i]) == 1) {
               ace=1;
               break;
          }
     }
     rstrin();
     s=margv[0];
     while (!bad && *s) {
          switch (*s) {
          case ' ':
          case ',':
               break;
          default:
               if (isdigit(*s)) {
                    i=*s-'0';
                    if (i >= 1 && i <= hnd->count) {
                         shown[i-1]=0;
                         n++;
                    }
                    else {
                         bad=1;
                    }
               }
               else {
                    return(0);
               }
               break;
          }
          s++;
     }
     max=3;
     for (i=0 ; i < hnd->count ; i++) {
          if (card_rank(shown[i]) == 1) {
               max=4;
               break;
          }
     }
     if (bad) {
          tell_user(BADCND);
     }
     else if (n < 1) {
          return(0);
     }
     else if (n > max) {
          if (ace && n == 4) {
               tell_user(ACEDSC);
          }
          else {
               tell_user(MAXDRW,ace ? 4 : 3);
          }
     }
     else {
          tell_others(DREWCD,usaptr,spr2("%d card%c",n,n > 1 ? 's' : '\0'));
          for (i=0 ; i < hnd->count ; i++) {
               if (shown[i] == 0) {
                    hnd->cards[i]=draw_card(1);
               }
          }
          end_turn(usrnum);
          show_own_hand();
     }
     return(1);
}

int
may_surrender(void)
{
     if (hnd->count == 2) {
          return(1);
     }
     return(0);
}

int
may_double(void)
{
     int points;

     if (hnd->count == 2 &&
         (((points=bj_points(hnd,1,0)) >= 9 && points <= 11) ||
          ((points=bj_points(hnd,1,1)) >= 9 && points <= 11))) {
          return(1);
     }
     return(0);
}

int
may_split(void)
{
     int rank;

     if (hnd->nhands < MAXHND && hnd->count == 2 &&
         ((rank=card_rank(hnd->cards[0])) == card_rank(hnd->cards[1]) &&
          (rank != 1 || hnd->nhands == 1))) {
          return(1);
     }
     return(0);
}

int
blackjack_command(void)            /* STAND, HIT, SURRENDER, SPLIT or DOUBLE */
{
     int card,drawn,other,old;
     long amount;

     if (first_word_is("stand")) {
          tell_others(OPLSTD,usaptr,points_text(hnd));
          tell_user(USTAND,points_text(hnd));
          next_hand();
     }
     else if (first_word_is("hit")) {
          take_hit();
     }
     else if (first_word_is("surrender")) {
          if (hnd->count == 2) {
               tell_others(OPLSUR,usaptr,points_text(hnd));
               tell_user(OKUSUR,points_text(hnd),usaptr,chips_text(hnd->bet));
               give_chips(usrnum,hnd->bet/2);
               hnd->count=-hnd->count;
               next_hand();
          }
          else {
               tell_user(CNTSUR);
          }
     }
     else if (first_word_is("split")) {
          if (may_split()) {
               if (plr->chips >= (amount=hnd->bet)) {
                    old=hnd->cur;
                    hnd->count=1;
                    card=hnd->cards[1];
                    pick_hand(hnd,hnd->nhands);
                    hnd->count=0;
                    hnd->cards[hnd->count++]=card;
                    hnd->cards[hnd->count++]=(other=draw_card(0));
                    place_bet(amount);
                    pick_hand(hnd,old);
                    hnd->cards[hnd->count++]=(drawn=draw_card(0));
                    hnd->nhands++;
                    tell_others(OPLSPL,usaptr,chips_text(hnd->bet),
                                card_text(drawn),card_text(other));
                    show_cards_to_table(hnd,0);
                    tell_user(OKUSPL,chips_text(hnd->bet),card_text(drawn),
                              card_text(other));
                    if (card_rank(card) == 1) {
                         show_hand(hnd,usrnum,0);
                         hnd->flags|=S_ACTED;
                    }
                    end_turn(usrnum);
               }
               else {
                    tell_user(NECSPL);
               }
          }
          else {
               tell_user(CNTSPL);
          }
     }
     else if (first_word_is("double")) {
          if (margc == 2 && (amount=atol(margv[1])) > 0) {
               if (may_double()) {
                    if (hnd->bet >= amount) {
                         if (plr->chips >= amount) {
                              tell_others(OPLDBD,usaptr,chips_text(amount));
                              tell_user(OKUDBD,chips_text(amount));
                              place_bet(amount);
                              hnd->flags|=S_DOUBLE;
                              take_hit();
                         }
                         else {
                              tell_user(NOTECH);
                         }
                    }
                    else {
                         tell_user(BLMDBD,chips_text(hnd->bet));
                    }
               }
               else {
                    tell_user(CNTDBD);
               }
          }
          else {
               tell_user(HLPDBD,chips_text(hnd->bet));
          }
     }
     else {
          return(0);
     }
     return(1);
}

void
next_hand(void)                    /* go on with the next split hand         */
{
     int number;

     if ((number=hnd->cur+1) < hnd->nhands) {
          pick_hand(hnd,number);
     }
     else {
          hnd->flags|=S_ACTED;
     }
     end_turn(usrnum);
}

int
first_word_is(                     /* did he type (the start of) this word?  */
char *word)
{
     if (strlen(margv[0]) >= 3 && sameto(margv[0],word)) {
          return(1);
     }
     return(0);
}

void
take_hit(void)                     /* one more blackjack card                */
{
     int card;

     hnd->cards[hnd->count++]=(card=draw_card(0));
     if (bj_points(hnd,1,0) > 21) {
          hnd->count=-hnd->count;
     }
     tell_others(PLRHIT,usaptr,card_text(card));
     show_hand_to_table(hnd,1);
     tell_user(TAKHIT,dealer_name(tbl->dealer),card_text(card));
     if (hnd->count < 0) {
          show_own_hand();
          next_hand();
     }
     else if ((hnd->flags&S_DOUBLE) || hnd->count >= MAXCRD) {
          hnd->flags&=~S_DOUBLE;
          show_own_hand();
          next_hand();
     }
     else {
          start_turn();
     }
}

/***************************************************************************
 *   The users at a table                                                  *
 ***************************************************************************/

int
in_round(void)
{
     if (tbl->flags&T_ROUND) {
          return(1);
     }
     return(0);
}

int                                /* channel, or that same one if none      */
first_active(                      /* first one from here on who plays       */
int chan)
{
     int i;

     i=chan;
     do {
          if (in_round()) {
               if (is_playing(i)) {
                    return(i);
               }
          }
          else if (is_seated(i)) {
               return(i);
          }
     } while ((i=next_user(i)) != chan);
     return(chan);
}

int
last_active(                       /* the one who plays before this one      */
int chan)
{
     int i,first;

     i=first=first_active(chan);
     do {
          if (next_active(i) == first) {
               return(i);
          }
     } while ((i=next_user(i)) != first);
     return(i);
}

int
next_active(
int chan)
{
     return(first_active(next_user(chan)));
}

int                                /* the house follows the last user        */
next_user(
int chan)
{
     return(chan < 0 ? tbl->first : plroff(chan)->next);
}

int
is_seated(
int chan)
{
     if (handoff(chan)->flags&S_SEATED) {
          return(1);
     }
     return(0);
}

int
is_playing(
int chan)
{
     if (handoff(chan)->flags&S_INRND) {
          return(1);
     }
     return(0);
}

/***************************************************************************
 *   Cards and the deck                                                    *
 ***************************************************************************/

int                                /* 1 = ace, 11-13 = jack, queen, king     */
card_rank(
int card)
{
     return((abs(card)-1)%13+1);
}

int                                /* 0-3 = hearts, clubs, diamonds, spades  */
card_suit(
int card)
{
     int suit;

     if ((suit=(abs(card)-1)/13) < 0 || suit > 3) {
          suit=0;
     }
     return(suit);
}

void
change_game(
int game)
{
     if (tbl->game == game) {
          tell_user(ISGNOW);
     }
     else {
          tell_others(GAMCHG,usaptr,gamenames[game]);
          tell_user(GAMNOW,gamenames[game]);
          tbl->game=game;
     }
}

void
shuffle_deck(void)
{
     int i,j,card;

     clear_all_hands();
     count_deck();
     cut_deck();
     for (i=0 ; i < tbl->left ; i++) {
          card=tbl->deck[i];
          j=rndint(i,tbl->left-1);
          tbl->deck[i]=tbl->deck[j];
          tbl->deck[j]=card;
     }
     cut_deck();
     tbl->flags|=T_SHUFL;
}

void
cut_deck(void)
{
     int half,i,card;

     half=tbl->left/2;
     for (i=0 ; i < half ; i++) {
          card=tbl->deck[i];
          tbl->deck[i]=tbl->deck[half+i];
          tbl->deck[half+i]=card;
     }
}

void
count_deck(void)
{
     tbl->ndecks=(tbl->game == G_BLACK ? ndecks : 1);
     tbl->left=tbl->ndecks*DECKSZ;
}

void
clear_all_hands(void)
{
     int chan;

     chan=tbl->first;
     do {
          clear_hand(handoff(chan));
     } while ((chan=next_user(chan)) != tbl->first);
}

void
clear_hand(
struct hand *h)
{
     int i;

     for (i=0 ; i < MAXHND ; i++) {
          h->counts[i]=0;
          h->bets[i]=0;
     }
     h->count=0;
     h->bet=0;
     h->nhands=1;
     pick_hand(h,0);
}

void
pick_hand(                         /* put another split hand in play         */
struct hand *h,
int number)
{
     h->counts[h->cur]=h->count;
     h->bets[h->cur]=h->bet;
     h->count=h->counts[number];
     h->bet=h->bets[number];
     h->cards=h->cardset[number];
     h->sorted=h->sortset[number];
     h->cur=number;
}

/***************************************************************************
 *   The house: artificial players and what they cost                      *
 ***************************************************************************/

int                                /* 1 = nobody here plays for credits      */
free_table(
int number)                        /* table, or 0 = the current one          */
{
     int i,ok;
     struct table *save;

     ok=1;
     save=tbl;
     if (number > 0) {
          tbl=tables+number;
     }
     i=tbl->first;
     do {
          if (is_seated(i) && i >= 0 && (plroff(i)->flags&V_REAL)) {
               ok=0;
               break;
          }
     } while ((i=next_user(i)) != tbl->first);
     tbl=save;
     return(ok);
}

int
house_is_down(void)                /* has it lost all it may (MAXLOS)?       */
{
     return(maxlos > 0 && houselost >= maxlos);
}

char *
player_name(
int chan)
{
     if (chan < 0) {
          return(tbl->house->name);
     }
     return(uacoff(chan)->userid);
}

char *
dealer_name(
int chan)
{
     if (is_dealer(chan)) {
          return("The Dealer");
     }
     return(player_name(chan));
}

int
is_hidden(                         /* invisible, and not at a table          */
int chan)
{
#ifdef GCWINNT
     if (chan >= 0 && !is_seated(chan) &&
         (usroff(chan)->flags&NOINJO)) {
#else
     if (chan >= 0 && !is_seated(chan) &&
         (usroff(chan)->flags&INVISB)) {
#endif
          return(1);
     }
     return(0);
}

int                                /* returns 1 if one sits here now         */
seat_house(void)                   /* have an artificial player sit down     */
{
     if (tbl->house) {
          return(1);
     }
     if (ndealers > 0 && count_players(1,1,1) < maxppt &&
         house_may_play(!free_table(0),tbl->game)) {
          tbl->house=dealers+rndint(0,ndealers-1);
          reset_hand(&tbl->hand);
          handoff(-1)->table=hnd->table;
          handoff(-1)->user=-1;
          handoff(-1)->flags|=S_SEATED;
          tell_table(COTSAT,tbl->house);
          return(1);
     }
     return(0);
}

void
new_deck(void)
{
     int i,j;

     count_deck();
     for (i=0 ; i < tbl->ndecks ; i++) {
          for (j=0 ; j < DECKSZ ; j++) {
               tbl->deck[i*DECKSZ+j]=j+1;
          }
     }
}

int
draw_card(
int facedn)                        /* 1 = face down (a negative card)        */
{
     int card;

     card=tbl->deck[--tbl->left];
     if (facedn) {
          card=-card;
     }
     return(card);
}

void
reset_hand(                        /* clear all but who and where he is      */
struct hand *h)
{
     int table,user;

     table=h->table;
     user=h->user;
     setmem(h,sizeof(struct hand),0);
     h->table=table;
     h->user=user;
     pick_hand(h,0);
}

void
show_room(void)                    /* say where he is, and with whom         */
{
#ifdef GCWINNT
     int i,n,count;
#else
     int i,count,n;
#endif

     n=0;
     if ((count=count_players(0,1,0)-1) > 0) {
          prfmsg(WHERAT,whereabouts(usrnum));
          if (in_round()) {
               prfmsg(GAMEIS,gamenames[tbl->game]);
          }
          else if (!in_lounge()) {
               prfmsg(NOGINP);
          }
          i=tbl->first;
          do {
               if (i != usrnum && !is_hidden(i) && (i >= 0 || tbl->house)) {
                    prf(player_name(i));
                    if (!in_lounge()) {
                         if (is_dealer(i)) {
                              prf(" (the dealer)");
                         }
                         else if (!is_seated(i)) {
                              prf(" (spectator)");
                         }
                    }
                    list_separator(++n,count);
               }
          } while ((i=next_user(i)) != tbl->first);
          prf(" %s here.\r",count > 1 ? "are" : "is");
     }
     else {
          prfmsg(BYSELF,whereabouts(usrnum));
     }
     prfmsg(TYPQFH);
     send_to(usrnum);
}

char *
whereabouts(
int chan)
{
     if (!handoff(chan)->table) {
          return("in the lounge");
     }
     return(spr2("%s at table %d",is_seated(chan) ? "sitting" : "standing",
                 handoff(chan)->table));
}

int
count_players(
int which,                         /* 0 all here, 1 seated, 2 in the round   */
int house,                         /* 1 = count the artificial player        */
int hidden)                        /* 1 = count invisible users              */
{
#ifdef GCWINNT
     int n,i;
#else
     int i,n;
#endif

     n=0;
     i=tbl->first;
     do {
          if (house || i >= 0) {
               switch (which) {
               case 1:
                    if (is_seated(i)) {
                         n++;
                    }
                    break;
               case 2:
                    if (is_playing(i)) {
                         n++;
                    }
                    break;
               default:
                    if (i < 0) {
                         if (tbl->house) {
                              n++;
                         }
                    }
                    else if (hidden || !is_hidden(i)) {
                         n++;
                    }
                    break;
               }
          }
     } while ((i=next_user(i)) != tbl->first);
     return(n);
}

void
list_separator(                    /* what follows name n of so many         */
int n,
int count)
{
     if (n == count-1) {
          prf("%s ",count == 2 ? " and" : ", and");
     }
     else if (n != count) {
          prf(", ");
     }
}

void
cash_in(void)                      /* turn chips he paid for into credits    */
{
     long creds;

     if (plr->chips > 0 && (plr->flags&V_REAL)) {
          creds=plr->chips*cstpch;
          crdusr(usaptr->userid,l2as(creds),0,1);
          log_exchange(1,plr->chips);
          prfmsg(CSHINC,chips_text(plr->chips),spr2("%ld",creds));
          plr->chips=0;
          plr->flags&=~V_REAL;
     }
}

void
log_exchange(                      /* audit trail entry for chips            */
int sold,                          /* 1 = chips to credits, 0 = bought       */
long chips)
{
     char *text;
     long creds;

     if (logxch) {
          creds=chips*cstpch;
          if (sold) {
               text=spr2("CASINO: %ld CHIPS->%ld CREDS",chips,creds);
          }
          else {
               text=spr2("CASINO: %ld CREDS->%ld CHIPS",creds,chips);
          }
          shocst(text,"User-ID: %s",usaptr);
     }
}

void
audit_house(void)                  /* audit trail entry for the house        */
{
     if (cstpch > 0 && logwls) {
          if (houselost > 0) {
               audit_line(spr2("House paid %ld credits",houselost*cstpch));
          }
          else if (houselost < 0) {
               audit_line(spr2("House took %ld credits",
                               LABS(houselost)*cstpch));
          }
          else {
               audit_line("House is even!");
          }
     }
}

void
audit_line(
char *text)
{
     usrnum=-1;
     shocst("CASINO HOUSE STATUS",text);
}

/***************************************************************************
 *   How the house bets                                                    *
 ***************************************************************************/

void
house_bets(                        /* the artificial player's turn to bet    */
int opening)                       /* 1 = nobody has bet yet                 */
{
     int count,round,togo,skill,chance,best,game,open;
     long amount,tocall;
     int saved[MAXCRD];

     amount=0;
     tocall=tbl->tocall-hnd->staked;
     count=hnd->count;
     skill=tbl->house->skill;
     round=tbl->round;
     togo=last_round()-round;
     switch (game=tbl->game) {
     case G_STUD5:
     case G_STUD7:
          if (togo == 0) {
               movmem(hnd->cards,saved,sizeof(saved));
               turn_up(hnd);
               best=best_hand(0);
               movmem(saved,hnd->cards,sizeof(saved));
               break;
          }
     default:
          best=usrnum;
          break;
     }
     rank_hand(hnd,1);
     if (opening) {
          open=0;
          if (tbl->opener == usrnum) {
               if (category > 1 || rndint(1,100) <= highcard*5) {
                    open=1;
               }
          }
          else if (rndint(1,100) <= category*25+paircard*5) {
               open=1;
          }
          if (open) {
               switch (category+(rndint(1,100) <= 10)) {
               case 1:
               case 2:
                    if ((amount=tbl->minbet) < 0) {
                         amount=tbl->ante;
                    }
                    break;
               case 3:
               case 4:
                    if ((amount=tbl->avgbet) < 0) {
                         amount=tbl->ante*2;
                    }
                    break;
               default:
                    if ((amount=tbl->maxbet) < 0) {
                         amount=tbl->ante*4;
                    }
                    break;
               }
          }
     }
     else if (usrnum == best) {
          switch (category) {
          case 2:
#ifdef GCWINNT
               if (togo == 0 && rndint(1,100) > paircard*15) {
                    break;
#else
               if (togo != 0 || rndint(1,100) <= paircard*15) {
                    amount=house_amount();
#endif
               }
#ifdef GCWINNT
               amount=house_amount();
#endif
               break;
          case 1:
               chance=highcard < 10 ? 10 : 25;
               if (game == G_STUD5 || game == G_STUD7) {
                    chance*=2;
                    chance+=abs(last_round()-count)*chance;
               }
               if (togo && rndint(1,100) <= skill*10+5) {
                    if (most_of_suit(count,hnd->cards,NULL) >=
                        (count > 4 ? 4 : count)) {
                         chance+=25;
                    }
                    if (longest_run(count,hnd->cards,NULL,-1) >=
                        (count > 4 ? 4 : count)) {
                         chance+=25;
                    }
               }
               if (rndint(1,100) <= chance ||
                   (togo && (game == G_DRAW || game == G_JACKS))) {
                    amount=house_amount();
               }
               break;
          default:
               amount=house_amount();
               break;
          }
     }
     if (amount > 0) {
          if (amount > tocall && amount%5) {
               amount+=5-amount%5;
          }
          if (over_limit(amount-tocall)) {
               amount=bet_limit()+tocall;
          }
          if (opening) {
               tell_others(OPNSBT,tbl->house,chips_text(amount));
               open_bet(amount);
          }
          else {
               if (amount > tocall && raslmt > 0 && ++tbl->raises > raslmt) {
                    --tbl->raises;
                    amount=tocall;
               }
               if (amount > tocall) {
                    tell_others(RAISES,tbl->house,chips_text(tocall),
                                chips_text(amount-tocall));
                    raise_bet(amount-tocall);
               }
               else {
                    tell_others(TOSSIN,tbl->house,chips_text(amount));
               }
          }
          place_bet(amount);
     }
     else if (opening) {
          tell_others(PASSES,tbl->house);
     }
     else {
          fold_hand(0);
     }
}

long
house_amount(void)                 /* what the house bets on a decent hand   */
{
#ifdef GCWINNT
     int round,togo,mood;
#else
     int togo,round,mood;
#endif
     long tocall,extra;

     round=tbl->round;
     togo=last_round()-round;
     tocall=tbl->tocall-hnd->staked;
     extra=0;
     mood=tbl->mood;
     if (category > 1 &&
         (mood == 0 || mood == 1 || (mood == 2 && round > 1) ||
          (mood == 3 && last_round() == round)) &&
         rndint(1,100) <= category*15-togo*20) {
          switch (category) {
          case 2:
               if ((extra=tbl->minraise) <= 0) {
                    extra=tocall/2;
               }
               break;
          case 3:
          case 4:
               if ((extra=tbl->avgraise) <= 0) {
                    extra=tocall;
               }
               break;
          default:
               if ((extra=tbl->maxraise) <= 0) {
                    extra=tocall*2;
               }
#ifdef GCWINNT
               break;
#endif
          }
          if (rndint(1,100) <= (category+1)/2*10-togo*5) {
               extra*=2;
          }
     }
     return(tocall+extra);
}

int                                /* returns 1 if it changed the game       */
house_picks_game(void)
{
     int game;

     set_phase(P_SHUFL);
     if (rndint(0,5) == 0 && (game=rndint(0,3)) != tbl->game) {
          tbl->game=game;
          tell_table(GAMCHG,tbl->house,gamenames[tbl->game]);
          return(1);
     }
     return(0);
}

void
set_ante(void)                     /* one per cent of the average player     */
{
     tbl->ante=(average_chips()+50)/100;
     if (tbl->ante%5) {
          tbl->ante+=5-tbl->ante%5;
     }
     if (tbl->ante < 1) {
          tbl->ante=1;
     }
     else if (tbl->ante > bet_limit()) {
          tbl->ante=bet_limit();
     }
}

long
average_chips(void)
{
     int i,n;
     long total;

     n=0;
     total=0;
     i=tbl->first;
     do {
          if (i >= 0 && is_seated(i)) {
               total+=plroff(i)->chips;
               n++;
          }
     } while ((i=next_user(i)) != tbl->first);
     return(total/n);
}

void
open_bet(                          /* note an opening bet                    */
long amount)
{
     tbl->opened=amount;
     tbl->avgopen+=amount;
     if (tbl->avgopen > amount) {
          tbl->avgopen/=2;
     }
     if (!tbl->minopen || tbl->minopen > amount) {
          tbl->minopen=amount;
     }
     if (tbl->maxopen < amount) {
          tbl->maxopen=amount;
     }
}

void
raise_bet(                         /* note a raise; all others act again     */
long amount)
{
     int i;

     tbl->avgraise+=amount;
     if (tbl->avgraise > amount) {
          tbl->avgraise/=2;
     }
     if (!tbl->minraise || tbl->minraise > amount) {
          tbl->minraise=amount;
     }
     if (tbl->maxraise < amount) {
          tbl->maxraise=amount;
     }
     i=tbl->turn;
     while ((i=next_user(i)) != tbl->turn) {
          handoff(i)->flags&=~S_ACTED;
     }
}

void
place_bet(                         /* put chips in the pot                   */
long amount)
{
     long extra;

     hnd->staked+=amount;
     hnd->bet+=amount;
     give_chips(usrnum,-amount);
     if ((extra=hnd->staked-tbl->tocall) > 0) {
          tbl->tocall+=extra;
     }
     tbl->pot+=amount;
     tbl->avgbet+=amount;
     if (tbl->avgbet > amount) {
          tbl->avgbet/=2;
     }
     if (!tbl->minbet || tbl->minbet > amount) {
          tbl->minbet=amount;
     }
     if (tbl->maxbet < amount) {
          tbl->maxbet=amount;
     }
}

void
give_chips(                        /* pay someone, or take a bet if <0       */
int chan,
long amount)
{
     if (chan >= 0) {
          if (amount > 0) {
               if (hsepct > 0 && (plroff(chan)->flags&V_REAL)) {
                    amount-=(hsepct*amount+50)/100;
               }
               plroff(chan)->rec.won+=amount;
          }
          else {
               plroff(chan)->rec.lost+=-amount;
          }
          plroff(chan)->chips+=amount;
          house_loses(amount);
     }
}

void
house_loses(
long amount)
{
     if (!free_table(0)) {
          houselost+=amount;
     }
}

/***************************************************************************
 *   Blackjack                                                             *
 ***************************************************************************/

void
next_bj_bet(void)                  /* ask the next player for a bet          */
{
     next_to_act();
     if (is_dealer(usrnum)) {
          set_phase(P_DEAL);
     }
     else {
          start_turn();
     }
}

int
cards_down(                        /* number of cards that are face down     */
struct hand *h)
{
     int n,i,count;

     n=0;
     if ((count=h->count) > 0) {
          for (i=0 ; i < count ; i++) {
               if (h->cards[i] < 0) {
                    n++;
               }
          }
     }
     return(n);
}

void
turn_up(                           /* turn all cards face up                 */
struct hand *h)
{
#ifdef GCWINNT
     int i,count,card;
#else
     int card,i,count;
#endif

     if ((count=h->count) > 0) {
          for (i=0 ; i < count ; i++) {
               if ((card=h->cards[i]) < 0) {
                    h->cards[i]=-card;
               }
          }
     }
}

int
hands_left(                        /* players the dealer has to beat         */
int all)                           /* 1 = count those with blackjack too     */
{
#ifdef GCWINNT
     int n,i,number,old;
#else
     int i,n,number,old;
#endif
     struct hand *h;

     n=0;
     i=tbl->dealer;
     while ((i=next_active(i)) != tbl->dealer) {
          h=handoff(i);
          old=h->cur;
          number=0;
          do {
               pick_hand(h,number);
               if (h->count > 0 && (all || !is_blackjack(h))) {
                    n++;
                    break;
               }
          } while (++number < h->nhands);
          pick_hand(h,old);
     }
     return(n);
}

void
next_bj_play(void)                 /* ask the next player what to do         */
{
     tbl->phase=P_BJPLAY;
     next_to_act();
     hnd->flags&=~S_ACTED;
     if (is_dealer(usrnum)) {
          if (hands_left(0)) {
               turn_up(hnd);
               show_hand_to_table(hnd,1);
               set_phase(P_BJDLR);
          }
          else {
               settle_round();
          }
     }
     else if (is_blackjack(hnd)) {
          show_hand_to_table(hnd,1);
          next_hand();
     }
     else {
          start_turn();
     }
}

void
dealer_plays(void)                 /* one card more, or stand on 17          */
{
     int card;

     select_user(tbl->dealer);
     if (bj_points(hnd,1,0) > 16 || hnd->count >= MAXCRD) {
          tell_others(OPLSTD,dealer_name(usrnum),points_text(hnd));
          set_phase(P_SETTLE);
     }
     else {
          hnd->cards[hnd->count++]=(card=draw_card(0));
          tell_others(PLRHIT,dealer_name(usrnum),card_text(card));
          show_hand_to_table(hnd,1);
          if (bj_points(hnd,1,0) > 21) {
               set_phase(P_SETTLE);
          }
     }
}

char *
points_text(                       /* "17 points", "blackjack"               */
struct hand *h)
{
     char *text;

     text=spr2(is_blackjack(h) ? ptsblj : ptspts,bj_points(h,1,0));
     if (h->nhands > 1) {
          text=spr2("%s %s",text,ptshnd);
     }
     return(spr2(text,h->cur+1));
}

int
bj_points(                         /* what a blackjack hand counts           */
struct hand *h,
int all,                           /* 1 = with the cards that are face down  */
int low)                           /* 1 = count every ace as 1               */
{
#ifdef GCWINNT
     int total,count,naces,i,card;
#else
     int i,count,total,naces,card;
#endif

     total=0;
     naces=0;
     count=abs(h->count);
     for (i=0 ; i < count ; i++) {
          if ((card=h->cards[i]) >= 1 || all) {
               switch (card=card_rank(card)) {
               case 10:
               case 11:
               case 12:
               case 13:
                    total+=10;
                    break;
               case 1:
                    total+=11;
                    naces++;
                    break;
               default:
                    total+=card;
                    break;
               }
          }
     }
     while ((low || total > 21) && naces > 0) {
          total-=10;
          naces--;
     }
     return(total);
}

/***************************************************************************
 *   Whose turn it is                                                      *
 ***************************************************************************/

int                                /* returns 0 if all have had their turn   */
next_to_act(void)                  /* select the next one who has a turn     */
{
     int first;

     first=first_active(tbl->turn);
     tbl->turn=first;
     do {
          select_user(tbl->turn);
          if (!(hnd->flags&S_ACTED)) {
               hnd->flags|=S_ACTED;
               return(1);
          }
          tbl->turn=next_active(tbl->turn);
     } while (tbl->turn != first);
     tbl->turn=next_active(tbl->turn);
     select_user(tbl->turn);
     return(0);
}

void
next_ante(void)
{
     if (!next_to_act()) {
          set_phase(P_DEAL);
     }
     else if (tbl->turn < 0) {
          tell_others(TOSSIN,tbl->house,chips_text(tbl->ante));
          place_bet(tbl->ante);
     }
     else {
          start_turn();
     }
}

void
next_bet(void)
{
     if (!next_to_act() && hnd->staked == tbl->tocall) {
          if (last_round() <= tbl->round) {
               set_phase(P_SETTLE);
          }
          else {
               switch (tbl->game) {
               case G_STUD5:
               case G_STUD7:
                    set_phase(P_DEAL);
                    break;
               case G_JACKS:
                    if (!(tbl->flags&T_OPENRS)) {
                         prfmsg(NOPREA);
                         send_table(-1,-1);
                         tbl->flags&=~T_SHUFL;
                         tbl->round=0;
                         set_phase(P_RESHUF);
                         break;
                    }
               default:
                    set_phase(P_DISC);
                    break;
               }
          }
     }
     else if (may_bet()) {
          if (usrnum < 0) {
               house_bets(tbl->tocall == 0);
          }
          else {
               switch (tbl->game) {
               case G_STUD5:
               case G_STUD7:
                    show_all_hands(usrnum);
                    break;
               }
               start_turn();
          }
     }
}

int
may_bet(void)                      /* has this one a reason to bet?          */
{
     switch (tbl->game) {
     case G_JACKS:
          if (!(tbl->flags&T_OPENRS)) {
               rank_hand(hnd,1);
               if (category < 2 || (category == 2 && paircard < 11)) {
                    return(0);
               }
               tbl->flags|=T_OPENRS;
          }
          break;
     }
     if (!tbl->tocall || hnd->staked < tbl->tocall) {
          return(1);
     }
     return(0);
}

void
next_discard(void)
{
     if (!next_to_act()) {
          set_phase(P_BET);
     }
     else if (tbl->turn < 0) {
          house_discards();
     }
     else {
          start_turn();
     }
}

void
house_discards(void)               /* the artificial player draws            */
{
#ifdef GCWINNT
     int i,rank,suit,n,high,max;
#else
     int i,rank,suit,n,max,high;
#endif

     n=0;
     rank_hand(hnd,1);
     switch (category) {
     case H_THREE:
          for (i=hnd->count-1 ; i >= 0 ; i--) {
               rank=ACEHIGH(hnd->cards[i]);
               if (rank != paircard) {
                    hnd->cards[i]=draw_card(1);
                    if (++n >= 2) {
                         break;
                    }
               }
          }
          break;
     case H_TWOPR:
          for (i=hnd->count-1 ; i >= 0 ; i--) {
               rank=ACEHIGH(hnd->cards[i]);
               if (rank != paircard && rank != seccard) {
                    hnd->cards[i]=draw_card(1);
                    n=1;
                    break;
               }
          }
          break;
     case H_PAIR:
          for (i=hnd->count-1 ; i >= 0 ; i--) {
               rank=ACEHIGH(hnd->cards[i]);
               if (rank != paircard) {
                    hnd->cards[i]=draw_card(1);
                    if (++n >= 3) {
                         break;
                    }
               }
          }
          break;
     case H_HIGH:
          if (rndint(1,100) <= tbl->house->skill*10+10) {
               for (suit=0 ; suit < 4 && !n ; suit++) {
                    if (longest_run(hnd->count,hnd->cards,&high,suit) == 4) {
                         for (i=hnd->count-1 ; i >= 0 ; i--) {
                              rank=ACEHIGH(hnd->cards[i]);
                              if (card_suit(hnd->cards[i]) != suit &&
                                  (rank > high || rank <= high-5)) {
                                   hnd->cards[i]=draw_card(1);
                                   n=1;
                                   break;
                              }
                         }
                    }
               }
               if (n > 0) {
                    break;
               }
               if (most_of_suit(hnd->count,hnd->cards,&suit) == 4) {
                    for (i=hnd->count-1 ; i >= 0 ; i--) {
                         if (card_suit(hnd->cards[i]) != suit) {
                              hnd->cards[i]=draw_card(1);
                              n=1;
                              break;
                         }
                    }
               }
               if (n > 0) {
                    break;
               }
               if (longest_run(hnd->count,hnd->cards,&high,-1) == 4) {
                    for (i=hnd->count-1 ; i >= 0 ; i--) {
                         rank=ACEHIGH(hnd->cards[i]);
                         if (rank > high || rank <= high-5) {
                              hnd->cards[i]=draw_card(1);
                              n=1;
                              break;
                         }
                    }
               }
               if (n > 0) {
                    break;
               }
          }
          max=3;
          for (i=0 ; i < hnd->count ; i++) {
               if (card_rank(hnd->cards[i]) == 1) {
                    max=4;
               }
          }
          for (i=hnd->count-1 ; i >= 0 ; i--) {
               hnd->cards[i]=draw_card(1);
               if (++n >= max) {
                    break;
               }
          }
          break;
     }
     if (n > 0) {
          tell_others(DREWCD,tbl->house,
                      spr2("%d card%c",n,n > 1 ? 's' : '\0'));
     }
     else {
          tell_others(NOTDSC,tbl->house);
     }
}

/***************************************************************************
 *   Dealing                                                               *
 ***************************************************************************/

int
is_blackjack(
struct hand *h)
{
     if (h->count == 2 && bj_points(h,1,0) == 21) {
          return(1);
     }
     return(0);
}

void
deal_blackjack(void)
{
     prfmsg(DEALNG,player_name(tbl->dealer));
     send_table(tbl->dealer,-1);
     while (next_to_act()) {
          hnd->cards[hnd->count++]=draw_card(is_dealer(usrnum) ? 1 : 0);
          hnd->cards[hnd->count++]=draw_card(0);
     }
     show_everyone();
     if (is_blackjack(&tbl->hand)) {
          turn_up(&tbl->hand);
          show_hand_to_table(&tbl->hand,1);
          set_phase(P_SETTLE);
     }
     else {
          set_phase(P_BJPLAY);
     }
}

void
deal_round(void)
{
     if (tbl->game == G_BLACK) {
          deal_blackjack();
     }
     else {
          if (tbl->round > 0) {
               if (last_round() <= tbl->round+1) {
                    deal_cards(1,0);
               }
               else {
                    deal_cards(0,1);
               }
          }
          else {
               switch (tbl->game) {
               case G_STUD5:
                    deal_cards(1,1);
                    break;
               case G_STUD7:
                    deal_cards(2,1);
                    break;
               default:
                    deal_cards(5,0);
                    break;
               }
          }
          set_phase(P_BET);
     }
}

void
deal_cards(                        /* deal so many cards to everyone         */
int down,                          /* face down                              */
int up)                            /* face up                                */
{
#ifdef GCWINNT
     int i,j,first,total,round,last;
#else
     int total,j,i,first,round,last;
#endif

     last=0;
     if (last_round() == (round=tbl->round+1)) {
          last=1;
     }
     total=down+up;
     i=first=first_active(tbl->dealer);
     for (j=0 ; j < total ; j++) {
          do {
               othhnd=handoff(i);
               othhnd->cards[othhnd->count++]=draw_card(j < down ? 1 : 0);
          } while ((i=next_active(i)) != first);
     }
     do {
          if (i >= 0) {
               if (round == 1) {
                    if (is_dealer(i)) {
                         prfmsg(UDEALC);
                    }
                    else {
                         prfmsg(DEALNG,player_name(tbl->dealer));
                    }
               }
               else {
                    if (is_dealer(i)) {
                         prfmsg(last ? UDLCDD : UDLCUP);
                    }
                    else {
                         prfmsg(last ? LSTCDD : DLACUP,player_name(tbl->dealer));
                    }
               }
               show_hand(handoff(i),i,1);
          }
     } while ((i=next_active(i)) != first);
}

int
last_round(void)                   /* number of betting rounds in this game  */
{
     switch (tbl->game) {
     case G_STUD5:
          return(4);
     case G_STUD7:
          return(5);
     default:
          return(2);
     }
}

/***************************************************************************
 *   The end of a round                                                    *
 ***************************************************************************/

void
settle_round(void)                 /* find the winner, and pay               */
{
#ifdef GCWINNT
     long bet,pot;
     int i,winner,number,dealer,points;
#else
     long pot,bet;
     int i,number,winner,dealer,points;
#endif
     struct hand *h;

     tbl->phase=P_SETTLE;
     i=tbl->first;
     do {
          turn_up(handoff(i));
     } while ((i=next_user(i)) != tbl->first);
     if (tbl->game == G_BLACK) {
          if (hands_left(1)) {
               show_everyone();
               dealer=bj_points(&tbl->hand,1,0);
               i=tbl->dealer;
               while ((i=next_active(i)) != tbl->dealer) {
                    h=handoff(i);
                    number=0;
                    do {
                         pick_hand(h,number);
                         if (h->count > 0) {
                              points=bj_points(h,1,0);
                              bet=h->bet;
                              if (is_blackjack(&tbl->hand)) {
                                   if (is_blackjack(h)) {
                                        give_chips(i,bet);
                                   }
                              }
                              else if (is_blackjack(h)) {
                                   give_chips(i,bet*2.5F);
                              }
                              else if (dealer > 21 || points > dealer) {
                                   give_chips(i,bet*2);
                              }
                              else if (points == dealer) {
                                   give_chips(i,bet);
                              }
                         }
                    } while (++number < h->nhands);
               }
          }
     }
     else {
          pot=tbl->pot;
          if (count_players(2,1,1) == 1) {
               winner=first_active(-1);
               if (tbl->phase == P_ANTE) {
                    pot=tbl->ante;
                    prfmsg(RETANT,chips_text(pot));
                    send_to(winner);
               }
               else {
                    prfmsg(PLWINS,player_name(winner));
                    send_table(winner,-1);
                    prfmsg(YOUWON,chips_text(pot));
                    send_to(winner);
               }
          }
          else {
               winner=best_hand(1);
               i=tbl->first;
               while (i >= 0) {
                    show_all_hands(i);
                    if (i == winner) {
                         prfmsg(YOUWON,chips_text(pot));
                    }
                    else {
                         prfmsg(WINNER,player_name(winner),
                                hand_text(handoff(winner)));
                    }
                    send_to(i);
                    i=next_user(i);
               }
          }
          give_chips(winner,pot);
     }
     end_round();
     drop_broke();
     if (regdemo) {
          clear_table(TKSPLY);
     }
     else {
          set_phase(P_PICK);
     }
}

void
end_round(void)
{
     tbl->pot=0;
     tbl->opened=0;
     tbl->round=0;
     tbl->flags&=~(T_ROUND+T_OPENRS+T_SHUFL);
}

void
check_house(void)                  /* may the house still play here?         */
{
     if (tbl->house && !house_may_play(!free_table(0),tbl->game)) {
          dismiss_house();
     }
}

void
check_ppvsap(void)                 /* leave poker to two or more players     */
{                                  /*   who play for credits (PPVSAP option) */
     if (tbl->house && tbl->game != G_BLACK && !free_table(0) &&
         count_players(1,0,1) > 1 && !ppvsap) {
          dismiss_house();
     }
}

void
dismiss_house(void)                /* the artificial player gets up          */
{
     if (is_dealer(-1)) {
          if (tbl->game == G_BLACK) {
               set_phase(P_CLOSED);
          }
          else {
               pass_deal();
          }
     }
     tell_table(rndint(AFCEX1,AFCEX2),tbl->house);
     tbl->house=NULL;
     reset_hand(&tbl->hand);
}

int
house_may_play(
int nreal,                         /* 1 = someone here plays for credits     */
int game)
{
     if (nreal == 0) {
          return(1);
     }
     if (!artpfr) {
          return(0);
     }
     if (!house_is_down()) {
          return(1);
     }
     if (game == G_BLACK && exclbj) {
          return(1);
     }
     return(0);
}

void
pass_deal(void)                    /* someone else becomes the dealer        */
{
     int i;

     if ((i=next_active(tbl->dealer)) != tbl->dealer) {
          new_dealer(i);
     }
     else {
          i=tbl->first;
          do {
               if (i != tbl->dealer && is_seated(i)) {
                    new_dealer(i);
                    break;
               }
          } while ((i=next_user(i)) != tbl->first);
     }
}

void
new_dealer(
int chan)
{
     prfmsg(PASSDU,player_name(tbl->dealer));
     send_to(chan);
     prfmsg(NEWDLR,player_name(chan));
     send_table(chan,tbl->dealer);
     tbl->dealer=chan;
}

/***************************************************************************
 *   Comparing and showing hands                                           *
 ***************************************************************************/

int
best_hand(                         /* channel of the best poker hand         */
int all)                           /* 1 = with the cards that are face down  */
{
#ifdef GCWINNT
     int i,best,first;
#else
     int i,first,best;
#endif
     struct hand *h;

     i=first=first_active(tbl->dealer);
     rank_hand(handoff(i),all);
     best=i;
     while ((i=next_active(i)) != first) {
          h=handoff(best);
          rank_hand(handoff(i),all);
          if (category > h->category) {
               best=i;
          }
          else if (category == h->category) {
               switch (category) {
               case H_TWOPR:
               case H_FULL:
                    if (paircard > h->pair) {
                         best=i;
                    }
                    else if (paircard == h->pair) {
                         if (seccard > h->second) {
                              best=i;
                         }
                         else if (seccard == h->second) {
                              if (better_cards(i,best,all)) {
                                   best=i;
                              }
                         }
                    }
                    break;
               case H_PAIR:
               case H_THREE:
               case H_FOUR:
                    if (paircard > h->pair) {
                         best=i;
                         break;
                    }
                    else if (paircard < h->pair) {
                         break;
                    }
               default:
                    if (better_cards(i,best,all)) {
                         best=i;
                    }
#ifdef GCWINNT
                    break;
#endif
               }
          }
     }
     return(best);
}

int
better_cards(                      /* are the other cards of one hand higher?*/
int chan,
int other,                         /*   than those of this one               */
int all)
{
#ifdef GCWINNT
     int i,j,rank,rank1,rank2;
#else
     int rank,i,j,rank1,rank2;
#endif
     struct hand *h2,*h1;

     h2=handoff(other);
     h1=handoff(chan);
     i=j=0;
     rank1=rank2=0;
     while (i < h1->count && j < h2->count) {
          while (i < h1->count) {
               if ((rank=h1->sorted[i++]) > 0 || all) {
                    rank=ACEHIGH(rank);
                    if (rank != h1->pair && rank != h1->second) {
                         rank1=rank;
                         break;
                    }
               }
          }
          while (j < h2->count) {
               if ((rank=h2->sorted[j++]) > 0 || all) {
                    rank=ACEHIGH(rank);
                    if (rank != h2->pair && rank != h2->second) {
                         rank2=rank;
                         break;
                    }
               }
          }
          if (rank1 > rank2) {
               return(1);
          }
          if (rank1 < rank2) {
               return(0);
          }
     }
     return(0);
}

void
show_hand_to_table(                /* to all but the one whose hand it is    */
struct hand *h,
int big)                           /* 1 = large cards, one hand only         */
{
     int i;

     i=tbl->first;
     do {
          if (i != h->user) {
               show_hand(h,i,big);
          }
     } while ((i=next_user(i)) != tbl->first);
}

void
show_cards_to_table(               /* the same, without the text             */
struct hand *h,
int big)
{
     int i;

     if (is_playing(h->user) && h->count) {
          i=tbl->first;
          do {
               if (i != h->user) {
                    draw_hand(h,i,0,big);
               }
          } while ((i=next_user(i)) != tbl->first);
     }
}

int
show_own_hand(void)
{
     return(show_hand(hnd,usrnum,1));
}

int                                /* returns 0 if he has no cards           */
show_hand(                         /* show a hand to a user                  */
struct hand *h,
int chan,
int big)
{
     int own,number,old;
     char *text;

     if (chan >= 0 && is_playing(h->user) && abs(h->count) > 0) {
          own=0;
          text="";
          if (h->user == chan) {
               own=1;
               rank_hand(h,0);
               text=hand_text(h);
          }
          rank_hand(h,own);
          if (!category && tbl->game != G_BLACK) {
               prfmsg(NOCSHW,player_name(h->user));
          }
          else {
               draw_hand(h,chan,own,big);
               if (tbl->game != G_BLACK || tbl->phase != P_SETTLE) {
                    tell_hand(h,own,text);
               }
               else {
                    old=h->cur;
                    number=0;
                    do {
                         pick_hand(h,number);
                         tell_hand(h,own,text);
                    } while (++number < h->nhands);
                    pick_hand(h,old);
               }
          }
          prf("");
          send_to(chan);
          return(1);
     }
     return(0);
}

void
tell_hand(                         /* say what a hand is worth               */
struct hand *h,
int own,                           /* 1 = to the player himself              */
char *open)                        /* what all others can see of it          */
{
#ifdef GCWINNT
     char *name,*text;
#else
     char *text,*name,*cards;
#endif
     int dealer,points,down;
     long bet;

     name=player_name(h->user);
     bet=h->bet;
     switch (tbl->game) {
     case G_BLACK:
          dealer=bj_points(&tbl->hand,1,0);
          points=bj_points(h,own,0);
          text=points_text(h);
          if (is_dealer(h->user)) {
               if (dealer > 21) {
                    prfmsg(OPLBST,dealer_name(h->user),text);
               }
               else if (cards_down(h)) {
                    prfmsg(BLJSHW,dealer_name(h->user),points);
               }
               else {
                    prfmsg(BLJOPH,dealer_name(h->user),text);
               }
          }
          else if (points > 21) {
               if (own) {
                    prfmsg(UBUSTED,text,name,chips_text(bet));
               }
               else {
                    prfmsg(OPLBST,name,text);
               }
          }
          else if (h->count < 0) {
               if (own) {
                    prfmsg(USURND,text,name,chips_text(bet));
               }
               else {
                    prfmsg(OSURND,name,text);
               }
          }
          else if (tbl->phase != P_SETTLE) {
               if (own) {
                    prfmsg(BLJTOT,text,name);
               }
               else if (cards_down(h)) {
                    prfmsg(BLJSHW,name,points);
               }
               else {
                    prfmsg(BLJOPH,name,text);
               }
          }
          else if (is_blackjack(h) && !is_blackjack(&tbl->hand)) {
               if (own) {
                    prfmsg(UWONBJ,text,name,chips_text(bet));
               }
               else {
                    prfmsg(OWONBJ,name,text);
               }
          }
          else if (dealer > 21 || points > dealer) {
               if (own) {
                    prfmsg(UWONBJ,text,name,chips_text(bet));
               }
               else {
                    prfmsg(OWONBJ,name,text);
               }
          }
          else if (points == dealer) {
               if (own) {
                    prfmsg(UTIEBJ,text,name,chips_text(bet));
               }
               else {
                    prfmsg(OTIEBJ,name,text);
               }
          }
          else {
               if (own) {
                    prfmsg(ULOSBJ,text,name,chips_text(bet));
               }
               else {
                    prfmsg(OLOSBJ,name,text);
               }
          }
          break;
     default:
          if (own) {
#ifdef GCWINNT
               text=hand_text(h);
               if ((down=cards_down(h)) > 0 && down != h->count &&
                   !sameas(text,open)) {
                    prfmsg(URSHOW,text,open,name);
#else
               cards=hand_text(h);
               if ((down=cards_down(h)) > 0 && down != h->count &&
                   !sameas(cards,open)) {
                    prfmsg(URSHOW,cards,open,name);
#endif
               }
               else {
#ifdef GCWINNT
                    prfmsg(YURANK,text,name);
#else
                    prfmsg(YURANK,cards,name);
#endif
               }
          }
          else {
               prfmsg(cards_down(h) ? OPLSHW : OPLHAS,name,hand_text(h));
          }
#ifdef GCWINNT
          break;
#endif
     }
}

void
draw_hand(                         /* draw the cards of a hand               */
struct hand *h,
int chan,                          /* for this channel                       */
int own,                           /* 1 = he may see the cards face down     */
int big)                           /* 1 = large cards                        */
{
     if (big == 1) {
          draw_big(h,chan,own);
     }
     else {
          draw_small(h,chan,own);
     }
}

void
draw_big(
struct hand *h,
int chan,
int own)
{
     int line,down;

     if (chan >= 0) {
          pick_symbols(chan);
          copy_cards(h);
          down=cards_down(h);
          prf("\x1B[0;1m\r");
          for (line=0 ; line < 6 ; line++) {
               draw_big_line(line,abs(h->count),down,own);
          }
          if (h->user == chan && tbl->phase == P_DISC && is_turn(h->user)) {
               prfmsg(INDENT);
               prfmsg(CRDNOS);
          }
          send_to(chan);
     }
}

/* the six lines of a large card: without ANSI, with ANSI */
int crdlin[2][6]={                 /* face up, or his own                */
     {LFPTASC,LFPVASC,LFPVASC,LFPMASC,LFPMASC,LFPBASC},
     {LFPTANS,LFPVANS,LFPVANS,LFPMANS,LFPMANS,LFPBANS}
};
int baklin[2][6]={                 /* face down                          */
     {LBPTASC,LBPMASC,LBPMASC,LBPMASC,LBPMASC,LBPBASC},
     {LBPTANS,LBPMANS,LBPMANS,LBPMANS,LBPMANS,LBPBANS}
};
int crdend[2][6]={                 /* the last card of the row           */
     {LFFTASC,LFFLASC,LFFLASC,LFFRASC,LFFRASC,LFFBASC},
     {LFFTANS,LFFLANS,LFFLANS,LFFRANS,LFFRANS,LFFBANS}
};
int bakend[2][6]={                 /* the last one of those face down    */
     {LBFTASC,LBFMASC,LBFMASC,LBFMASC,LBFMASC,LBFBASC},
     {LBFTANS,LBFMANS,LBFMANS,LBFMANS,LBFMANS,LBFBANS}
};

void
draw_big_line(                     /* one line of a row of large cards       */
int line,
int count,                         /* cards in the row                       */
int down,                          /* the first so many are face down        */
int own)
{
#ifdef GCWINNT
     int i;
#endif
     char *text;
#ifndef GCWINNT
     int i;
#endif

     prfmsg(INDENT);
     for (i=0 ; i < count ; i++) {
          switch (line) {
          case 1:
               text=rank_symbol(-(i+1));
               break;
          case 2:
               text=suit_symbol(-(i+1));
               break;
          case 3:
               text=suit_symbol(i+1);
               break;
          case 4:
               text=rank_symbol(i+1);
               break;
          default:
               text="";
               break;
          }
          if (i < down) {
               if (own) {
                    prfmsg(i < down-1 ? crdlin[useansi][line] :
                                        crdend[useansi][line],text);
               }
               else {
                    prfmsg(i < down-1 ? baklin[useansi][line] :
                                        bakend[useansi][line]);
               }
          }
          else {
               if (down > 0 && i == down) {
                    prfmsg(HLCSEP);
               }
               prfmsg(i < count-1 ? crdlin[useansi][line] :
                                    crdend[useansi][line],text);
          }
     }
     prf("\x1B[0;1m\r");
}

void
draw_small(                        /* two lines, with all of the split hands */
struct hand *h,
int chan,
int own)
{
     int i,count,number,old;

     if (chan >= 0) {
          old=h->cur;
          pick_symbols(chan);
          prf("\x1B[0;1m\r");
          number=0;
          do {
               pick_hand(h,number);
               copy_cards(h);
               count=abs(h->count);
               prfmsg(INDENT);
               for (i=0 ; i < count ; i++) {
                    if (shown[i] > 0 || own) {
                         prfmsg(useansi ? SCFANS : SCFASC,rank_symbol(i+1));
                    }
                    else {
                         prfmsg(useansi ? SCBANS : SCBASC);
                    }
               }
          } while (++number < h->nhands);
          prf("\x1B[0;1m\r");
          number=0;
          do {
               pick_hand(h,number);
               copy_cards(h);
               count=abs(h->count);
               prfmsg(INDENT);
               for (i=0 ; i < count ; i++) {
                    if (shown[i] > 0 || own) {
                         prfmsg(useansi ? SCFANS : SCFASC,suit_symbol(i+1));
                    }
                    else {
                         prfmsg(useansi ? SCBANS : SCBASC);
                    }
               }
          } while (++number < h->nhands);
          prf("\x1B[0;1m\r");
          if (h->user == chan && h->nhands > 1) {
               number=0;
               do {
                    pick_hand(h,number);
                    count=abs(h->count);
                    prfmsg(INDENT);
                    prfmsg(BJSBET,number+1,spr2("%ld",h->bet));
                    for (i=2 ; i < count ; i++) {
                         prfmsg(SCDSPC);
                    }
               } while (++number < h->nhands);
               prf("\x1B[0;1m\r");
          }
          send_to(chan);
          pick_hand(h,old);
     }
}

void
pick_symbols(                      /* what can this user's terminal show?    */
int chan)
{
     if (chan >= 0) {
          useansi=1;
          if (plroff(chan)->rec.ansi&A_OFF) {
               useansi=0;
          }
          useibm=1;
          if (!useansi || (plroff(chan)->rec.ansi&A_ICON)) {
               useibm=0;
          }
     }
}

char *ranksyms[]={
     "","A","2","3","4","5","6","7","8","9","10","J","Q","K"
};

char *
rank_symbol(                       /* the rank of a card, with its colour    */
int pos)                           /* 1-7, or <0 for the upper left corner   */
{
     int card,rank,suit,colour;

     card=shown[abs(pos)-1];
     rank=card_rank(card);
     suit=card_suit(card);
     colour=30;
     if (suit == 0 || suit == 2) {
          colour=31;
     }
     if (pos > 0) {
          return(spr2("%s\x1B[%dm%s",rank == 10 ? "" : " ",colour,
                      ranksyms[rank]));
     }
     else {
          return(spr2("\x1B[%dm%s%s",colour,ranksyms[rank],
                      rank == 10 ? "" : " "));
     }
}

char *suitsyms[]={"H","C","D","S"};
char *ibmsuits[]={"\x03","\x05","\x04","\x06"};

char *
suit_symbol(                       /* the same for its suit                  */
int pos)
{
     int card,suit,colour;

     card=shown[abs(pos)-1];
     suit=card_suit(card);
     colour=30;
     if (suit == 0 || suit == 2) {
          colour=31;
     }
     if (pos > 0) {
          return(spr2(" \x1B[%dm%s",colour,
                      useibm ? ibmsuits[suit] : suitsyms[suit]));
     }
     else {
          return(spr2("\x1B[%dm%s ",colour,
                      useibm ? ibmsuits[suit] : suitsyms[suit]));
     }
}

char *
hand_text(                         /* "a pair of queens"                     */
struct hand *h)
{
     switch (h->category) {
     case H_ROYAL:
          return(spr2("a royal flush"));
     case H_STFL:
          return(spr2("%s high straight flush",a_rank(h->high)));
     case H_FOUR:
          return(spr2("four %s",ranks_text(h->pair)));
     case H_FULL:
          return(spr2("a full house of %s and %s",ranks_text(h->pair),
                      ranks_text(h->second)));
     case H_FLUSH:
          return(spr2("a flush"));
     case H_STRT:
          return(spr2("%s high straight",a_rank(h->high)));
     case H_THREE:
          return(spr2("three %s",ranks_text(h->pair)));
     case H_TWOPR:
          return(spr2("a pair of %s and a pair of %s",ranks_text(h->pair),
                      ranks_text(h->second)));
     case H_PAIR:
          return(spr2("a pair of %s",ranks_text(h->pair)));
     case H_HIGH:
          return(spr2("%s for a high card",a_rank(h->high)));
     }
     return("");
}

char *
a_rank(                            /* "an ace"                               */
int rank)
{
     return(spr2("%s %s",(rank == 1 ? 14 : rank) == 14 || rank == 8 ? "an" :
                 "a",ranknames[rank]));
}

char *
ranks_text(                        /* "sixes"                                */
int rank)
{
     return(spr2("%s%s",ranknames[rank],rank == 6 ? "es" : "s"));
}

char *
card_text(                         /* "a queen of hearts"                    */
int card)
{
     return(spr2("%s of %s",a_rank(card_rank(card)),
                 suitnames[card_suit(card)]));
}

/***************************************************************************
 *   What a hand is worth                                                  *
 ***************************************************************************/

void
sort_cards(                        /* high cards first, an ace is the highest*/
int n,
int *cards)
{
#ifdef GCWINNT
     int i,j,card,rank1,rank2;
#else
     int j,i,rank2,rank1,card;
#endif

     for (i=0 ; i < n ; i++) {
          for (j=i+1 ; j < n ; j++) {
               rank1=card_rank(cards[i]);
               rank2=card_rank(cards[j]);
               if ((rank2 == 1 ? 14 : rank2) > (rank1 == 1 ? 14 : rank1)) {
                    card=cards[i];
                    cards[i]=cards[j];
                    cards[j]=card;
               }
          }
     }
}

void
rank_hand(                         /* set category, highcard, paircard, ...  */
struct hand *h,
int all)                           /* 1 = with the cards that are face down  */
{
#ifdef GCWINNT
     int card,n,high,i,j,k,same,most;
#else
     int i,k,n,down,swap,same,high,most,card,j;
#endif
     int ranks[MAXCRD],suits[MAXCRD],cards[MAXCRD];

     category=0;
     seccard=0;
     paircard=0;
     highcard=0;
     if (tbl->game == G_BLACK) {
          return;
     }
     n=h->count;
     movmem(h->cards,h->sorted,MAXCRD*sizeof(int));
     sort_cards(n,h->sorted);
     for (i=0 ; i < n ; i++) {
          for (j=i+1 ; j < n ; j++) {
               card=h->cards[i];
               k=h->cards[j];
               if (card > 0 && k < 0) {
                    h->cards[i]=k;
                    h->cards[j]=card;
               }
          }
     }
#ifdef GCWINNT
     k=cards_down(h);
     sort_cards(k,h->cards);
     sort_cards(n-k,h->cards+k);
#else
     down=cards_down(h);
     sort_cards(down,h->cards);
     sort_cards(n-down,h->cards+down);
#endif
     if (all) {
          for (i=0 ; i < n ; i++) {
               cards[i]=h->sorted[i];
          }
     }
     else {
#ifdef GCWINNT
          n-=k;
#else
          n-=down;
#endif
          for (i=0 ; i < n ; i++) {
#ifdef GCWINNT
               cards[i]=h->cards[k+i];
#else
               cards[i]=h->cards[down+i];
#endif
          }
     }
     for (i=0 ; i < n ; i++) {
          ranks[i]=ACEHIGH(cards[i]);
          suits[i]=card_suit(cards[i]);
     }
     switch (n) {
     case 1:
          category=H_HIGH;
          highcard=ranks[0];
     case 0:
          h->category=category;
          h->high=highcard;
          h->pair=paircard;
          h->second=seccard;
          return;
     }
     category=H_HIGH;
     most=1;
     for (i=0 ; i < n-1 ; i++) {
          if (ranks[i] == ranks[i+1]) {
               paircard=ranks[i];
               most++;
          }
          else if (most > 1) {
               break;
          }
     }
     switch (most) {
     case 2:
          category=H_PAIR;
          break;
     case 3:
          category=H_THREE;
          break;
     case 4:
          category=H_FOUR;
          break;
     }
     if (category == H_PAIR || category == H_THREE) {
          most=1;
          same=1;
          for (i=0 ; i < n-1 ; i++) {
               if (ranks[i] != paircard) {
                    if (ranks[i] == ranks[i+1]) {
                         if (++same > most) {
                              most=same;
                              seccard=ranks[i];
                              if (category == H_THREE) {
                                   break;
                              }
                         }
                    }
                    else {
                         same=1;
                    }
               }
          }
          if (most > 1) {
               switch (most) {
               case 2:
                    if (category == H_PAIR) {
                         category=H_TWOPR;
                    }
                    else {
                         category=H_FULL;
                    }
                    break;
               case 3:
                    if (category == H_PAIR) {
#ifdef GCWINNT
                         most=paircard;
#else
                         swap=paircard;
#endif
                         paircard=seccard;
#ifdef GCWINNT
                         seccard=most;
#else
                         seccard=swap;
#endif
                    }
                    category=H_FULL;
                    break;
               default:
                    category=H_FOUR;
                    paircard=seccard;
                    seccard=0;
                    break;
               }
          }
     }
     for (k=0 ; k < 4 && category < H_STFL ; k++) {
          if (longest_run(n,cards,&high,k) == 5) {
               category=H_STFL;
               if (high == 14) {
                    category=H_ROYAL;
               }
          }
     }
     if (category < H_STRT && longest_run(n,cards,&high,-1) == 5) {
          category=H_STRT;
     }
     if (category < H_FLUSH && most_of_suit(n,cards,NULL) >= 5) {
          category=H_FLUSH;
     }
     highcard=ranks[0];
     switch (category) {
     case H_STRT:
     case H_STFL:
     case H_ROYAL:
          highcard=high;
          break;
     case H_PAIR:
     case H_TWOPR:
     case H_THREE:
     case H_FULL:
     case H_FOUR:
          for (i=0 ; i < n ; i++) {
               if (ranks[i] != paircard && ranks[i] != seccard) {
                    highcard=ranks[i];
                    break;
               }
          }
          break;
     }
     h->category=category;
     h->high=highcard;
     h->pair=paircard;
     h->second=seccard;
}

int                                /* returns 5 for a straight               */
longest_run(                       /* most cards within five following ranks */
int n,
int *cards,
int *high,                         /* its high card goes here, or NULL       */
int suit)                          /* of this suit, or -1 = any              */
{
     int top,rank,found,best;

     best=0;
     for (top=14 ; top >= 5 && best < 5 ; top--) {
          found=0;
          for (rank=top ; rank > top-5 ; rank--) {
               if (holds_card(n,cards,rank,suit)) {
                    found++;
               }
          }
          if (found > best) {
               best=found;
               if (high) {
                    *high=top;
               }
          }
     }
     return(best);
}

int
holds_card(
int n,
int *cards,
int rank,
int suit)                          /* -1 = any suit                          */
{
     int i;

     for (i=0 ; i < n ; i++) {
          if (ACEHIGH(cards[i]) == (rank == 1 ? 14 : rank) &&
              (suit < 0 || card_suit(cards[i]) == suit)) {
               return(1);
          }
     }
     return(0);
}

int
most_of_suit(                      /* most cards of one suit                 */
int n,
int *cards,
int *suit)                         /* the suit goes here, or NULL            */
{
     int i,best,s;
     int counts[4];

     best=0;
     counts[0]=counts[1]=counts[2]=counts[3]=0;
     for (i=0 ; i < n ; i++) {
          s=card_suit(cards[i]);
          if (++counts[s] > best) {
               best=counts[s];
               if (suit) {
                    *suit=s;
               }
          }
     }
     return(best);
}

/***************************************************************************
 *   Turns and phases                                                      *
 ***************************************************************************/

void
start_turn(void)                   /* wait RSPTIM seconds for this user      */
{
#ifdef GCWINNT
     plr->timer=rsptim;
#else
     plr->timer=rspsec;
#endif
     tbl->flags|=T_WAIT;
     ask_turn();
}

void
ask_turn(void)                     /* tell the user what he is asked for     */
{
     switch (tbl->phase) {
     case P_REANTE:
     case P_ANTE:
          tell_user(ANTEUP,gamenames[tbl->game],chips_text(tbl->ante),usaptr);
          break;
     case P_BET:
          if (tbl->tocall > 0) {
               tell_user(YURBET,chips_text(tbl->tocall-hnd->staked),usaptr);
          }
          else {
               tell_user(UOPBET,usaptr);
          }
          break;
     case P_DISC:
          show_own_hand();
          tell_user(YOUDSC,usaptr);
          break;
     case P_BJBET:
          tell_user(BLJBET,gamenames[tbl->game],usaptr);
          break;
     case P_BJPLAY:
          show_hand(&tbl->hand,usrnum,1);
          show_hand(hnd,usrnum,1);
          ask_blackjack();
          break;
     }
}

void
ask_blackjack(void)                /* list what he can do with this hand     */
{
     int n;

     n=0;
     n+=may_surrender();
     n+=may_double();
     n+=may_split();
     prfmsg(PMTHOS);
     if (n > 0) {
          prfmsg(UCALSO);
          if (may_surrender()) {
               prfmsg(HSOSUR);
               if (--n > 0) {
                    prfmsg(n > 1 ? HSONXT : HSOFIN);
               }
          }
          if (may_double()) {
               prfmsg(HSODBD);
               if (--n > 0) {
                    prfmsg(HSOFIN);
               }
          }
          if (may_split()) {
               prfmsg(HSOSPL);
          }
          prfmsg(HSOEND);
     }
     prf("\r");
     send_to(usrnum);
}

void
set_phase(                         /* go on with the next part of the round  */
int phase)
{
     tbl->flags&=~T_WAIT;
     switch (tbl->phase=phase) {
     case P_PICK:
     case P_GAME:
     case P_SHUFL:
     case P_READY:
     case P_RESHUF:
     case P_BJDLR:
     case P_SETTLE:
          break;
     default:
          start_phase(0);
          break;
     }
}

void
start_phase(                       /* everyone gets a new turn               */
int newdeal)                       /* 1 = forget the bets on all hands too   */
{
     int i,chan;
     struct hand *h;

     chan=tbl->first;
     do {
          h=handoff(chan);
          h->staked=0;
          h->flags&=~S_ACTED;
          end_turn(chan);
          if (newdeal) {
               for (i=0 ; i < MAXHND ; i++) {
                    h->bets[i]=0;
               }
               h->bet=0;
          }
     } while ((chan=next_user(chan)) != tbl->first);
     tbl->tocall=0;
     tbl->raises=0;
     switch (tbl->phase) {
     case P_REANTE:
     case P_ANTE:
          tbl->turn=first_active(tbl->dealer);
          break;
     case P_BET:
          tbl->round++;
          if (tbl->game == G_STUD5 || tbl->game == G_STUD7) {
               tbl->opener=best_hand(0);
          }
     case P_DISC:
          tbl->turn=first_active(tbl->opener);
          break;
     default:
          tbl->turn=next_active(tbl->dealer);
          break;
     }
}

void
end_turn(
int chan)
{
     tbl->flags&=~T_WAIT;
     if (chan >= 0) {
          plroff(chan)->timer=0;
     }
}

/***************************************************************************
 *   Output                                                                *
 ***************************************************************************/

char *
chips_text(                        /* "100 chips"                            */
long chips)
{
     return(spr2("%ld chip%c",chips,chips == 1 ? '\0' : 's'));
}

void
tell_user(                         /* a message to the current user          */
int msg,...)
{
     va_list args;

     va_start(args,msg);
     vprfmsg(msg,args);
     send_to(usrnum);
}

void
tell_others(                       /*   to the others at his table           */
int msg,...)
{
     va_list args;

     if (!is_hidden(usrnum)) {
          va_start(args,msg);
          vprfmsg(msg,args);
          send_table(usrnum,-1);
     }
}

void
tell_table(                        /*   to all of them                       */
int msg,...)
{
     va_list args;

     va_start(args,msg);
     vprfmsg(msg,args);
     send_table(-1,-1);
}

void
send_to(                           /* send the output buffer to a channel    */
int chan)
{
     if (chan >= 0) {
          plroff(chan)->flags|=V_PROMPT;
          outprf(chan);
     }
     prfptr=prfbuf;
}

void
send_table(                        /*   or to all at the table but these two */
int chan,
int other)
{
     int i;

     for (i=tbl->first ; i >= 0 ; i=next_user(i)) {
          if (i != chan && i != other) {
               send_to(i);
          }
     }
     clrprf();
}

int
is_number(
char *s)
{
     char *p;

     for (p=s ; *p ; p++) {
          if (!isdigit(*p)) {
               break;
          }
     }
     return(p != s && *p == '\0');
}

/***************************************************************************
 *   What happens by itself                                                *
 ***************************************************************************/

void
drop_broke(void)                   /* players without chips have to get up   */
{
     int i,real;

     real=1;
     if (free_table(0)) {
          real=0;
     }
     for (i=tbl->first ; i >= 0 ; i=plroff(i)->next) {
          if (is_seated(i) && plroff(i)->chips <= 0 &&
              (!real || !otstcrd(i,1L,!gbldbt))) {
               reset_hand(handoff(i));
               prfmsg(STOODUP,player_name(i));
               send_table(i,-1);
               prfmsg(BCMSPC);
               send_to(i);
          }
     }
}

void
start_round(void)
{
     int i;

     i=tbl->first;
     do {
          clear_hand(handoff(i));
          if (is_seated(i)) {
               handoff(i)->flags|=S_INRND;
          }
     } while ((i=next_user(i)) != tbl->first);
     tbl->mood=rndint(0,3);
     tbl->flags|=T_ROUND;
}

void
tick_every_second(void)            /* time limits                            */
{
     int i;

     setmbk(casmb);
     for (i=0 ; i < nterms ; i++) {
          if (in_casino(i)) {
               select_user(i);
               if (in_lounge()) {
                    if (plr->flags&V_NOTE) {
                         plr->flags&=~V_NOTE;
                         tell_user(GOTOTB,numtbl-1);
                    }
               }
               else if (is_turn(usrnum) && --plr->timer == 0) {
                    switch (tbl->phase) {
                    case P_REANTE:
                    case P_ANTE:
                         tell_others(SITOUT,usaptr);
                         tell_user(ASMOUT);
                         hnd->flags&=~S_INRND;
                         break;
                    case P_BET:
                         if (tbl->tocall > 0) {
                              fold_hand(ASMFLD);
                         }
                         else {
                              tell_others(PASSES,usaptr);
                              tell_user(ASMPOP);
                         }
                         break;
                    case P_DISC:
                         tell_others(NOTDSC,usaptr);
                         tell_user(ASMNOC);
                         break;
                    case P_BJBET:
                         tell_others(SITOUT,usaptr);
                         tell_user(ASMNOP);
                         hnd->flags&=~S_INRND;
                         break;
                    case P_BJPLAY:
                         tell_others(OPLSTD,usaptr,points_text(hnd));
                         tell_user(ASMSTD);
                         next_hand();
                         break;
                    }
                    end_turn(usrnum);
               }
          }
     }
     send_prompts();
     rtkick(1,tick_every_second);
}

void
clear_table(                       /* send everyone to the lounge            */
int msg)                           /* and say this to them                   */
{
     int i;
     struct table *save;

     save=tbl;
     i=save->first;
     while (i >= 0) {
          select_user(i);
          i=plr->next;
          tell_user(msg);
          if (regdemo && msg == TKSPLY) {
               leave_casino();
               send_to(usrnum);
          }
          else {
               go_to_table(0);
          }
     }
     tbl=save;
     reset_table();
}

void
reset_table(void)                  /* nobody is here, and nothing happens    */
{
     int *deck;

     deck=tbl->deck;
     setmem(tbl,sizeof(struct table),0);
     tbl->deck=deck;
     tbl->dealer=-1;
     tbl->opener=-1;
     tbl->turn=-1;
     tbl->first=-1;
}

int
deck_is_low(void)                  /* time to shuffle the blackjack cards?   */
{
     if (tbl->left == tbl->ndecks*DECKSZ) {
          return(1);
     }
     if (count_players(1,1,1)*7 > tbl->left) {
          return(1);
     }
     return(0);
}

void
run_tables(void)                   /* every APRSPT seconds: all tables go on */
{
     int i;

     setmbk(casmb);
     for (i=1 ; i < numtbl ; i++) {
          tbl=tables+i;
          if (tbl->phase == P_PICK) {
               check_house();
               check_ppvsap();
          }
          if (count_players(0,1,1) > 0 && !count_players(1,0,1)) {
               if (tbl->house) {
                    tell_table(rndint(AFCEX1,AFCEX3),tbl->house);
               }
               clear_table(CLRTBL);
          }
          else if (in_round()) {
               switch (count_players(2,1,1)) {
               case 0:
                    set_phase(P_PICK);
                    break;
               case 1:
                    settle_round();
                    break;
               }
          }
          if (!(tbl->flags&T_WAIT)) {
               switch (tbl->phase) {
               case P_CLOSED:
                    break;
               case P_PICK:
                    end_round();
                    if (tbl->game == G_BLACK) {
                         tbl->opener=tbl->dealer;
                    }
                    else {
                         tbl->opener=next_active(tbl->opener);
                    }
                    start_phase(1);
                    if (tbl->dealer >= 0) {
                         prfmsg(YOUDLR,player_name(tbl->dealer));
                         send_to(tbl->dealer);
                         tbl->flags|=T_WAIT;
                         break;
                    }
                    if (tbl->game == G_BLACK) {
                         if (deck_is_low()) {
                              set_phase(P_SHUFL);
                         }
                         else {
                              start_round();
                              set_phase(P_BJBET);
                         }
                         break;
                    }
               case P_GAME:
                    if (house_picks_game()) {
                         break;
                    }
               case P_RESHUF:
                    if (tbl->dealer >= 0) {
                         prfmsg(YOUDLR,player_name(tbl->dealer));
                         send_to(tbl->dealer);
                         tbl->flags|=T_WAIT;
                         break;
                    }
               case P_SHUFL:
                    shuffle_deck();
                    tell_table(DLRSHF,tbl->house);
                    if (rndint(1,100) <= tbl->hurry+60) {
                         tbl->hurry=0;
                         if (tbl->game == G_BLACK) {
                              start_round();
                              set_phase(P_BJBET);
                         }
                         else if (tbl->phase == P_RESHUF) {
                              set_phase(P_REANTE);
                         }
                         else {
                              set_phase(P_READY);
                         }
#ifndef GCWINNT
                         break;
#endif
                    }
                    else {
                         tbl->hurry+=10;
                    }
                    break;
               case P_READY:
                    start_round();
                    set_phase(P_ANTE);
                    if (!tbl->ante) {
                         set_ante();
                    }
               case P_REANTE:
               case P_ANTE:
                    next_ante();
                    break;
               case P_DEAL:
                    deal_round();
                    break;
               case P_BET:
                    next_bet();
                    break;
               case P_DISC:
                    next_discard();
                    break;
               case P_BJBET:
                    next_bj_bet();
                    break;
               case P_BJPLAY:
                    next_bj_play();
                    break;
               case P_BJDLR:
                    dealer_plays();
                    break;
               case P_SETTLE:
                    settle_round();
#ifdef GCWINNT
                    break;
#endif
               }
          }
     }
     send_prompts();
     rtkick(aprspt,run_tables);
}

/***************************************************************************
 *   Small tests, and the other entry points of the module                 *
 ***************************************************************************/

int
count_casino(void)                 /* users in the casino, but the invisible */
{
     int i,n;

     n=0;
     for (i=0 ; i < nterms ; i++) {
#ifdef GCWINNT
          if (!(usroff(i)->flags&NOGLOB) && in_casino(i)) {
#else
          if (!(usroff(i)->flags&NOHDWE) && in_casino(i)) {
#endif
               n++;
          }
     }
     return(n);
}

int
is_dealer(
int chan)
{
     if (tbl->dealer == chan) {
          return(1);
     }
     return(0);
}

int
in_lounge(void)
{
     if (hnd->table == 0) {
          return(1);
     }
     return(0);
}

int
is_turn(
int chan)
{
     if (handoff(chan)->table > 0 && (tbl->flags&T_WAIT) &&
         tbl->turn == chan) {
          return(1);
     }
     return(0);
}

struct player *
plroff(                            /* work area of a channel                 */
int chan)
{
     if (chan < 0) {
          return(NULL);
     }
     return((struct player *)vdaoff(chan));
}

struct hand *
handoff(                           /* place of a channel, or of the house    */
int chan)
{
     if (chan < 0) {
          return(&tbl->hand);
     }
     return(&plroff(chan)->hand);
}

char *
txv_blackjack(void)                /* text variable: first blackjack table   */
{
     return(spr2("%d",bljtbl));
}

char *
txv_highest(void)                  /* text variable: the last table          */
{
     return(spr2("%d",numtbl-1));
}

void
cas_stsrou(void)                   /* channel status                         */
{
     setmbk(casmb);
     select_user(usrnum);
     switch (status) {
     case 240:
          switch (usrptr->substt) {
          case RDFILE:
               if (!showpage(&plr->fp)) {
                    enter_state(CASPMT);
                    send_to(usrnum);
               }
               break;
          default:
               dfsthn();
               break;
          }
          break;
     default:
          dfsthn();
          break;
     }
}

void
cas_mcurou(void)                   /* midnight cleanup                       */
{
     audit_house();
}

void
cas_huprou(void)                   /* the user hung up                       */
{
     if (usrptr->state == casstt) {
          setmbk(casmb);
          select_user(usrnum);
          closefile(&plr->fp);
          btuclo(usrnum);
          if (usrptr->substt == INGAME) {
               leave_casino();
               send_prompts();
          }
          clrprf();
     }
}

void
cas_finrou(void)                   /* the server shuts down                  */
{
     if (errcod) {
          audit_house();
     }
     clsmsg(casmb);
     dfaClose(casbb);
}
