/* Casino: generated from the local naming catalog. */
#include "L2.H"

/*
 * Open the Casino, load its options, and start the table timers.
 * Original address: 0002:0000.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds init__casino(void)
{
    register int room;
    casmb = (*(regcheck__core *)regcheck)(message_name_prefix, 3);
    stzcpy(casmod.descrp, gmdnam(text_logcas_mdf), 25);
    casstt = register_module(&casmod);
    register_textvar(text_logcas_bjt, (*(txv_blackjack__core *)txv_blackjack));
    register_textvar(text_logcas_htn, (*(txv_highest__core *)txv_highest));
    surchg = numopt(7, -32767, 32767);
    surstg = stgopt(8);
    hsepct = numopt(9, 0, 100);
    gbldbt = ynopt(10);
    cstpch = numopt(11, 0, 32767);
    if (regdemo)
        cstpch = 0;
    numfch = numopt(14, 0, 32767);
    houselost = 0;
    maxlos = lngopt(15, 0L, 1000000L);
    exclbj = ynopt(16);
    artpfr = ynopt(17);
    frcafp = ynopt(18);
    if (regdemo)
        frcafp = 1;
    numtbl = numopt(19, 1, 99) + 1;
    bljtbl = numopt(20, 1, 99);
    ndecks = numopt(21, 1, 8);
    maxppt = numopt(22, 1, 6);
    if (regdemo)
        maxppt = 2;
    maxabt = numopt(23, 0, 32767);
    betfct = numopt(24, 0, 32767);
    ulbrpg = ynopt(25);
    raslmt = numopt(26, 0, 32767);
    rspsec = numopt(27, 0, 32767);
    aprspt = numopt(28, 1, 32767);
    pmtinp = stgopt(29);
    pmtcmd = stgopt(30);
    logxch = ynopt(12);
    logwls = ynopt(13);
    ptsblj = stgopt(201);
    ptspts = stgopt(202);
    ptshnd = stgopt(203);
    load_actions();
    load_dealers();
    tables = (core_room far *)alczer(numtbl * sizeof(core_room));
    room = 0;
    if (room < numtbl)
        do
        {
            tbl = tables + room;
            tbl->deck = (int far *)alczer(ndecks * 52 * sizeof(int));
            (*(reset_table__core *)reset_table)();
            ++room;
        } while (room < numtbl);
    toprec = (core_player far *)alcmem(252);
    casbb = (char far *)opnbtv(text_logcas_dat, 252);
    dclvda(439);
    rtkick(1, (*(tick_every_second__core *)tick_every_second));
    rtkick(aprspt, (*(run_tables__core *)run_tables));
    (*(show_product_line__core *)show_product_line)();
}

/*
 * Select user.
 * Original address: 0002:031F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds select_user(int number)
{
    if (number < 0)
    {
        usrnum = number;
        plr = 0;
        hnd = (core_state far *)tbl->state;
    }
    else
    {
        curusr(number);
        plr = (core_player far *)vdaptr;
        hnd = (core_state far *)&plr->room;
        tbl = tables + hnd->table;
    }
}

/*
 * Load the action words and their two audience messages.
 * Original address: 0002:03A7.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds load_actions(void)
{
    register int message;
    register int item;
    char far *text;
    nactions = 0;
    for (message = 315; strlen(getmsg(message)); message += 3)
        ++nactions;
    actions = (core_message_item far *)alczer(nactions * sizeof(core_message_item));
    item = 0;
    message = 315;
    if (item < nactions)
        do
        {
            if (strlen(text = getmsg(message)))
            {
                stzcpy(actions[item].name, text, 13);
                actions[item].message = message + 1;
                actions[item].alternate = message + 2;
            }
            ++item;
            message += 3;
        } while (item < nactions);
}

/*
 * Load the names, genders, and skill levels of the house players.
 * Original address: 0002:0468.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds load_dealers(void)
{
    register int message;
    register int item;
    char far *text;
    ndealers = 0;
    for (message = 31; strlen(getmsg(message)); message += 3)
        ++ndealers;
    dealers = (core_option_item far *)alcmem(ndealers * sizeof(core_option_item));
    item = 0;
    message = 31;
    if (item < ndealers)
        do
        {
            if (strlen(text = getmsg(message)))
            {
                stzcpy(dealers[item].name, text, 16);
                dealers[item].key = chropt(message + 1);
                dealers[item].value = numopt(message + 2, 0, 9);
            }
            ++item;
            message += 3;
        } while (item < ndealers);
}

/*
 * Dispatch input for the current Casino state.
 * Original address: 0002:0541.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

int far _loadds cas_sttrou(void)
{
    setmbk(casmb);
    select_user(usrnum);
    if (((usrptr__core)usrptr)->flags & 16L)
    {
        (*(huprou__core *)cas_huprou)();
        return 0;
    }
    if (((usrptr__core)usrptr)->flags & 2L)
    {
        if (((usrptr__core)usrptr)->flags & 0x8000L)
        {
            switch (((usrptr__core)usrptr)->substate)
            {
            case 487:
                (*(closefile__core *)closefile)(&plr->instructions);
                enter_state(78);
                break;
            default:
                enter_state(((usrptr__core)usrptr)->substate);
                break;
            }
        }
        else
            enter_state(((usrptr__core)usrptr)->substate);
    }
    else
    {
        switch (((usrptr__core)usrptr)->substate)
        {
        case 487:
            btuclo(usrnum);
            (*(closefile__core *)closefile)(&plr->instructions);
            enter_state(78);
            break;
        case 486:
            game_command();
            break;
        default:
            do
            {
                bgncnc();
                if (margc == 0)
                {
                    switch (((usrptr__core)usrptr)->substate)
                    {
                    default:
                        if (plr->prompt != 0)
                        {
                            input[0] = plr->prompt;
                            input[1] = 0;
                            margv[0] = input;
                            margn[0] = input + 1;
                            margc = 1;
                            inplen = 1;
                            bgncnc();
                        }
                        else
                            enter_state(((usrptr__core)usrptr)->substate);
                        break;
                    }
                }
                else if (sameto(text_empty_variant2, nxtcmd))
                {
                    switch (((usrptr__core)usrptr)->substate)
                    {
                    case 78:
                        enter_state(77);
                        break;
                    default:
                        enter_state(((usrptr__core)usrptr)->substate);
                        break;
                    }
                    cncall();
                }
                else if (sameas(text_x, nxtcmd))
                {
                    switch (((usrptr__core)usrptr)->substate)
                    {
                    case 78:
                        prfmsg(83);
                        plr->flags |= 1;
                        break;
                    default:
                        enter_state(78);
                        break;
                    }
                    cncall();
                }
                else
                {
                    switch (((usrptr__core)usrptr)->substate)
                    {
                    case 0:
                        cncchr();
                        if (hasmkey(4))
                            plr->flags |= 2;
                        if (hasmkey(5))
                            plr->flags |= 4;
                        enter_state(77);
                        break;
                    case 78:
                        menu_command();
                        break;
                    default:
                        (*(fatalmsg__core *)fatalmsg)(text_sub_state_error);
                        break;
                    }
                }
            } while (!endcnc());
            break;
        }
    }
    prf(text_empty);
    (*(send_to__core *)send_to)(usrnum);
    send_prompts();
    return !(plr->flags & 1);
}

/*
 * Enter state.
 * Original address: 0002:0806.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds enter_state(int message)
{
    char far *saved;
    char far *last;
    char ch;
    saved = prfptr;
    switch (message)
    {
    case 77:
        prfmsg(message, (*(reglabel__core *)reglabel)(), ((today() >> 9) & 127) + 1980, surchg ? surstg : text_empty);
        message = 78;
        break;
    default:
        prfmsg(message);
        break;
    }
    ((usrptr__core)usrptr)->substate = message;
    plr->prompt = 0;
    if (prfptr > saved)
    {
        last = prfptr - 1;
        if (!(_ctype[(unsigned char)(ch = *last) + 1] & 1) && *last != ':' && *last != 8)
        {
            plr->prompt = ch;
            *last = 0;
        }
    }
}

/*
 * Menu command.
 * Original address: 0002:08F3.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds menu_command(void)
{
    int command;
    switch (command = cncchr())
    {
    case 'I':
        if (!(plr->instructions = (*(showopen__core *)showopen)(text_logcas_ins)))
            (*(msgreprompt__core *)msgreprompt)(314);
        else
            enter_state(487);
        break;
    case 'T':
        show_top_players();
        break;
    case 'P':
        setbtv((struct btvblk *)casbb);
        if (!obtbtv(plr, usaptr, 0, 5))
        {
            setmem(plr, 252, 0);
            movmem(usaptr, plr, 30);
            if (!(usaptr[0xd0] & 1))
                plr->display_flags |= 3;
            insbtv(plr);
        }
        enter_casino();
        break;
    default:
        (*(msgreprompt__core *)msgreprompt)(*nxtcmd == 0 ? 312 : 313, command);
        break;
    }
}

/*
 * Enter casino.
 * Original address: 0002:0A1E.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds enter_casino(void)
{
    if (regedition > 0 && (*(count_casino__core *)count_casino)() >= regedition)
    {
        prfmsg(86);
        enter_state(78);
    }
    else
    {
        ((usrptr__core)usrptr)->substate = 486;
        if ((plr->display_flags & 1) && (usaptr[0xd0] & 1))
            btucmd(usrnum, text_empty_variant3);
        (*(ansirstrxf__core *)ansirstrxf)();
        if (plr->flags & 4)
        {
            if (surchg)
            {
                ((usrptr__core)usrptr)->credits += surchg;
                prfmsg(84, surchg);
            }
            plr->chips = numfch;
            plr->flags |= 16;
            (*(tell_user__core *)tell_user)(87, usaptr);
        }
        else
            (*(tell_user__core *)tell_user)(88, usaptr);
        plr->flags &= ~8;
        hnd->table = -1;
        hnd->room = usrnum;
        (*(reset_hand__core *)reset_hand)(hnd);
        go_to_table(0);
        cncall();
    }
}

/*
 * Leave casino.
 * Original address: 0002:0B5B.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds leave_casino(void)
{
    if ((*(in_lounge__core *)in_lounge)())
        (*(tell_others__core *)tell_others)(90, usaptr);
    else
    {
        leave_table();
        (*(tell_others__core *)tell_others)(297, usaptr);
    }
    unlink_user();
    update_percentage();
    setbtv((struct btvblk *)casbb);
    getbtv(0, usaptr, 0, 5);
    updbtv(plr);
    stansi();
    rstrxf();
    (*(cash_in__core *)cash_in)();
    if (surchg)
    {
        ((usrptr__core)usrptr)->credits -= surchg;
        prfmsg(85);
    }
    enter_state(78);
}

/*
 * Leave table.
 * Original address: 0002:0C1D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds leave_table(void)
{
    if ((*(count_players__core *)count_players)(1, 1, 1) > 1)
    {
        if ((*(is_turn__core *)is_turn)(usrnum))
        {
            (*(end_turn__core *)end_turn)(usrnum);
            switch (tbl->status)
            {
            case 10:
            case 11:
                (*(fold_hand__core *)fold_hand)(0);
                break;
            }
            tbl->next_dealer = (*(next_active__core *)next_active)(usrnum);
        }
        if (tbl->dealer == usrnum)
            tbl->dealer = (*(last_active__core *)last_active)(usrnum);
        if ((*(is_dealer__core *)is_dealer)(usrnum))
            (*(pass_deal__core *)pass_deal)();
    }
}

/*
 * Unlink user.
 * Original address: 0002:0CDA.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds unlink_user(void)
{
    int far *link;
    link = &tbl->first_user;
    while (*link != usrnum)
        link = &(*(plroff__core *)plroff)(*link)->next_user;
    *link = plr->next_user;
    (*(reset_hand__core *)reset_hand)(hnd);
}

/*
 * Go to table.
 * Original address: 0002:0D40.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

void far _loadds go_to_table(int number)
{
    register int room;
    register int old_room;
    room = number;
    if ((old_room = hnd->table) >= 0)
    {
        if (!room)
        {
            (*(tell_others__core *)tell_others)(96, usaptr);
            (*(tell_user__core *)tell_user)(97);
        }
        else
        {
            (*(tell_others__core *)tell_others)(98, usaptr, room);
            (*(tell_user__core *)tell_user)(99, room);
        }
        if (old_room > 0)
            leave_table();
        unlink_user();
    }
    (*(reset_hand__core *)reset_hand)(hnd);
    hnd->table = room;
    tbl = tables + room;
    plr->next_user = tbl->first_user;
    tbl->first_user = usrnum;
    if ((*(in_lounge__core *)in_lounge)())
    {
        if (old_room >= 0)
            (*(tell_others__core *)tell_others)(108, usaptr);
        else
            (*(tell_others__core *)tell_others)(89, usaptr);
    }
    else if (sit_down())
        (*(tell_others__core *)tell_others)(138, usaptr);
    else
        (*(tell_others__core *)tell_others)(111, usaptr);
    (*(show_room__core *)show_room)();
}

/*
 * Sit down.
 * Original address: 0002:0E7D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

int far _loadds sit_down(void)
{
    hnd->flags &= ~1;
    if (((usrptr__core)usrptr)->flags & 0x4000L)
        (*(tell_user__core *)tell_user)(101);
    else if (plr->chips > 0)
    {
        if ((*(count_players__core *)count_players)(1, 1, 1) < maxppt)
        {
            if ((*(count_players__core *)count_players)(1, 1, 1) > 0)
            {
                if ((*(free_table__core *)free_table)(0) && (plr->flags & 8))
                    (*(tell_user__core *)tell_user)(105);
                else if (!(*(free_table__core *)free_table)(0) && !(plr->flags & 8))
                    (*(tell_user__core *)tell_user)(104);
                else
                {
                    hnd->flags |= 1;
                    if ((*(in_round__core *)in_round)())
                        (*(tell_user__core *)tell_user)(106);
                }
            }
            else
            {
                hnd->flags |= 1;
                if (frcafp)
                    (*(seat_house__core *)seat_house)();
                if (hnd->table < bljtbl)
                {
                    tbl->phase = 0;
                    tbl->banker = usrnum;
                    tbl->dealer = usrnum;
                    (*(new_deck__core *)new_deck)();
                    (*(set_phase__core *)set_phase)(1);
                }
                else
                {
                    tbl->phase = 4;
                    tbl->banker = -1;
                    tbl->dealer = -1;
                    if ((*(seat_house__core *)seat_house)())
                    {
                        (*(new_deck__core *)new_deck)();
                        (*(set_phase__core *)set_phase)(1);
                    }
                    else
                        (*(tell_user__core *)tell_user)(109);
                }
            }
        }
        else
            (*(tell_user__core *)tell_user)(107);
    }
    else
        (*(tell_user__core *)tell_user)(102);
    return (hnd->flags & 1) ? 1 : 0;
}

/*
 * Show top players.
 * Original address: 0002:0FF5.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds show_top_players(void)
{
    register int rank;
    setbtv((struct btvblk *)casbb);
    toprec->percentage = 0;
    if (!regdemo && qrybtv(&toprec->percentage, 1, 58))
    {
        rank = 0;
        qrybtv(0, 1, 63);
        prfmsg(80);
        do
        {
            gabbtv(toprec, absbtv(), 1);
            if (toprec->percentage == 0)
                break;
            prfmsg(rank == 0 ? 81 : 82, toprec,
                   (*(spr2__core *)spr2)(text_value, toprec->wins),
                   (*(spr2__core *)spr2)(text_value, toprec->losses),
                   (*(spr2__core *)spr2)(text_value_variant2, toprec->percentage));
        } while (qnpbtv(57) && ++rank < 10);
        enter_state(78);
    }
    else
        (*(msgreprompt__core *)msgreprompt)(79);
}

/*
 * Update percentage.
 * Original address: 0002:1139.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds update_percentage(void)
{
    double total;
    total = plr->wins + plr->losses;
    if (total > 0)
        plr->percentage = plr->wins / total * percent_scale;
    else
        plr->percentage = 0;
}

/*
 * Game command.
 * Original address: 0002:11B5.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds game_command(void)
{
    if (margc == 0)
    {
        (*(show_room__core *)show_room)();
        if ((*(is_turn__core *)is_turn)(usrnum))
            (*(ask_turn__core *)ask_turn)();
        else if ((*(is_dealer__core *)is_dealer)(usrnum) && (!(*(in_round__core *)in_round)() || tbl->status == 5))
        {
            if (!(tbl->flags & 2))
                (*(tell_user__core *)tell_user)(140, usaptr);
            else
                (*(tell_user__core *)tell_user)(149, gamenames[tbl->phase], usaptr);
        }
    }
    else if (((usrptr__core)usrptr)->width > 12)
        btuinj(usrnum, 1);
    else if (pfnlvl > 1)
    {
        if (((usrptr__core)usrptr)->width > 7)
            (*(tell_user__core *)tell_user)(310);
        else
            (*(tell_user__core *)tell_user)(311);
    }
    else if (!do_action() && !do_command() && may_talk(1))
    {
        if ((*(count_players__core *)count_players)(0, 1, 0) > 1)
        {
            rstrin();
            (*(tell_others__core *)tell_others)(117, usaptr, input);
            (*(tell_user__core *)tell_user)(118);
        }
        else
            (*(show_room__core *)show_room)();
    }
}

/*
 * Send prompts.
 * Original address: 0002:132A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

void far _loadds send_prompts(void)
{
    register int number;
    clrprf();
    for (number = 0; number < nterms; ++number)
    {
        if (in_casino(number) && (othplr->flags & 32))
        {
            othplr->flags &= ~32;
            prf(othplr->balance > 0 ? pmtcmd : pmtinp);
            outprf(number);
        }
    }
}

/*
 * Test membership in the casino.
 * Original address: 0002:1399.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

int far _loadds in_casino(int number)
{
    if (((user__core)user)[number].state == 6 &&
        ((user__core)user)[number].module == casstt &&
        ((user__core)user)[number].substate == 486)
    {
        othplr = (*(plroff__core *)plroff)(number);
        othhnd = (*(handoff__core *)handoff)(number);
        return 1;
    }
    return 0;
}

/*
 * Test whether the player may talk.
 * Original address: 0002:1410.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

int far _loadds may_talk(int report)
{
    if (!(plr->flags & 2))
    {
        if (report)
            (*(tell_user__core *)tell_user)(307);
        return 0;
    }
    if ((*(is_hidden__core *)is_hidden)(usrnum))
    {
        if (report)
            (*(tell_user__core *)tell_user)(306);
        return 0;
    }
    return 1;
}

/*
 * Do action.
 * Original address: 0002:1461.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

int far _loadds do_action(void)
{
    register int item;
    if (may_talk(0) && margc == 1)
    {
        for (item = 0; item < nactions; ++item)
        {
            if (sameas(margv[0], actions[item].name))
            {
                (*(tell_others__core *)tell_others)(actions[item].alternate, usaptr, possessive(usrnum));
                (*(tell_user__core *)tell_user)(actions[item].message);
                return 1;
            }
        }
    }
    return 0;
}

/*
 * Possessive.
 * Original address: 0002:151D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

char far *far _loadds possessive(int number)
{
    char gender;
    if (number < 0)
        gender = tbl->option->key;
    else
        gender = (*(uacoff__core *)uacoff)(number)[0xd5];
    return gender == 'M' ? text_his_prefix : text_her;
}

/*
 * Do command.
 * Original address: 0002:155F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

int far _loadds do_command(void)
{
    register int command;
    for (command = 0; command < 22; ++command)
    {
        if (sameas(margv[0], commands[command].name) ||
            (margv[0][0] == '/' && margv[0][1] &&
             sameto(margv[0] + 1, commands[command].name)))
        {
            return (*commands[command].handler)();
        }
    }
    return (*(play_turn__core *)play_turn)();
}

/*
 * Handle the HELP command.
 * Original address: 0002:15FB.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

int far _loadds cmd_help(void)
{
    register int item;
    register int selected;
    selected = 0;
    if (margc > 1)
    {
        for (item = 0; item < 20; ++item)
        {
            if (sameto(margv[1], helpitems[item].name))
            {
                selected = item;
                break;
            }
        }
    }
    (*(tell_user__core *)tell_user)(helpitems[selected].message, helpitems[selected].name);
    return 1;
}

/*
 * Handle the ANSI command.
 * Original address: 0002:1668.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O-e

#pragma option -O-c

#pragma option -O-g

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

#pragma option -O

#pragma option -O1

#pragma option -Z-

#pragma option -Oc

#pragma option -Og

int far _loadds cmd_ansi(void)
{
    register int message;
    message = 0;
    if (margc == 1)
        message = 91;
    else if (margc == 2)
    {
        if (sameas(margv[1], text_color))
            message = 92;
        else if (sameas(margv[1], text_on))
            message = 91;
        else if (sameas(margv[1], text_off))
            message = 93;
    }
    if (!message)
        return 0;
    plr->display_flags &= ~3;
    switch (message)
    {
    case 93:
        plr->display_flags |= 1;
        btucmd(usrnum, text_empty_variant3);
        break;
    case 92:
        plr->display_flags |= 2;
    default:
        btucmd(usrnum, text_empty_variant4);
        break;
    }
    (*(tell_user__core *)tell_user)(message);
    return 1;
}

/*
 * Handle the ANTE command.
 * Original address: 0002:174D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_ante(void)
{
    long amount;
    if ((*(is_dealer__commands *)is_dealer)(usrnum))
    {
        if ((*(in_round__commands *)in_round)())
        {
            (*(tell_user__commands *)tell_user)(0x98);
            return 1;
        }
        if (!(((tbl__commands)tbl)->flags & 2))
        {
            (*(tell_user__commands *)tell_user)(0xa7);
            return 1;
        }
        if (margc == 2 && (*(is_number__commands *)is_number)(margv[1]))
        {
            if ((*(count_players__commands *)count_players)(1, 1, 1) == 1)
            {
                (*(tell_user__commands *)tell_user)(0x6e);
                return 1;
            }
            if ((amount = (*(atol__commands *)atol)(margv[1])) > ((plr__commands)plr)->balance)
            {
                (*(tell_user__commands *)tell_user)(0xaa);
                return 1;
            }
            if (amount < 1L)
                goto invalid; /* Keep BC31 shared-tail layout (sic). */
            {
                if (maxabt > 0 && amount > (long)maxabt)
                {
                    (*(tell_user__commands *)tell_user)(0x97, (*(chips_text__commands *)chips_text)((long)maxabt));
                    return 1;
                }
                (*(start_round__commands *)start_round)();
                (*(set_phase__commands *)set_phase)(7);
                (*(place_bet__commands *)place_bet)(((tbl__commands)tbl)->wager = amount);
                (*(tell_others__commands *)tell_others)(0x107, ((usaptr__commands)usaptr), (*(chips_text__commands *)chips_text)(amount));
                (*(tell_user__commands *)tell_user)(0x108, (*(chips_text__commands *)chips_text)(amount));
                ((hnd__commands)hnd)->flags |= 4;
                return 1;
            }
        }
    invalid:
        (*(tell_user__commands *)tell_user)(0x96);
        return 1;
    }
    (*(tell_user__commands *)tell_user)(0x131);
    return 1;
}

/*
 * Handle the BUY command.
 * Original address: 0002:18E6.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_buy(void)
{
    long old_balance, amount, cost;
    if (!(((plr__commands)plr)->flags & 4))
    {
        (*(tell_user__commands *)tell_user)(0x134);
        return 1;
    }
    if ((((hnd__commands)hnd)->flags & 1) && (*(free_table__commands *)free_table)(0))
    {
        (*(tell_user__commands *)tell_user)(0x7f);
        return 1;
    }
    if (margc == 2 && (*(is_number__commands *)is_number)(margv[1]))
    {
        if (cstpch > 0)
        {
            amount = (*(atol__commands *)atol)(margv[1]);
            old_balance = ((plr__commands)plr)->balance;
            if (!(((plr__commands)plr)->flags & 8))
                old_balance = 0L;
            if (old_balance + amount > 0L)
            {
                if ((cost = amount * (long)cstpch) > 0L)
                {
                    if (!(*(odedcrd__commands *)odedcrd)(usrnum, cost, !gbldbt, 0))
                        goto insufficient; /* Keep BC31 shared-tail layout (sic). */
                    {
                        if (!(((plr__commands)plr)->flags & 8))
                            ((plr__commands)plr)->balance = 0L;
                        ((plr__commands)plr)->balance += amount;
                        ((plr__commands)plr)->flags |= 8;
                        (*(log_exchange__commands *)log_exchange)(0, amount);
                        (*(tell_others__commands *)tell_others)(0x83, ((usaptr__commands)usaptr), ((usaptr__commands)usaptr));
                        (*(tell_user__commands *)tell_user)(0x84, (*(chips_text__commands *)chips_text)(amount));
                    }
                    return 1;
                insufficient:
                    (*(tell_user__commands *)tell_user)(0x82, cstpch);
                    return 1;
                }
                (*(tell_user__commands *)tell_user)(0x80);
                return 1;
            }
            (*(tell_user__commands *)tell_user)(0x81);
            return 1;
        }
        (*(tell_user__commands *)tell_user)(0x7e);
        return 1;
    }
    (*(tell_user__commands *)tell_user)(0x7d, cstpch);
    return 1;
}

/*
 * Handle the CALL command.
 * Original address: 0002:1AD6.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_call(void)
{
    long amount;
    if (margc == 1)
    {
        if (!(*(is_turn__commands *)is_turn)(usrnum) || ((tbl__commands)tbl)->state != 10)
            goto bad; /* Keep BC31 shared-tail layout (sic). */
        if (!bet_ok(amount = ((tbl__commands)tbl)->pending - ((hnd__commands)hnd)->committed))
            goto done; /* Keep BC31 shared-tail layout (sic). */
        (*(tell_others__commands *)tell_others)(0x107, ((usaptr__commands)usaptr), (*(chips_text__commands *)chips_text)(amount));
        (*(tell_user__commands *)tell_user)(0x108, (*(chips_text__commands *)chips_text)(amount));
        (*(place_bet__commands *)place_bet)(amount);
        (*(end_turn__commands *)end_turn)(usrnum);
        goto done; /* Keep BC31 shared-tail layout (sic). */
    bad:
        (*(tell_user__commands *)tell_user)(0x135);
    done:
        return 1;
    }
    return 0;
}

/*
 * Handle the CARDS command.
 * Original address: 0002:1BBD.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_cards(void)
{
    register int who;
    char far *name;
    if (margc == 1)
    {
        if ((*(show_own_hand__commands *)show_own_hand)())
            return 1;
        (*(tell_user__commands *)tell_user)(0x122);
        return 1;
    }
    if ((*(sameas__commands *)sameas)(margv[1], text_all))
    {
        if (show_all_hands(usrnum))
            return 1;
        (*(tell_user__commands *)tell_user)(0x121);
        return 1;
    }
    (*(rstrin__commands *)rstrin)();
    name = 0;
    who = ((tbl__commands)tbl)->first;
    do
    {
        if ((*(is_seated__commands *)is_seated)(who))
        {
            if ((*(sameto__commands *)sameto)(margv[1], (*(player_name__commands *)player_name)(who)))
            {
            found:
                name = (*(player_name__commands *)player_name)(who);
                break;
            }
            if ((*(is_dealer__commands *)is_dealer)(who))
            {
                (*(sameas__commands *)sameas)(margv[1], text_dealer);
                if (_AX)
                    goto found; /* Keep BC31 shared-tail layout (sic). */
            }
        }
    } while ((who = (*(next_user__commands *)next_user)(who)) != ((tbl__commands)tbl)->first);
    if (!name)
        goto notfound; /* Keep BC31 shared-tail layout (sic). */
    if ((*(show_hand__commands *)show_hand)((*(handoff__commands *)handoff)(who), usrnum, 1))
        goto done; /* Keep BC31 shared-tail layout (sic). */
    (*(tell_user__commands *)tell_user)(0x123, name);
    goto done; /* Keep BC31 shared-tail layout (sic). */
notfound:
    (*(tell_user__commands *)tell_user)(0x130, margv[1]);
done:
    return 1;
}

/*
 * Show everyone.
 * Original address: 0002:1D11.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

void far _loadds show_everyone(void)
{
    register int i;
    i = ((tbl__commands)tbl)->first;
    do
    {
        show_all_hands(i);
    } while ((i = (*(next_user__commands *)next_user)(i)) != ((tbl__commands)tbl)->first);
}

/*
 * Show all hands.
 * Original address: 0002:1D3F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds show_all_hands(int who)
{
    register int sum;
    register int user;
    int first, i;
    user = who;
    sum = 0;
    first = i = (*(first_active__commands *)first_active)(((tbl__commands)tbl)->owner);
    do
    {
        if (i != user)
            sum += (*(show_hand__commands *)show_hand)((*(handoff__commands *)handoff)(i), user, 0);
    } while ((i = (*(next_active__commands *)next_active)(i)) != first);
    sum += (*(show_hand__commands *)show_hand)((*(handoff__commands *)handoff)(user), user, 0);
    return sum;
}

/*
 * Handle the CHIPS command.
 * Original address: 0002:1DB0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_chips(void)
{
    if (margc == 1)
    {
        (*(tell_user__commands *)tell_user)(0x78, (*(chips_text__commands *)chips_text)(((plr__commands)plr)->balance));
        return 1;
    }
    return 0;
}

/*
 * Handle the CREDITS command.
 * Original address: 0002:1DEE.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_credits(void)
{
    if (margc == 1)
    {
        if (((usaptr__commands)usaptr)->credits >= 0L)
            (*(tell_user__commands *)tell_user)(0x7b, (*(spr2__commands *)spr2)(text_value, ((usaptr__commands)usaptr)->credits));
        else
            (*(tell_user__commands *)tell_user)(0x7c, (*(spr2__commands *)spr2)(text_value, -((usaptr__commands)usaptr)->credits));
        if (((usrptr__commands)usrptr)->classptr->flags & 0x1000)
            (*(tell_user__commands *)tell_user)(0x7a);
        return 1;
    }
    return 0;
}

/*
 * Handle the EXIT command.
 * Original address: 0002:1EA2.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_exit(void)
{
    if (margc == 1)
    {
        if ((*(in_lounge__commands *)in_lounge)())
            leave_casino();
        else if ((*(strlen__commands *)strlen)(margv[0]) == 1 && ((hnd__commands)hnd)->balance > 0L)
            (*(tell_user__commands *)tell_user)(0x77);
        else
            (*(go_to_table__commands *)go_to_table)(0);
        return 1;
    }
    return 0;
}

/*
 * Handle the FOLD command.
 * Original address: 0002:1F0F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_fold(void)
{
    if (margc == 1)
    {
        if ((*(is_playing__commands *)is_playing)(usrnum) && ((tbl__commands)tbl)->kind != 4)
        {
            if ((*(is_turn__commands *)is_turn)(usrnum))
            {
                if ((_AX = ((tbl__commands)tbl)->state) == 10 || _AX == 11)
                {
                    fold_hand(0x10c);
                    (*(end_turn__commands *)end_turn)(usrnum);
                    goto done; /* Keep BC31 shared-tail layout (sic). */
                }
            }
            else
            {
                (*(tell_user__commands *)tell_user)(0xa0);
                goto done; /* Keep BC31 shared-tail layout (sic). */
            }
        }
        (*(tell_user__commands *)tell_user)(0x135);
    done:
        return 1;
    }
    return 0;
}

/*
 * Fold hand.
 * Original address: 0002:1F9A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

void far _loadds fold_hand(int message)
{
    register int msg;
    msg = message;
    (*(tell_others__commands *)tell_others)(0x10b, (*(player_name__commands *)player_name)(usrnum));
    if (usrnum >= 0 && msg > 0)
        (*(tell_user__commands *)tell_user)(msg);
    (*(clear_hand__commands *)clear_hand)(((hnd__commands)hnd));
    ((hnd__commands)hnd)->flags &= ~2;
}

/*
 * Handle the GAME command.
 * Original address: 0002:1FFA.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_game(void)
{
    if ((*(is_dealer__commands *)is_dealer)(usrnum))
    {
        if ((*(in_round__commands *)in_round)())
        {
            (*(tell_user__commands *)tell_user)(0x8e);
            return 1;
        }
        if (margc == 2)
        {
            if ((*(sameas__commands *)sameas)(margv[1], text_five_card))
            {
                (*(change_game__commands *)change_game)(0);
                return 1;
            }
            if ((*(sameas__commands *)sameas)(margv[1], text_fcs))
            {
                (*(change_game__commands *)change_game)(1);
                return 1;
            }
            if ((*(sameas__commands *)sameas)(margv[1], text_scs))
            {
                (*(change_game__commands *)change_game)(2);
                return 1;
            }
            if ((*(sameas__commands *)sameas)(margv[1], text_job))
            {
                (*(change_game__commands *)change_game)(3);
                return 1;
            }
        }
        (*(tell_user__commands *)tell_user)(0x8d);
        return 1;
    }
    (*(tell_user__commands *)tell_user)(0x131);
    return 1;
}

/*
 * Handle the PASS command.
 * Original address: 0002:20DA.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_pass(void)
{
    if (margc == 1)
    {
        if ((*(in_round__commands *)in_round)())
        {
            if ((*(is_turn__commands *)is_turn)(usrnum))
            {
                switch (((tbl__commands)tbl)->state)
                {
                case 6:
                case 7:
                case 8:
                    (*(tell_others__commands *)tell_others)(0xa1, ((usaptr__commands)usaptr));
                    (*(tell_user__commands *)tell_user)(0xa2);
                    ((hnd__commands)hnd)->flags &= ~2;
                advance:
                    (*(end_turn__commands *)end_turn)(usrnum);
                    goto done; /* Keep BC31 shared-tail layout (sic). */
                case 11:
                    (*(tell_others__commands *)tell_others)(0x117, ((usaptr__commands)usaptr));
                    (*(tell_user__commands *)tell_user)(0x118);
                    goto advance; /* Keep BC31 shared-tail layout (sic). */
                case 10:
                    if (((tbl__commands)tbl)->pending != 0L)
                        break;
                    (*(tell_others__commands *)tell_others)(0x105, ((usaptr__commands)usaptr));
                    (*(tell_user__commands *)tell_user)(0x106);
                    goto advance; /* Keep BC31 shared-tail layout (sic). */
                case 9:
                    (*(tell_user__commands *)tell_user)(0x135);
                    goto done; /* Keep BC31 shared-tail layout (sic). */
                }
            }
        }
        else
        {
            if (!(*(is_dealer__commands *)is_dealer)(usrnum))
                goto bad; /* Keep BC31 shared-tail layout (sic). */
            if ((((tbl__commands)tbl)->owner = (*(next_active__commands *)next_active)(usrnum)) == usrnum)
            {
                (*(tell_user__commands *)tell_user)(0x9c);
                goto done; /* Keep BC31 shared-tail layout (sic). */
            }
            (*(prfmsg__commands *)prfmsg)(0x9d, ((usaptr__commands)usaptr), (*(player_name__commands *)player_name)(((tbl__commands)tbl)->owner));
            (*(send_table__commands *)send_table)(usrnum, ((tbl__commands)tbl)->owner);
            (*(prfmsg__commands *)prfmsg)(0x9f, (*(player_name__commands *)player_name)(((tbl__commands)tbl)->owner));
            (*(send_table__commands *)send_table)(((tbl__commands)tbl)->owner, -1);
            if (((tbl__commands)tbl)->owner < 0)
            {
                (*(set_phase__commands *)set_phase)(2);
                goto done; /* Keep BC31 shared-tail layout (sic). */
            }
            (*(prfmsg__commands *)prfmsg)(0x9e, ((usaptr__commands)usaptr));
            (*(send_to__commands *)send_to)(((tbl__commands)tbl)->owner);
            (*(set_phase__commands *)set_phase)(1);
            goto done; /* Keep BC31 shared-tail layout (sic). */
        }
    bad:
        (*(tell_user__commands *)tell_user)(0x135);
    done:
        return 1;
    }
    return 0;
}

/*
 * Handle the PLAYERS command.
 * Original address: 0002:22E1.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_players(void)
{
    register int table;
    if (margc == 1)
    {
        for (othusn = 0, othusp = ((user__commands)user); othusn < nterms; ++othusn, ++othusp)
        {
            if (!(*(in_casino__commands *)in_casino)(othusn))
                continue;
            if (usrnum != othusn && (*(is_hidden__commands *)is_hidden)(othusn))
                continue;
            table = ((othhnd__commands)othhnd)->table;
            if ((_AX = table) == 0)
            {
                (*(prf__commands *)prf)(text_lounge_format, (*(uacoff__commands *)uacoff)(othusn));
            }
            else
            {
                (*(prf__commands *)prf)(text_value_table_value, (*(uacoff__commands *)uacoff)(othusn), table);
                if ((*(free_table__commands *)free_table)(table))
                    (*(prf__commands *)prf)(text_free);
                if (!(*(is_seated__commands *)is_seated)(othusn))
                    (*(prf__commands *)prf)(text_spectator);
                (*(prf__commands *)prf)(text_empty_variant5);
            }
        }
        (*(send_to__commands *)send_to)(usrnum);
        return 1;
    }
    return 0;
}

/*
 * Handle the POT command.
 * Original address: 0002:243C.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_pot(void)
{
    if (margc == 1)
    {
        if ((*(in_lounge__commands *)in_lounge)())
            (*(tell_user__commands *)tell_user)(0x135);
        else if (!(*(in_round__commands *)in_round)())
            (*(tell_user__commands *)tell_user)(0xa3);
        else if (((tbl__commands)tbl)->kind == 4)
            (*(tell_user__commands *)tell_user)(0xa4);
        else
            (*(tell_user__commands *)tell_user)(0xa5, (*(chips_text__commands *)chips_text)(((tbl__commands)tbl)->total));
        return 1;
    }
    return 0;
}

/*
 * Handle the SHUFFLE command.
 * Original address: 0002:24AC.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_shuffle(void)
{
    if (margc == 1)
    {
        if ((*(is_dealer__commands *)is_dealer)(usrnum))
        {
            if ((*(in_round__commands *)in_round)() && ((tbl__commands)tbl)->state != 5)
            {
                (*(tell_user__commands *)tell_user)(0x93);
                goto done; /* Keep BC31 shared-tail layout (sic). */
            }
            (*(shuffle_deck__commands *)shuffle_deck)();
            (*(tell_others__commands *)tell_others)(0x92, ((usaptr__commands)usaptr));
            (*(tell_user__commands *)tell_user)(0x94);
            if (((tbl__commands)tbl)->state == 5)
            {
                (*(set_phase__commands *)set_phase)(6);
                goto done; /* Keep BC31 shared-tail layout (sic). */
            }
            if ((*(count_players__commands *)count_players)(1, 1, 1) == 1)
            {
                if (!(*(seat_house__commands *)seat_house)())
                    goto done; /* Keep BC31 shared-tail layout (sic). */
                (*(tell_user__commands *)tell_user)(0x95, gamenames[((tbl__commands)tbl)->kind], ((usaptr__commands)usaptr));
                goto done; /* Keep BC31 shared-tail layout (sic). */
            }
            (*(tell_user__commands *)tell_user)(0x95, gamenames[((tbl__commands)tbl)->kind], ((usaptr__commands)usaptr));
            goto done; /* Keep BC31 shared-tail layout (sic). */
        }
        (*(tell_user__commands *)tell_user)(0x131);
    done:
        return 1;
    }
    return 0;
}

/*
 * Handle the SIT command.
 * Original address: 0002:25BC.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_sit(void)
{
    if (margc == 1)
    {
        if ((*(in_lounge__commands *)in_lounge)())
            (*(tell_user__commands *)tell_user)(0x64);
        else if (((hnd__commands)hnd)->flags & 1)
            (*(tell_user__commands *)tell_user)(0x88);
        else if (sit_down())
            (*(tell_others__commands *)tell_others)(0x8b, ((usaptr__commands)usaptr));
        return 1;
    }
    return 0;
}

/*
 * Handle the STATUS command.
 * Original address: 0002:261F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_status(void)
{
    if (((usrptr__commands)usrptr)->flags & 0x40L)
    {
        if (houselost > 0L)
            (*(tell_user__commands *)tell_user)(0x9a, (*(chips_text__commands *)chips_text)(houselost));
        else if (houselost < 0L)
            (*(tell_user__commands *)tell_user)(0x99, (*(chips_text__commands *)chips_text)(-houselost));
        else
            (*(tell_user__commands *)tell_user)(0x9b);
        return 1;
    }
    return 0;
}

/*
 * Handle the TABLE command.
 * Original address: 0002:26AB.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_table(void)
{
    register int table;
    volatile int last;
    if (margc == 2 && (*(is_number__commands *)is_number)(margv[1]))
    {
        if ((table = (int)(*(atol__commands *)atol)(margv[1])) > 0 && table < numtbl)
        {
            if (*(int far *)((char far *)((hnd__commands)hnd) + 2) == table)
            {
                (*(tell_user__commands *)tell_user)(0x87);
                return 1;
            }
            if (((plr__commands)plr)->balance == 0L && ((tables__commands)tables)[table].first < 0)
            {
                (*(tell_user__commands *)tell_user)(0x12a);
                return 1;
            }
            if (table >= bljtbl && (((plr__commands)plr)->flags & 8) && !(*(house_may_play__commands *)house_may_play)(1, 4))
            {
                (*(tell_user__commands *)tell_user)(0x6d);
                return 1;
            }
            (*(go_to_table__commands *)go_to_table)(table);
            return 1;
        }
        (*(tell_user__commands *)tell_user)(0x86, numtbl - 1);
        return 1;
    }
    last = numtbl - 1;
    (*(tell_user__commands *)tell_user)(0x85, last, bljtbl, _AX);
    return 1;
}

/*
 * Handle the TIME command.
 * Original address: 0002:27A7.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds cmd_time(void)
{
    if (margc == 1)
    {
        (*(tell_user__commands *)tell_user)(0x79, (*(time_text__commands *)time_text)(0x13), (*(weekday_text__commands *)weekday_text)(6), (*(date_text__commands *)date_text)(0x15));
        return 1;
    }
    return 0;
}

/*
 * Play turn.
 * Original address: 0002:27EB.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds play_turn(void)
{
    if ((*(is_turn__commands *)is_turn)(usrnum))
    {
        switch (((tbl__commands)tbl)->state)
        {
        case 11:
            return (*(discard_command__commands *)discard_command)();
        case 6:
        case 7:
        case 8:
        case 10:
            return bet_command();
        case 12:
            return (*(blackjack_command__commands *)blackjack_command)();
        }
    }
    return 0;
}

/*
 * Bet command.
 * Original address: 0002:2844.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds bet_command(void)
{
    long amount, call_amount;
    if (margc == 1 && (*(is_number__commands *)is_number)(margv[0]))
    {
        if (bet_ok(amount = (*(atol__commands *)atol)(margv[0])))
        {
            switch (((tbl__commands)tbl)->state)
            {
            case 6:
            case 7:
            call_wager:
                (*(tell_others__commands *)tell_others)(0x107, ((usaptr__commands)usaptr), (*(chips_text__commands *)chips_text)(amount));
                (*(tell_user__commands *)tell_user)(0x108, (*(chips_text__commands *)chips_text)(amount));
                break;
            case 8:
                (*(tell_others__commands *)tell_others)(0xb3, ((usaptr__commands)usaptr), (*(chips_text__commands *)chips_text)(amount));
                (*(tell_user__commands *)tell_user)(0xb4, (*(chips_text__commands *)chips_text)(amount));
                break;
            default:
                if (((tbl__commands)tbl)->pending > 0L)
                {
                    call_amount = ((tbl__commands)tbl)->pending - ((hnd__commands)hnd)->committed;
                    if (amount > call_amount)
                    {
                        if (raslmt > 0 && ++*(int far *)((char far *)((tbl__commands)tbl) + 0xfa) > raslmt)
                        {
                            --*(int far *)((char far *)((tbl__commands)tbl) + 0xfa);
                            (*(tell_user__commands *)tell_user)(0x111, raslmt);
                        handled:
                            return 1;
                        }
                        (*(tell_others__commands *)tell_others)(0x112, ((usaptr__commands)usaptr), (*(chips_text__commands *)chips_text)(call_amount), (*(chips_text__commands *)chips_text)(amount - call_amount));
                        (*(tell_user__commands *)tell_user)(0x113, (*(chips_text__commands *)chips_text)(call_amount), (*(chips_text__commands *)chips_text)(amount - call_amount));
                        (*(raise_bet__commands *)raise_bet)(amount - call_amount);
                        break;
                    }
                    goto call_wager; /* Keep BC31 shared-tail layout (sic). */
                }
                {
                    (*(tell_others__commands *)tell_others)(0x104, ((usaptr__commands)usaptr), (*(chips_text__commands *)chips_text)(amount));
                    (*(tell_user__commands *)tell_user)(0x108, (*(chips_text__commands *)chips_text)(amount));
                    (*(open_bet__commands *)open_bet)(amount);
                }
            }
            (*(place_bet__commands *)place_bet)(amount);
            (*(end_turn__commands *)end_turn)(usrnum);
            return 1;
        }
        goto handled; /* Keep BC31 shared-tail layout (sic). */
    }
    return 0;
}

/*
 * Bet ok.
 * Original address: 0002:2AE4.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds bet_ok(long amount)
{
    long call_amount;
    if (amount < 1L || amount > ((plr__commands)plr)->balance)
    {
        (*(tell_user__commands *)tell_user)(0xaa);
        return 0;
    }
    switch (((tbl__commands)tbl)->state)
    {
    case 6:
    case 7:
        if (amount == ((tbl__commands)tbl)->wager)
            return 1;
        (*(tell_user__commands *)tell_user)(0xa9, (*(chips_text__commands *)chips_text)(((tbl__commands)tbl)->wager));
        return 0;
    case 8:
        if (!over_limit(amount))
            return 1;
        (*(tell_user__commands *)tell_user)(0x10f, (*(chips_text__commands *)chips_text)((*(bet_limit__commands *)bet_limit)()));
        return 0;
    default:
        call_amount = ((tbl__commands)tbl)->pending - ((hnd__commands)hnd)->committed;
        if (amount < call_amount)
        {
            (*(tell_user__commands *)tell_user)(0x10e, (*(chips_text__commands *)chips_text)(call_amount));
            return 0;
        }
        if (amount > call_amount && over_limit(amount - call_amount))
        {
            (*(tell_user__commands *)tell_user)(0x110, (*(chips_text__commands *)chips_text)((*(bet_limit__commands *)bet_limit)()));
            return 0;
        }
    }
    return 1;
}

/*
 * Over limit.
 * Original address: 0002:2C3D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -a-

int far _loadds over_limit(long amount)
{
    long limit;
    if ((limit = (*(bet_limit__commands *)bet_limit)()) > 0L && amount > limit)
        return 1;
    return 0;
}

/*
 * Bet limit.
 * Original address: 0002:2C78.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

long far _loadds bet_limit(void)
{
    if (((tbl__cards)tbl)->wager || !ulbrpg)
    {
        if (((tbl__cards)tbl)->bank > 0)
        {
            if (betfct > 0)
                return ((tbl__cards)tbl)->bank * betfct;
        }
        else
            return maxabt;
    }
    return 0;
}

/*
 * Copy cards.
 * Original address: 0002:2CD9.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds copy_cards(cards_hand far *p)
{
    movmem(p->cards, copied_cards, 14);
}

/*
 * Discard command.
 * Original address: 0002:2CFE.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds discard_command(void)
{
    register int ch;
    register int count;
    char far *s;
    int bad;
    int max;
    int ace;
    count = 0;
    bad = 0;
    ace = 0;
    copy_cards(((hnd__cards)hnd));
    for (ch = 0; ch < ((hnd__cards)hnd)->count; ch++)
        if (card_rank(((int *)copied_cards)[ch]) == 1)
        {
            ace = 1;
            break;
        }
    rstrin();
    s = margv[0];
    while (!bad && *s)
    {
        switch (ch = *s)
        {
        case ' ':
        case ',':
            break;
        default:
            if (isdigit(ch))
            {
                ch += -'0';
                if (ch >= 1 && ch <= ((hnd__cards)hnd)->count)
                {
                    ((int *)copied_cards)[ch - 1] = 0;
                    count++;
                }
                else
                    bad = 1;
            }
            else
                return 0;
        }
        s++;
    }
    max = 3;
    for (ch = 0; ch < ((hnd__cards)hnd)->count; ch++)
        if (card_rank(((int *)copied_cards)[ch]) == 1)
        {
            max = 4;
            break;
        }
    if (bad)
        (*(tell_user__cards *)tell_user)(281);
    else if (count < 1)
        return 0;
    else if (count > max)
    {
        if (ace && count == 4)
            (*(tell_user__cards *)tell_user)(283);
        else
            (*(tell_user__cards *)tell_user)(282, ace ? 4 : 3);
    }
    else
    {
        (*(tell_others__cards *)tell_others)(284, usaptr, (*(spr2__cards *)spr2)(text_value_card_value, count, count > 1 ? 's' : 0));
        for (ch = 0; ch < ((hnd__cards)hnd)->count; ch++)
            if (((int *)copied_cards)[ch] == 0)
                ((hnd__cards)hnd)->cards[ch] = (*(draw_card__cards *)draw_card)(1);
        (*(end_turn__cards *)end_turn)(usrnum);
        (*(show_own_hand__cards *)show_own_hand)();
    }
    return 1;
}

/*
 * Test whether the player may surrender.
 * Original address: 0002:2EC3.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds may_surrender(void)
{
    return ((hnd__cards)hnd)->count == 2;
}

/*
 * Test whether the player may double.
 * Original address: 0002:2EDD.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds may_double(void)
{
    int total;
    return ((hnd__cards)hnd)->count == 2 && (((total = (*(bj_points__cards *)bj_points)(((hnd__cards)hnd), 1, 0)) >= 9 && total <= 11) || ((total = (*(bj_points__cards *)bj_points)(((hnd__cards)hnd), 1, 1)) >= 9 && total <= 11));
}

/*
 * Test whether the player may split.
 * Original address: 0002:2F37.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds may_split(void)
{
    int rank;
    return ((hnd__cards)hnd)->limit < 4 && ((hnd__cards)hnd)->count == 2 && ((rank = card_rank(((hnd__cards)hnd)->cards[0])) == card_rank(((hnd__cards)hnd)->cards[1]) && (rank != 1 || ((hnd__cards)hnd)->limit == 1));
}

/*
 * Blackjack command.
 * Original address: 0002:2F9E.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds blackjack_command(void)
{
    register int card;
    register int drawn;
    int other;
    int index;
    long amount;
    if (first_word_is(text_stand))
    {
        (*(tell_others__cards *)tell_others)(174, usaptr, (*(points_text__cards *)points_text)(((hnd__cards)hnd)));
        (*(tell_user__cards *)tell_user)(175, (*(points_text__cards *)points_text)(((hnd__cards)hnd)));
        next_hand();
    }
    else if (first_word_is(text_hit))
        take_hit();
    else if (first_word_is(text_surrender))
    {
        if (((hnd__cards)hnd)->count == 2)
        {
            (*(tell_others__cards *)tell_others)(196, usaptr, (*(points_text__cards *)points_text)(((hnd__cards)hnd)));
            (*(tell_user__cards *)tell_user)(195, (*(points_text__cards *)points_text)(((hnd__cards)hnd)), usaptr, (*(chips_text__cards *)chips_text)(((hnd__cards)hnd)->bet));
            (*(give_chips__cards *)give_chips)(usrnum, ((hnd__cards)hnd)->bet / 2);
            ((hnd__cards)hnd)->count = -((hnd__cards)hnd)->count;
            next_hand();
        }
        else
            (*(tell_user__cards *)tell_user)(194);
    }
    else if (first_word_is(text_split))
    {
        if (may_split())
        {
            if (((plr__cards)plr)->money >= (amount = ((hnd__cards)hnd)->bet))
            {
                index = ((hnd__cards)hnd)->cur;
                ((hnd__cards)hnd)->count = 1;
                card = ((hnd__cards)hnd)->cards[1];
                (*(pick_hand__cards *)pick_hand)(((hnd__cards)hnd), ((hnd__cards)hnd)->limit);
                ((hnd__cards)hnd)->count = 0;
                ((hnd__cards)hnd)->cards[((hnd__cards)hnd)->count++] = card;
                ((hnd__cards)hnd)->cards[((hnd__cards)hnd)->count++] = (other = (*(draw_card__cards *)draw_card)(0));
                (*(place_bet__cards *)place_bet)(amount);
                (*(pick_hand__cards *)pick_hand)(((hnd__cards)hnd), index);
                ((hnd__cards)hnd)->cards[((hnd__cards)hnd)->count++] = (drawn = (*(draw_card__cards *)draw_card)(0));
                ((hnd__cards)hnd)->limit++;
                (*(tell_others__cards *)tell_others)(200, usaptr, (*(chips_text__cards *)chips_text)(((hnd__cards)hnd)->bet), (*(card_text__cards *)card_text)(drawn), (*(card_text__cards *)card_text)(other));
                (*(show_cards_to_table__cards *)show_cards_to_table)(((hnd__cards)hnd), 0);
                (*(tell_user__cards *)tell_user)(199, (*(chips_text__cards *)chips_text)(((hnd__cards)hnd)->bet), (*(card_text__cards *)card_text)(drawn), (*(card_text__cards *)card_text)(other));
                if (card_rank(card) == 1)
                {
                    (*(show_hand__cards *)show_hand)(((hnd__cards)hnd), usrnum, 0);
                    ((hnd__cards)hnd)->flags |= 4;
                }
                (*(end_turn__cards *)end_turn)(usrnum);
            }
            else
                (*(tell_user__cards *)tell_user)(198);
        }
        else
            (*(tell_user__cards *)tell_user)(197);
    }
    else if (first_word_is(text_double))
    {
        if (margc == 2 && (amount = atol(margv[1])) > 0)
        {
            if (may_double())
            {
                if (((hnd__cards)hnd)->bet >= amount)
                {
                    if (((plr__cards)plr)->money >= amount)
                    {
                        (*(tell_others__cards *)tell_others)(189, usaptr, (*(chips_text__cards *)chips_text)(amount));
                        (*(tell_user__cards *)tell_user)(190, (*(chips_text__cards *)chips_text)(amount));
                        (*(place_bet__cards *)place_bet)(amount);
                        ((hnd__cards)hnd)->flags |= 8;
                        take_hit();
                    }
                    else
                        (*(tell_user__cards *)tell_user)(170);
                }
                else
                    (*(tell_user__cards *)tell_user)(191, (*(chips_text__cards *)chips_text)(((hnd__cards)hnd)->bet));
            }
            else
                (*(tell_user__cards *)tell_user)(192);
        }
        else
            (*(tell_user__cards *)tell_user)(193, (*(chips_text__cards *)chips_text)(((hnd__cards)hnd)->bet));
    }
    else
        return 0;
    return 1;
}

/*
 * Next hand.
 * Original address: 0002:3469.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds next_hand(void)
{
    int n;
    if ((n = ((hnd__cards)hnd)->cur + 1) < ((hnd__cards)hnd)->limit)
        (*(pick_hand__cards *)pick_hand)(((hnd__cards)hnd), n);
    else
        ((hnd__cards)hnd)->flags |= 4;
    (*(end_turn__cards *)end_turn)(usrnum);
}

/*
 * First word is.
 * Original address: 0002:34BB.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds first_word_is(char far *s)
{
    return strlen(margv[0]) >= 3 && sameto(margv[0], s);
}

/*
 * Take hit.
 * Original address: 0002:350B.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds take_hit(void)
{
    register int card;
    ((hnd__cards)hnd)->cards[((hnd__cards)hnd)->count++] = (card = (*(draw_card__cards *)draw_card)(0));
    if ((*(bj_points__cards *)bj_points)(((hnd__cards)hnd), 1, 0) > 21)
        ((hnd__cards)hnd)->count = -((hnd__cards)hnd)->count;
    (*(tell_others__cards *)tell_others)(176, usaptr, (*(card_text__cards *)card_text)(card));
    (*(show_hand_to_table__cards *)show_hand_to_table)(((hnd__cards)hnd), 1);
    (*(tell_user__cards *)tell_user)(177, (*(dealer_name__cards *)dealer_name)(((tbl__cards)tbl)->dealer), (*(card_text__cards *)card_text)(card));
    if (((hnd__cards)hnd)->count < 0)
    {
        (*(show_own_hand__cards *)show_own_hand)();
        next_hand();
    }
    else if ((((hnd__cards)hnd)->flags & 8) || ((hnd__cards)hnd)->count >= 7)
    {
        ((hnd__cards)hnd)->flags &= ~8;
        (*(show_own_hand__cards *)show_own_hand)();
        next_hand();
    }
    else
        (*(start_turn__cards *)start_turn)();
}

/*
 * Test membership in the round.
 * Original address: 0002:35FE.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds in_round(void)
{
    return (((tbl__cards)tbl)->roomflags & 8) ? 1 : 0;
}

/*
 * First active.
 * Original address: 0002:361A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds first_active(int n)
{
    register int current;
    register int first;
    first = n;
    current = first;
    do
    {
        if (in_round())
        {
            if (is_playing(current))
                return current;
        }
        else if (is_seated(current))
            return current;
    } while ((current = next_user(current)) != first);
    return first;
}

/*
 * Last active.
 * Original address: 0002:3660.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds last_active(int n)
{
    register int current;
    register int first;
    current = first = first_active(n);
    do
    {
        if (next_active(current) == first)
            break;
    } while ((current = next_user(current)) != first);
    return current;
}

/*
 * Next active.
 * Original address: 0002:3696.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds next_active(int n)
{
    return first_active(next_user(n));
}

/*
 * Next user.
 * Original address: 0002:36B1.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds next_user(int n)
{
    if (n < 0)
        return ((tbl__cards)tbl)->first;
    return (*(plroff__cards *)plroff)(n)->next;
}

/*
 * Test seated.
 * Original address: 0002:36DF.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds is_seated(int n)
{
    return ((*(handoff__cards *)handoff)(n)->flags & 1) ? 1 : 0;
}

/*
 * Test playing.
 * Original address: 0002:3708.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds is_playing(int n)
{
    return ((*(handoff__cards *)handoff)(n)->flags & 2) ? 1 : 0;
}

/*
 * Card rank.
 * Original address: 0002:3731.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds card_rank(int card)
{
    return (abs(card) - 1) % 13 + 1;
}

/*
 * Card suit.
 * Original address: 0002:374F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds card_suit(int card)
{
    int suit;
    if ((suit = (abs(card) - 1) / 13) < 0 || suit > 3)
        suit = 0;
    return suit;
}

/*
 * Change game.
 * Original address: 0002:3779.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds change_game(int game)
{
    register int g = game;
    if (((tbl__cards)tbl)->game == g)
        (*(tell_user__cards *)tell_user)(143);
    else
    {
        (*(tell_others__cards *)tell_others)(145, usaptr, gamenames[g]);
        (*(tell_user__cards *)tell_user)(144, gamenames[g]);
        ((tbl__cards)tbl)->game = g;
    }
}

/*
 * Shuffle deck.
 * Original address: 0002:37E4.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

void far _loadds shuffle_deck(void)
{
    register int i;
    int temp;
    int n;
    int j;
    clear_all_hands();
    count_deck();
    cut_deck();
    for (i = 0; i < (n = ((tbl__cards)tbl)->count); i++)
    {
        temp = ((tbl__cards)tbl)->deck[i];
        j = (*(rndint__cards *)rndint)(i, n - 1);
        ((tbl__cards)tbl)->deck[i] = ((tbl__cards)tbl)->deck[j];
        ((tbl__cards)tbl)->deck[j] = temp;
    }
    cut_deck();
    ((tbl__cards)tbl)->roomflags |= 2;
}

/*
 * Cut deck.
 * Original address: 0002:387F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -O1 -O-l -Om -O-c

void far _loadds cut_deck(void)
{
    register int half;
    register int i;
    int temp;
    half = ((tbl__cards)tbl)->count / 2;
    for (i = 0; i < half; i++)
    {
        temp = ((tbl__cards)tbl)->deck[i];
        ((tbl__cards)tbl)->deck[i] = ((tbl__cards)tbl)->deck[half + i];
        ((tbl__cards)tbl)->deck[half + i] = temp;
    }
}

/*
 * Count deck.
 * Original address: 0002:38F4.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -O1 -O-l -Om -O-c

#pragma option -Od -O1 -Z- -Oc

void far _loadds count_deck(void)
{
    ((tbl__cards)tbl)->decks = ((tbl__cards)tbl)->game == 4 ? ndecks : 1;
    ((tbl__cards)tbl)->count = ((tbl__cards)tbl)->decks * 52;
}

/*
 * Clear all hands.
 * Original address: 0002:3929.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -O1 -O-l -Om -O-c

#pragma option -Od -O1 -Z- -Oc

void far _loadds clear_all_hands(void)
{
    register int n;
    n = ((tbl__cards)tbl)->first;
    do
    {
        (*(clear_hand__cards *)clear_hand)((*(handoff__cards *)handoff)(n));
    } while ((n = next_user(n)) != ((tbl__cards)tbl)->first);
}

/*
 * Clear hand.
 * Original address: 0002:3960.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds clear_hand(house_hand far *p)
{
    register int i;
    for (i = 0; i < 4; i++)
    {
        p->counts[i] = 0;
        p->bets[i] = 0;
    }
    p->count = 0;
    p->bet = 0;
    p->limit = 1;
    pick_hand(p, 0);
}

/*
 * Pick hand.
 * Original address: 0002:39CC.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds pick_hand(house_hand far *p, int n)
{
    int offset;
    p->counts[p->cur] = p->count;
    p->bets[p->cur] = p->bet;
    p->count = p->counts[n];
    p->bet = p->bets[n];
    p->cards = (int far *)p->cardsets[n];
    p->marks = p->marksets[n];
    p->cur = n;
}

/*
 * Free table.
 * Original address: 0002:3A8A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds free_table(int n)
{
    register int i;
    register int ok = 1;
    house_room far *save = ((tbl__house)tbl);
    if (n > 0)
        (*(tbl__house *)&tbl) = ((tables__house)tables) + n;
    i = ((tbl__house)tbl)->first;
    do
    {
        if ((*(is_seated__house *)is_seated)(i) && i >= 0 && ((*(plroff__house *)plroff)(i)->flags & 8))
        {
            ok = 0;
            break;
        }
    } while ((i = (*(next_user__house *)next_user)(i)) != ((tbl__house)tbl)->first);
    (*(tbl__house *)&tbl) = save;
    return ok;
}

/*
 * House is down.
 * Original address: 0002:3B1B.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds house_is_down(void)
{
    return maxlos > 0 && houselost >= maxlos;
}

/*
 * Player name.
 * Original address: 0002:3B4F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds player_name(int n)
{
    if (n < 0)
        return ((tbl__house)tbl)->account;
    return (*(uacoff__house *)uacoff)(n);
}

/*
 * Dealer name.
 * Original address: 0002:3B77.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds dealer_name(int n)
{
    register int i = n;
    if ((*(is_dealer__house *)is_dealer)(i))
        return text_the_dealer;
    return player_name(i);
}

/*
 * Test hidden.
 * Original address: 0002:3BA0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds is_hidden(int n)
{
    register int i = n;
    return i >= 0 && !(*(is_seated__house *)is_seated)(i) && (user[i].flags & 0x4000L);
}

/*
 * Seat house.
 * Original address: 0002:3BE3.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds seat_house(void)
{
    if (((tbl__house)tbl)->account)
        return 1;
    if (ndealers > 0 && count_players(1, 1, 1) < maxppt && (*(house_may_play__house *)house_may_play)(!free_table(0), ((tbl__house)tbl)->game))
    {
        ((tbl__house)tbl)->account = ((dealers__house)dealers) + 19 * (*(rndint__house *)rndint)(0, ndealers - 1);
        reset_hand(&(*(tbl__house *)&tbl)->hand);
        (*(handoff__house *)handoff)(-1)->table = ((hnd__house)hnd)->table;
        (*(handoff__house *)handoff)(-1)->user = -1;
        (*(handoff__house *)handoff)(-1)->flags |= 1;
        (*(tell_table__house *)tell_table)(138, ((tbl__house)tbl)->account);
        return 1;
    }
    return 0;
}

/*
 * New deck.
 * Original address: 0002:3CD6.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds new_deck(void)
{
    register int i, j;
    count_deck();
    for (i = 0; i < ((tbl__house)tbl)->decks; i++)
        for (j = 0; j < 52; j++)
            ((tbl__house)tbl)->deck[i * 52 + j] = j + 1;
}

/*
 * Draw card.
 * Original address: 0002:3D12.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds draw_card(int negative)
{
    register int card = ((tbl__house)tbl)->deck[--(*(tbl__house *)&tbl)->count];
    if (negative)
        card = -card;
    return card;
}

/*
 * Reset hand.
 * Original address: 0002:3D47.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds reset_hand(house_hand far *p)
{
    int b = p->table;
    int a = p->user;
    setmem(p, 172, 0);
    p->table = b;
    p->user = a;
    pick_hand(p, 0);
}

/*
 * Show room.
 * Original address: 0002:3D9C.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds show_room(void)
{
    register int i;
    register int count;
    int number = 0;
    if ((count = count_players(0, 1, 0) - 1) > 0)
    {
        prfmsg(112, whereabouts(usrnum));
        if (in_round())
            prfmsg(114, gamenames[((tbl__house)tbl)->game]);
        else if (!(*(in_lounge__house *)in_lounge)())
            prfmsg(115);
        i = ((tbl__house)tbl)->first;
        do
        {
            if (i != usrnum && !is_hidden(i) && (i >= 0 || ((tbl__house)tbl)->account))
            {
                prf(player_name(i));
                if (!(*(in_lounge__house *)in_lounge)())
                {
                    if ((*(is_dealer__house *)is_dealer)(i))
                        prf(text_dealer_alt);
                    else if (!(*(is_seated__house *)is_seated)(i))
                        prf(text_spectator);
                }
                list_separator(++number, count);
            }
        } while ((i = (*(next_user__house *)next_user)(i)) != ((tbl__house)tbl)->first);
        prf(text_value_here, count > 1 ? text_are : text_is);
    }
    else
        prfmsg(113, whereabouts(usrnum));
    prfmsg(116);
    (*(send_to__house *)send_to)(usrnum);
}

/*
 * Whereabouts.
 * Original address: 0002:3F09.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds whereabouts(int n)
{
    register int i = n;
    if (!(*(handoff__house *)handoff)(i)->table)
        return text_in_the_lounge;
    return (*(spr2__house *)spr2)(text_table_location, (*(is_seated__house *)is_seated)(i) ? text_sitting : text_standing, (*(handoff__house *)handoff)(i)->table);
}

/*
 * Count players.
 * Original address: 0002:3F66.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds count_players(int kind, int include_negative, int include_hidden)
{
    register int count = 0;
    register int i = ((tbl__house)tbl)->first;
    do
    {
        if (include_negative || i >= 0)
        {
            switch (kind)
            {
            case 1:
                if ((*(is_seated__house *)is_seated)(i))
                    count++;
                break;
            case 2:
                if ((*(is_playing__house *)is_playing)(i))
                    count++;
                break;
            default:
                if (i < 0)
                {
                    if (((tbl__house)tbl)->account)
                        count++;
                }
                else if (include_hidden || !is_hidden(i))
                    count++;
            }
        }
    } while ((i = (*(next_user__house *)next_user)(i)) != ((tbl__house)tbl)->first);
    return count;
}

/*
 * List separator.
 * Original address: 0002:3FEC.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds list_separator(int number, int count)
{
    if (number == count - 1)
        prf(text_name_format, count == 2 ? text_and : text_and_variant2);
    else if (number != count)
        prf(text_empty_variant7);
}

/*
 * Cash in.
 * Original address: 0002:4036.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds cash_in(void)
{
    long amount;
    if (((plr__house)plr)->money > 0 && (((plr__house)plr)->flags & 8))
    {
        amount = ((plr__house)plr)->money * cstpch;
        (*(crdusr__house *)crdusr)(usaptr, (*(l2as__house *)l2as)(amount), 0, 1);
        log_exchange(1, ((plr__house)plr)->money);
        prfmsg(94, (*(chips_text__house *)chips_text)(((plr__house)plr)->money), (*(spr2__house *)spr2)(text_value, amount));
        ((plr__house)plr)->money = 0;
        ((plr__house)plr)->flags &= ~8;
    }
}

/*
 * Log exchange.
 * Original address: 0002:4125.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds log_exchange(int add, long amount)
{
    char far *text;
    long credits;
    if (logxch)
    {
        credits = amount * cstpch;
        if (add)
            text = (*(spr2__house *)spr2)(text_cas_arg_chips_arg, amount, credits);
        else
            text = (*(spr2__house *)spr2)(text_cas_arg_creds_arg, credits, amount);
        shocst(text, text_user_id_value, usaptr);
    }
}

/*
 * Audit house.
 * Original address: 0002:41A9.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds audit_house(void)
{
    if (cstpch > 0 && logwls)
    {
        if (houselost > 0)
            audit_line((*(spr2__house *)spr2)(text_house_paid_arg, houselost * cstpch));
        else if (houselost < 0)
            audit_line((*(spr2__house *)spr2)(text_house_took_arg, (houselost < 0 ? -houselost : houselost) * cstpch));
        else
            audit_line(text_house_is_even);
    }
}

/*
 * Audit line.
 * Original address: 0002:4253.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds audit_line(char far *text)
{
    usrnum = -1;
    shocst(text_cas_house_status, text);
}

/*
 * Choose an opening bet, call, raise, or fold for the house.
 * Original address: 0002:427D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds house_bets(int opening)
{
    register int decision;
    register int count;
    int round, delta, skill, game;
    long amount = 0;
    long available = ((tbl__house)tbl)->total - ((hnd__house)hnd)->wager;
    char saved[14];
    count = ((hnd__house)hnd)->count;
    skill = *(int far *)(((tbl__house)tbl)->account + 17);
    round = ((tbl__house)tbl)->round;
    delta = (*(last_round__house *)last_round)() - round;
    switch (game = ((tbl__house)tbl)->game)
    {
    case 1:
    case 2:
        if (!delta)
        {
            movmem(((hnd__house)hnd)->cards, saved, 14);
            (*(turn_up__house *)turn_up)(((hnd__house)hnd));
            decision = (*(best_hand__house *)best_hand)(0);
            movmem(saved, ((hnd__house)hnd)->cards, 14);
            break;
        }
    default:
        decision = usrnum;
    }
    (*(rank_hand__house *)rank_hand)(((hnd__house)hnd), 1);
    if (opening)
    {
        decision = 0;
        if (((tbl__house)tbl)->owner == usrnum)
        {
            if (category > 1 || (*(rndint__house *)rndint)(1, 100) <= highcard * 5)
                decision = 1;
        }
        else if ((*(rndint__house *)rndint)(1, 100) <= category * 25 + paircard * 5)
            decision = 1;
        if (decision)
        {
            switch (category + ((*(rndint__house *)rndint)(1, 100) <= 10))
            {
            case 1:
            case 2:
                if ((amount = ((tbl__house)tbl)->lowbet) < 0)
                    amount = ((tbl__house)tbl)->bank;
                break;
            case 3:
            case 4:
                if ((amount = ((tbl__house)tbl)->midbet) < 0)
                    amount = ((tbl__house)tbl)->bank << 1;
                break;
            default:
                if ((amount = ((tbl__house)tbl)->highbet) < 0)
                    amount = ((tbl__house)tbl)->bank << 2;
            }
        }
    }
    else if (decision == usrnum)
    {
        switch (category)
        {
        case 2:
            if (!delta && (*(rndint__house *)rndint)(1, 100) > paircard * 15)
                break;
            amount = house_amount();
            break;
        case 1:
            decision = highcard < 10 ? 10 : 25;
            if (game == 1 || game == 2)
            {
                decision *= 2;
                decision += abs((*(last_round__house *)last_round)() - count) * decision;
            }
            if (delta && (*(rndint__house *)rndint)(1, 100) <= skill * 10 + 5)
            {
                if ((*(most_of_suit__house *)most_of_suit)(count, ((hnd__house)hnd)->cards, 0, 0) >= (count > 4 ? 4 : count))
                    decision += 25;
                if ((*(longest_run__house *)longest_run)(count, ((hnd__house)hnd)->cards, 0, 0, -1) >= (count > 4 ? 4 : count))
                    decision += 25;
            }
            if ((*(rndint__house *)rndint)(1, 100) <= decision || (delta && (game == 0 || game == 3)))
                amount = house_amount();
            break;
        default:
            amount = house_amount();
        }
    }
    if (amount > 0)
    {
        if (amount > available && amount % 5)
            amount += 5 - amount % 5;
        if (over_limit(amount - available))
            amount = available + bet_limit();
        if (opening)
        {
            (*(tell_others__house *)tell_others)(260, ((tbl__house)tbl)->account, (*(chips_text__house *)chips_text)(amount));
            (*(open_bet__house *)open_bet)(amount);
        }
        else
        {
            if (amount > available && raslmt > 0 && ++(*(tbl__house *)&tbl)->raises > raslmt)
            {
                --(*(tbl__house *)&tbl)->raises;
                amount = available;
            }
            if (amount > available)
            {
                (*(tell_others__house *)tell_others)(274, ((tbl__house)tbl)->account, (*(chips_text__house *)chips_text)(available), (*(chips_text__house *)chips_text)(amount - available));
                (*(raise_bet__house *)raise_bet)(amount - available);
            }
            else
                (*(tell_others__house *)tell_others)(263, ((tbl__house)tbl)->account, (*(chips_text__house *)chips_text)(amount));
        }
        (*(place_bet__house *)place_bet)(amount);
    }
    else if (opening)
        (*(tell_others__house *)tell_others)(261, ((tbl__house)tbl)->account);
    else
        fold_hand(0);
}

/*
 * House amount.
 * Original address: 0002:47AB.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

long far _loadds house_amount(void)
{
    register int round = ((tbl__house)tbl)->round;
    register int delta = (*(last_round__house *)last_round)() - round;
    long total = ((tbl__house)tbl)->total - ((hnd__house)hnd)->wager;
    long extra = 0;
    register int mode = ((tbl__house)tbl)->mode;
    if (category > 1 && (mode == 0 || mode == 1 || (mode == 2 && round > 1) || (mode == 3 && (*(last_round__house *)last_round)() == round)) && (*(rndint__house *)rndint)(1, 100) <= category * 15 - delta * 20)
    {
        switch (category)
        {
        case 2:
            if ((extra = ((tbl__house)tbl)->small) <= 0)
                extra = total / 2;
            break;
        case 3:
        case 4:
            if ((extra = ((tbl__house)tbl)->medium) <= 0)
                extra = total;
            break;
        default:
            if ((extra = ((tbl__house)tbl)->large) <= 0)
                extra = total << 1;
        }
        if ((*(rndint__house *)rndint)(1, 100) <= ((category + 1) / 2) * 10 - delta * 5)
            extra *= 2;
    }
    return total + extra;
}

/*
 * House picks game.
 * Original address: 0002:4939.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

int far _loadds house_picks_game(void)
{
    register int game;
    (*(set_phase__house *)set_phase)(3);
    if ((*(rndint__house *)rndint)(0, 5) == 0 && (game = (*(rndint__house *)rndint)(0, 3)) != ((tbl__house)tbl)->game)
    {
        ((tbl__house)tbl)->game = game;
        (*(tell_table__house *)tell_table)(145, ((tbl__house)tbl)->account, gamenames[game]);
        return 1;
    }
    return 0;
}

/*
 * Set ante.
 * Original address: 0002:49A2.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

void far _loadds set_ante(void)
{
    ((tbl__house)tbl)->bank = (average_chips() + 50) / 100;
    if (((tbl__house)tbl)->bank % 5)
        ((tbl__house)tbl)->bank += 5 - ((tbl__house)tbl)->bank % 5;
    if (((tbl__house)tbl)->bank < 1)
        ((tbl__house)tbl)->bank = 1;
    else if (((tbl__house)tbl)->bank > bet_limit())
        ((tbl__house)tbl)->bank = bet_limit();
}

/*
 * Average chips.
 * Original address: 0002:4A6D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -Od -O1 -Z- -Oc

long far _loadds average_chips(void)
{
    register int i;
    register int count = 0;
    long sum = 0;
    i = ((tbl__house)tbl)->first;
    do
    {
        if (i >= 0 && (*(is_seated__house *)is_seated)(i))
        {
            sum += (*(plroff__house *)plroff)(i)->money;
            count++;
        }
    } while ((i = (*(next_user__house *)next_user)(i)) != ((tbl__house)tbl)->first);
    return sum / count;
}

/* macros of part05[TSC_C=1,__BORLANDC__=1040] */
#define DRAW_RANK(i) ((*(card_rank__betting *)card_rank)(((hnd__betting)hnd)->cards[i])==1?14:(*(card_rank__betting *)card_rank)(((hnd__betting)hnd)->cards[i]))

/*
 * Open bet.
 * Original address: 0002:4AE0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds open_bet(long value)
{
    ((tbl__betting)tbl)->last = value;
    ((tbl__betting)tbl)->average += value;
    if (((tbl__betting)tbl)->average > value)
        ((tbl__betting)tbl)->average /= 2L;
    if (!((tbl__betting)tbl)->minimum || ((tbl__betting)tbl)->minimum > value)
        ((tbl__betting)tbl)->minimum = value;
    if (((tbl__betting)tbl)->high < value)
        ((tbl__betting)tbl)->high = value;
}

/*
 * Raise bet.
 * Original address: 0002:4BBF.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds raise_bet(long value)
{
    register int i;
    ((tbl__betting)tbl)->avgraise += value;
    if (((tbl__betting)tbl)->avgraise > value)
        ((tbl__betting)tbl)->avgraise /= 2L;
    if (!((tbl__betting)tbl)->minraise || ((tbl__betting)tbl)->minraise > value)
        ((tbl__betting)tbl)->minraise = value;
    if (((tbl__betting)tbl)->maxraise < value)
        ((tbl__betting)tbl)->maxraise = value;
    i = ((tbl__betting)tbl)->current;
    while ((i = next_user(i)) != ((tbl__betting)tbl)->current)
        (*(handoff__betting *)handoff)(i)->flags &= ~4;
}

/*
 * Place bet.
 * Original address: 0002:4CBB.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds place_bet(long value)
{
    long extra;
    ((hnd__betting)hnd)->total += value;
    ((hnd__betting)hnd)->delta += value;
    give_chips(usrnum, -value);
    if ((extra = ((hnd__betting)hnd)->total - ((tbl__betting)tbl)->maximum) > 0)
        ((tbl__betting)tbl)->maximum += extra;
    ((tbl__betting)tbl)->pot += value;
    ((tbl__betting)tbl)->avgbet += value;
    if (((tbl__betting)tbl)->avgbet > value)
        ((tbl__betting)tbl)->avgbet /= 2L;
    if (!((tbl__betting)tbl)->minbet || ((tbl__betting)tbl)->minbet > value)
        ((tbl__betting)tbl)->minbet = value;
    if (((tbl__betting)tbl)->maxbet < value)
        ((tbl__betting)tbl)->maxbet = value;
}

/*
 * Give chips.
 * Original address: 0002:4E24.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds give_chips(int who, long value)
{
    register int n = who;
    if (n >= 0)
    {
        if (value > 0)
        {
            if (hsepct > 0 && (*(unsigned far *)((*(plroff__betting *)plroff)(n) + 0x1b5) & 8))
                value -= (value * hsepct + 50L) / 100L;
            *(long far *)((*(plroff__betting *)plroff)(n) + 0x26) += value;
        }
        else
            *(long far *)((*(plroff__betting *)plroff)(n) + 0x2a) += -value;
        *(long far *)((*(plroff__betting *)plroff)(n) + 0x1aa) += value;
        house_loses(value);
    }
}

/*
 * House loses.
 * Original address: 0002:4EF5.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds house_loses(long value)
{
    if (!free_table(0))
        houselost += value;
}

/*
 * Next bj bet.
 * Original address: 0002:4F1A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds next_bj_bet(void)
{
    next_to_act();
    if ((*(is_dealer__betting *)is_dealer)(usrnum))
        (*(set_phase__betting *)set_phase)(9);
    else
        (*(start_turn__betting *)start_turn)();
}

/*
 * Cards down.
 * Original address: 0002:4F4A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds cards_down(betting_hand far *p)
{
    register int n = 0;
    register int i;
    register int count;
    if ((count = p->count) > 0)
        for (i = 0; i < count; i++)
            if (p->cards[i] < 0)
                n++;
    return n;
}

/*
 * Turn up.
 * Original address: 0002:4F88.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds turn_up(betting_hand far *p)
{
    register int count;
    register int i;
    int card;
    if ((count = p->count) > 0)
        for (i = 0; i < count; i++)
            if ((card = p->cards[i]) < 0)
                p->cards[i] = -card;
}

/*
 * Hands left.
 * Original address: 0002:4FD9.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds hands_left(int include)
{
    register int i;
    register int n = 0;
    int j, saved;
    betting_hand far *p;
    i = ((tbl__betting)tbl)->dealer_user;
    while ((i = next_active(i)) != ((tbl__betting)tbl)->dealer_user)
    {
        p = (*(handoff__betting *)handoff)(i);
        saved = p->selected;
        j = 0;
        do
        {
            (*(pick_hand__betting *)pick_hand)(p, j);
            if (p->count > 0 && (include || !is_blackjack(p)))
            {
                n++;
                break;
            }
        } while (p->hands > ++j);
        (*(pick_hand__betting *)pick_hand)(p, saved);
    }
    return n;
}

/*
 * Next bj play.
 * Original address: 0002:507F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds next_bj_play(void)
{
    ((tbl__betting)tbl)->state = 12;
    next_to_act();
    ((hnd__betting)hnd)->flags &= ~4;
    if ((*(is_dealer__betting *)is_dealer)(usrnum))
    {
        if (hands_left(0))
        {
            turn_up(((hnd__betting)hnd));
            (*(show_hand_to_table__betting *)show_hand_to_table)(((hnd__betting)hnd), 1);
            (*(set_phase__betting *)set_phase)(13);
        }
        else
            (*(settle_round__betting *)settle_round)();
    }
    else if (is_blackjack(((hnd__betting)hnd)))
    {
        (*(show_hand_to_table__betting *)show_hand_to_table)(((hnd__betting)hnd), 1);
        next_hand();
    }
    else
        (*(start_turn__betting *)start_turn)();
}

/*
 * Dealer plays.
 * Original address: 0002:5123.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds dealer_plays(void)
{
    int card;
    (*(select_user__betting *)select_user)(((tbl__betting)tbl)->dealer_user);
    if (bj_points(((hnd__betting)hnd), 1, 0) > 16 || ((hnd__betting)hnd)->count >= 7)
    {
        (*(tell_others__betting *)tell_others)(174, dealer_name(usrnum), points_text(((hnd__betting)hnd)));
        (*(set_phase__betting *)set_phase)(14);
    }
    else
    {
        ((hnd__betting)hnd)->cards[((hnd__betting)hnd)->count++] = card = (*(draw_card__betting *)draw_card)(0);
        (*(tell_others__betting *)tell_others)(176, dealer_name(usrnum), (*(card_text__betting *)card_text)(card));
        (*(show_hand_to_table__betting *)show_hand_to_table)(((hnd__betting)hnd), 1);
        if (bj_points(((hnd__betting)hnd), 1, 0) > 21)
            (*(set_phase__betting *)set_phase)(14);
    }
}

/*
 * Points text.
 * Original address: 0002:5211.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds points_text(betting_hand far *p)
{
    char far *s;
    s = (*(spr2__betting *)spr2)(is_blackjack(p) ? ((ptsblj__betting)ptsblj) : ptspts, bj_points(p, 1, 0));
    if (p->hands > 1)
        s = (*(spr2__betting *)spr2)(text_value_value, s, ((ptshnd__betting)ptshnd));
    return (*(spr2__betting *)spr2)(s, p->selected + 1);
}

/*
 * Bj points.
 * Original address: 0002:52A4.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds bj_points(betting_hand far *p, int include, int low)
{
    register int total = 0;
    register int i;
    int card, count, naces = 0;
    count = abs(p->count);
    for (i = 0; i < count; i++)
    {
        if ((card = p->cards[i]) >= 1 || include)
        {
            switch (card = (*(card_rank__betting *)card_rank)(card))
            {
            case 10:
            case 11:
            case 12:
            case 13:
                total += 10;
                break;
            case 1:
                total += 11;
                naces++;
                break;
            default:
                total += card;
            }
        }
    }
    while ((low || total > 21) && naces > 0)
    {
        total -= 10;
        naces--;
    }
    return total;
}

/*
 * Next to act.
 * Original address: 0002:5350.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds next_to_act(void)
{
    register int first;
    first = first_active(((tbl__betting)tbl)->current);
    ((tbl__betting)tbl)->current = first;
    do
    {
        (*(select_user__betting *)select_user)(((tbl__betting)tbl)->current);
        if (!(((hnd__betting)hnd)->flags & 4))
        {
            ((hnd__betting)hnd)->flags |= 4;
            return 1;
        }
        ((tbl__betting)tbl)->current = next_active(((tbl__betting)tbl)->current);
    } while (((tbl__betting)tbl)->current != first);
    ((tbl__betting)tbl)->current = next_active(((tbl__betting)tbl)->current);
    (*(select_user__betting *)select_user)(((tbl__betting)tbl)->current);
    return 0;
}

/*
 * Next ante.
 * Original address: 0002:53E6.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds next_ante(void)
{
    if (!next_to_act())
        (*(set_phase__betting *)set_phase)(9);
    else if (((tbl__betting)tbl)->current < 0)
    {
        (*(tell_others__betting *)tell_others)(263, ((tbl__betting)tbl)->name, (*(chips_text__betting *)chips_text)(((tbl__betting)tbl)->bet));
        place_bet(((tbl__betting)tbl)->bet);
    }
    else
        (*(start_turn__betting *)start_turn)();
}

/*
 * Next bet.
 * Original address: 0002:5457.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds next_bet(void)
{
    if (!next_to_act() && ((hnd__betting)hnd)->total == ((tbl__betting)tbl)->maximum)
    {
        if (last_round() <= ((tbl__betting)tbl)->round)
            (*(set_phase__betting *)set_phase)(14);
        else
            switch (((tbl__betting)tbl)->game)
            {
            case 1:
            case 2:
                (*(set_phase__betting *)set_phase)(9);
                break;
            case 3:
                if (!(((tbl__betting)tbl)->flags & 4))
                {
                    prfmsg(166);
                    (*(send_table__betting *)send_table)(-1, -1);
                    ((tbl__betting)tbl)->flags &= ~2;
                    ((tbl__betting)tbl)->round = 0;
                    (*(set_phase__betting *)set_phase)(5);
                    break;
                }
            default:
                (*(set_phase__betting *)set_phase)(11);
            }
    }
    else if (may_bet())
    {
        if (usrnum < 0)
            (*(house_bets__betting *)house_bets)(!((tbl__betting)tbl)->maximum);
        else
        {
            switch (((tbl__betting)tbl)->game)
            {
            case 1:
            case 2:
                (*(show_all_hands__betting *)show_all_hands)(usrnum);
            }
            (*(start_turn__betting *)start_turn)();
        }
    }
}

/*
 * Test whether the player may bet.
 * Original address: 0002:555A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds may_bet(void)
{
    switch (((tbl__betting)tbl)->game)
    {
    case 3:
        if (!(((tbl__betting)tbl)->flags & 4))
        {
            (*(rank_hand__betting *)rank_hand)(((hnd__betting)hnd), 1);
            if (category < 2)
                return 0;
            if (category == 2 && paircard < 11)
                return 0;
            ((tbl__betting)tbl)->flags |= 4;
        }
        break;
    }
    if (!((tbl__betting)tbl)->maximum || ((hnd__betting)hnd)->total < ((tbl__betting)tbl)->maximum)
        return 1;
    return 0;
}

/*
 * Next discard.
 * Original address: 0002:55E5.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds next_discard(void)
{
    if (!next_to_act())
        (*(set_phase__betting *)set_phase)(10);
    else if (((tbl__betting)tbl)->current < 0)
        house_discards();
    else
        (*(start_turn__betting *)start_turn)();
}

/*
 * Choose which cards the artificial player will replace.
 * Original address: 0002:5617.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds house_discards(void)
{
    register int i, n = 0;
    int rank, suit, limit, high, count;
    (*(rank_hand__betting *)rank_hand)(((hnd__betting)hnd), 1);
    switch (category)
    {
    case 4:
        for (i = ((hnd__betting)hnd)->count - 1; i >= 0; i--)
        {
            rank = DRAW_RANK(i);
            if (rank != paircard)
            {
                ((hnd__betting)hnd)->cards[i] = (*(draw_card__betting *)draw_card)(1);
                if (++n >= 2)
                    break;
            }
        }
        break;
    case 3:
        for (i = ((hnd__betting)hnd)->count - 1; i >= 0; i--)
        {
            rank = DRAW_RANK(i);
            if (rank != paircard && rank != (*(casstt__betting *)&casstt)[1])
            {
                ((hnd__betting)hnd)->cards[i] = (*(draw_card__betting *)draw_card)(1);
                n = 1;
                break;
            }
        }
        break;
    case 2:
        for (i = ((hnd__betting)hnd)->count - 1; i >= 0; i--)
        {
            rank = DRAW_RANK(i);
            if (rank != paircard)
            {
                ((hnd__betting)hnd)->cards[i] = (*(draw_card__betting *)draw_card)(1);
                if (++n >= 3)
                    break;
            }
        }
        break;
    case 1:
        if ((*(rndint__betting *)rndint)(1, 100) <= (*(int far *)(((tbl__betting)tbl)->name + 17) * 10 + 10))
        {
            for (suit = 0; suit < 4 && !n; suit++)
            {
                if ((*(longest_run__betting *)longest_run)(((hnd__betting)hnd)->count, ((hnd__betting)hnd)->cards, &high, suit) == 4)
                {
                    for (i = ((hnd__betting)hnd)->count - 1; i >= 0; i--)
                    {
                        rank = DRAW_RANK(i);
                        if ((*(card_suit__betting *)card_suit)(((hnd__betting)hnd)->cards[i]) != suit && (rank > high || high - 5 >= rank))
                        {
                            ((hnd__betting)hnd)->cards[i] = (*(draw_card__betting *)draw_card)(1);
                            n = 1;
                            break;
                        }
                    }
                }
            }
            if (n > 0)
                break;
            if ((*(most_of_suit__betting *)most_of_suit)(((hnd__betting)hnd)->count, ((hnd__betting)hnd)->cards, &suit) == 4)
            {
                for (i = ((hnd__betting)hnd)->count - 1; i >= 0; i--)
                {
                    if ((*(card_suit__betting *)card_suit)(((hnd__betting)hnd)->cards[i]) != suit)
                    {
                        ((hnd__betting)hnd)->cards[i] = (*(draw_card__betting *)draw_card)(1);
                        n = 1;
                        break;
                    }
                }
            }
            if (n > 0)
                break;
            if ((*(longest_run__betting *)longest_run)(((hnd__betting)hnd)->count, ((hnd__betting)hnd)->cards, &high, -1) == 4)
            {
                for (i = ((hnd__betting)hnd)->count - 1; i >= 0; i--)
                {
                    rank = DRAW_RANK(i);
                    if (rank > high || high - 5 >= rank)
                    {
                        ((hnd__betting)hnd)->cards[i] = (*(draw_card__betting *)draw_card)(1);
                        n = 1;
                        break;
                    }
                }
            }
            if (n > 0)
                break;
        }
        limit = 3;
        for (i = 0; i < (count = ((hnd__betting)hnd)->count); i++)
            if ((*(card_rank__betting *)card_rank)(((hnd__betting)hnd)->cards[i]) == 1)
                limit = 4;
        for (i = count - 1; i >= 0; i--)
        {
            ((hnd__betting)hnd)->cards[i] = (*(draw_card__betting *)draw_card)(1);
            if (++n >= limit)
                break;
        }
        break;
    }
    if (n > 0)
        (*(tell_others__betting *)tell_others)(284, ((tbl__betting)tbl)->name, (*(spr2__betting *)spr2)(text_value_card_value, n, n > 1 ? 's' : 0));
    else
        (*(tell_others__betting *)tell_others)(279, ((tbl__betting)tbl)->name);
}

/*
 * Test blackjack.
 * Original address: 0002:5A9A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds is_blackjack(betting_hand far *p)
{
    if (p->count == 2 && bj_points(p, 1, 0) == 21)
        return 1;
    return 0;
}

/*
 * Deal blackjack.
 * Original address: 0002:5ACD.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds deal_blackjack(void)
{
    prfmsg(218, player_name(((tbl__betting)tbl)->dealer_user));
    (*(send_table__betting *)send_table)(((tbl__betting)tbl)->dealer_user, -1);
    while (next_to_act())
    {
        ((hnd__betting)hnd)->cards[((hnd__betting)hnd)->count++] = (*(draw_card__betting *)draw_card)((*(is_dealer__betting *)is_dealer)(usrnum) ? 1 : 0);
        ((hnd__betting)hnd)->cards[((hnd__betting)hnd)->count++] = (*(draw_card__betting *)draw_card)(0);
    }
    show_everyone();
    if (is_blackjack(&(*(tbl__betting *)&tbl)->dealer))
    {
        turn_up(&(*(tbl__betting *)&tbl)->dealer);
        (*(show_hand_to_table__betting *)show_hand_to_table)(&(*(tbl__betting *)&tbl)->dealer, 1);
        (*(set_phase__betting *)set_phase)(14);
    }
    else
        (*(set_phase__betting *)set_phase)(12);
}

/*
 * Deal round.
 * Original address: 0002:5BB8.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds deal_round(void)
{
    if (((tbl__betting)tbl)->game == 4)
        deal_blackjack();
    else
    {
        if (((tbl__betting)tbl)->round > 0)
        {
            if (last_round() <= ((tbl__betting)tbl)->round + 1)
                deal_cards(1, 0);
            else
                deal_cards(0, 1);
        }
        else
            switch (((tbl__betting)tbl)->game)
            {
            case 1:
                deal_cards(1, 1);
                break;
            case 2:
                deal_cards(2, 1);
                break;
            default:
                deal_cards(5, 0);
            }
        (*(set_phase__betting *)set_phase)(10);
    }
}

/*
 * Deal cards.
 * Original address: 0002:5C2C.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds deal_cards(int down, int up)
{
    register int i, j;
    int total, first, round, last = 0;
    if (last_round() == (round = ((tbl__betting)tbl)->round + 1))
        last = 1;
    total = down + up;
    i = first = first_active(((tbl__betting)tbl)->dealer_user);
    for (j = 0; j < total; j++)
    {
        do
        {
            (*(othhnd__betting *)&othhnd) = (*(handoff__betting *)handoff)(i);
            ((othhnd__betting)othhnd)->cards[((othhnd__betting)othhnd)->count++] = (*(draw_card__betting *)draw_card)(j < down ? 1 : 0);
        } while ((i = next_active(i)) != first);
    }
    do
    {
        if (i >= 0)
        {
            if (round == 1)
            {
                if ((*(is_dealer__betting *)is_dealer)(i))
                    prfmsg(217);
                else
                    prfmsg(218, player_name(((tbl__betting)tbl)->dealer_user));
            }
            else
            {
                if ((*(is_dealer__betting *)is_dealer)(i))
                    prfmsg(last ? 220 : 219);
                else
                    prfmsg(last ? 222 : 221, player_name(((tbl__betting)tbl)->dealer_user));
            }
            (*(show_hand__betting *)show_hand)((*(handoff__betting *)handoff)(i), i, 1);
        }
    } while ((i = next_active(i)) != first);
}

/*
 * Last round.
 * Original address: 0002:5D6D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds last_round(void)
{
    switch (((tbl__betting)tbl)->game)
    {
    case 1:
        return 4;
    case 2:
        return 5;
    default:
        return 2;
    }
}

/* end of the macros of part05[TSC_C=1,__BORLANDC__=1040] */
#undef DRAW_RANK

/*
 * Compare the remaining hands and pay out the pot.
 * Original address: 0002:5D95.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds settle_round(void)
{
    long pot, bet;
    int dealer, total;
    display_hand far *p;
    register int i;
    register int winner;
    ((tbl__display)tbl)->phase = 14;
    i = ((tbl__display)tbl)->first;
    do
    {
        (*(turn_up__display *)turn_up)((display_hand far *)(*(handoff__display *)handoff)(i));
    } while ((i = (*(next_user__display *)next_user)(i)) != ((tbl__display)tbl)->first);
    if (((tbl__display)tbl)->id == 4)
    {
        if (hands_left(1))
        {
            show_everyone();
            dealer = (*(bj_points__display *)bj_points)((display_hand far *)((char far *)((tbl__display)tbl) + 14), 1, 0);
            i = ((tbl__display)tbl)->owner;
            while ((i = (*(next_active__display *)next_active)(i)) != ((tbl__display)tbl)->owner)
            {
                p = (display_hand far *)(*(handoff__display *)handoff)(i);
                winner = 0;
                do
                {
                    (*(pick_hand__display *)pick_hand)(p, winner);
                    if (p->count > 0)
                    {
                        total = (*(bj_points__display *)bj_points)(p, 1, 0);
                        bet = p->bet;
                        if ((*(is_blackjack__display *)is_blackjack)((display_hand far *)((char far *)((tbl__display)tbl) + 14)))
                        {
                            if ((*(is_blackjack__display *)is_blackjack)(p))
                                give_chips(i, bet);
                        }
                        else if ((*(is_blackjack__display *)is_blackjack)(p))
                            give_chips(i, (long)(bet * blackjack_multiplier));
                        else if (dealer > 21 || total > dealer)
                            give_chips(i, bet * 2);
                        else if (total == dealer)
                            give_chips(i, bet);
                    }
                } while (p->hands > ++winner);
            }
        }
    }
    else
    {
        pot = ((tbl__display)tbl)->total;
        if ((*(count_players__display *)count_players)(2, 1, 1) == 1)
        {
            winner = (*(first_active__display *)first_active)(-1);
            if (((tbl__display)tbl)->phase == 7)
            {
                pot = *(long far *)((char far *)((tbl__display)tbl) + 0xca);
                prfmsg(285, (*(chips_text__display *)chips_text)(pot));
                (*(send_to__display *)send_to)(winner);
            }
            else
            {
                prfmsg(286, (*(player_name__display *)player_name)(winner));
                (*(send_table__display *)send_table)(winner, -1);
                prfmsg(288, (*(chips_text__display *)chips_text)(pot));
                (*(send_to__display *)send_to)(winner);
            }
        }
        else
        {
            winner = best_hand(1);
            i = ((tbl__display)tbl)->first;
            while (i >= 0)
            {
                show_all_hands(i);
                if (i == winner)
                    prfmsg(288, (*(chips_text__display *)chips_text)(pot));
                else
                    prfmsg(287, (*(player_name__display *)player_name)(winner), hand_text((*(handoff__display *)handoff)(winner)));
                (*(send_to__display *)send_to)(i);
                i = (*(next_user__display *)next_user)(i);
            }
        }
        give_chips(winner, pot);
    }
    end_round();
    (*(drop_broke__display *)drop_broke)();
    if (regdemo)
        (*(clear_table__display *)clear_table)(300);
    else
        (*(set_phase__display *)set_phase)(1);
}

/*
 * End round.
 * Original address: 0002:607A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds end_round(void)
{
    ((tbl__display)tbl)->total = 0L;
    ((tbl__display)tbl)->amount = 0L;
    ((tbl__display)tbl)->ready = 0;
    ((tbl__display)tbl)->flags &= 0xfff1;
}

/*
 * Check house.
 * Original address: 0002:60BB.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds check_house(void)
{
    if (((tbl__display)tbl)->pending && !house_may_play(!(*(free_table__display *)free_table)(0), ((tbl__display)tbl)->id))
    {
        if ((*(is_dealer__display *)is_dealer)(-1))
        {
            if (((tbl__display)tbl)->id == 4)
                (*(set_phase__display *)set_phase)(0);
            else
                pass_deal();
        }
        (*(tell_table__display *)tell_table)((*(rndint__display *)rndint)(301, 302), ((tbl__display)tbl)->pending);
        ((tbl__display)tbl)->pending = 0L;
        (*(reset_hand__display *)reset_hand)((display_hand far *)((char far *)((tbl__display)tbl) + 14));
    }
}

/*
 * House may play.
 * Original address: 0002:615E.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds house_may_play(int a, int b)
{
    if (a == 0)
        return 1;
    if (artpfr && (!(*(house_is_down__display *)house_is_down)() || (b == 4 && exclbj)))
        return 1;
    return 0;
}

/*
 * Pass deal.
 * Original address: 0002:6195.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds pass_deal(void)
{
    register int i;
    if ((i = (*(next_active__display *)next_active)(((tbl__display)tbl)->owner)) != ((tbl__display)tbl)->owner)
        new_dealer(i);
    else
    {
        i = ((tbl__display)tbl)->first;
        do
        {
            if (((tbl__display)tbl)->owner != i && (*(is_seated__display *)is_seated)(i))
            {
                new_dealer(i);
                break;
            }
        } while ((i = (*(next_user__display *)next_user)(i)) != ((tbl__display)tbl)->first);
    }
}

/*
 * New dealer.
 * Original address: 0002:61F4.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds new_dealer(int user)
{
    register int i = user;
    prfmsg(158, (*(player_name__display *)player_name)(((tbl__display)tbl)->owner));
    (*(send_to__display *)send_to)(i);
    prfmsg(159, (*(player_name__display *)player_name)(i));
    (*(send_table__display *)send_table)(i, ((tbl__display)tbl)->owner);
    ((tbl__display)tbl)->owner = i;
}

/*
 * Best hand.
 * Original address: 0002:6255.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

int far _loadds best_hand(int show)
{
    int first;
    display_hand far *p;
    int strength, second;
    register int i;
    register int best;
    i = first = (*(first_active__display *)first_active)(((tbl__display)tbl)->owner);
    (*(rank_hand__display *)rank_hand)((display_hand far *)(*(handoff__display *)handoff)(i), show);
    best = i;
    while ((i = (*(next_active__display *)next_active)(i)) != first)
    {
        p = (display_hand far *)(*(handoff__display *)handoff)(best);
        (*(rank_hand__display *)rank_hand)((display_hand far *)(*(handoff__display *)handoff)(i), show);
        if ((strength = p->strength) < category)
        {
            best = i;
            continue;
        }
        if (strength != category)
            continue;
        switch (category)
        {
        case 3:
        case 7:
            if (p->pair < paircard)
            {
                best = i;
                continue;
            }
            if (p->pair != paircard)
                break;
            if ((second = p->second) < seccard)
            {
                best = i;
                continue;
            }
            if (second != seccard)
                break;
            if (better_cards(i, best, show))
                best = i;
            break;
        case 2:
        case 4:
        case 8:
            if (p->pair < paircard)
            {
                best = i;
                continue;
            }
            if (p->pair > paircard)
                break;
        default:
            if (better_cards(i, best, show))
                best = i;
        }
    }
    return best;
}

/*
 * Better cards.
 * Original address: 0002:6376.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds better_cards(int one, int two, int show)
{
    int j, rank1, rank2;
    display_hand far *b, *a;
    register int rank;
    register int i;
    b = (display_hand far *)(*(handoff__display *)handoff)(two);
    a = (display_hand far *)(*(handoff__display *)handoff)(one);
    i = j = 0;
    rank1 = rank2 = 0;
    while (i < a->count && j < b->count)
    {
        while (i < a->count)
        {
            if ((rank = ((int far *)a->marks)[i++]) > 0 || show)
            {
                rank = card_rank(rank) == 1 ? 14 : card_rank(rank);
                if (a->pair != rank && a->second != rank)
                {
                    rank1 = rank;
                    break;
                }
            }
        }
        while (j < b->count)
        {
            if ((rank = ((int far *)b->marks)[j++]) > 0 || show)
            {
                rank = card_rank(rank) == 1 ? 14 : card_rank(rank);
                if (b->pair != rank && b->second != rank)
                {
                    rank2 = rank;
                    break;
                }
            }
        }
        if (rank1 > rank2)
            return 1;
        if (rank1 < rank2)
            return 0;
    }
    return 0;
}

/*
 * Show hand to table.
 * Original address: 0002:649C.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds show_hand_to_table(void far *p, int mode)
{
    register int i;
    i = ((tbl__display)tbl)->first;
    do
    {
        if (*(int far *)p != i)
            show_hand(p, i, mode);
    } while ((i = (*(next_user__display *)next_user)(i)) != ((tbl__display)tbl)->first);
}

/*
 * Show cards to table.
 * Original address: 0002:64E0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds show_cards_to_table(void far *p, int mode)
{
    register int i;
    if ((*(is_playing__display *)is_playing)(*(int far *)p) && ((int far *)p)[3])
    {
        i = ((tbl__display)tbl)->first;
        do
        {
            if (*(int far *)p != i)
                draw_hand(p, i, 0, mode);
        } while ((i = (*(next_user__display *)next_user)(i)) != ((tbl__display)tbl)->first);
    }
}

/*
 * Show own hand.
 * Original address: 0002:653F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds show_own_hand(void)
{
    show_hand(((hnd__display)hnd), usrnum, 1);
}

/*
 * Show hand.
 * Original address: 0002:6563.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds show_hand(display_hand far *p, int user, int mode)
{
    int hand, saved;
    char far *text;
    register int own;
    register int who;
    who = user;
    if (who >= 0 && (*(is_playing__display *)is_playing)(p->user) && abs(p->count) > 0)
    {
        own = 0;
        text = text_empty;
        if (p->user == who)
        {
            own = 1;
            (*(rank_hand__display *)rank_hand)(p, 0);
            text = hand_text((int far *)p);
        }
        (*(rank_hand__display *)rank_hand)(p, own);
        if (!category && ((tbl__display)tbl)->id != 4)
            prfmsg(296, (*(player_name__display *)player_name)(p->user));
        else
        {
            draw_hand(p, who, own, mode);
            if (((tbl__display)tbl)->id != 4 || ((tbl__display)tbl)->phase != 14)
                tell_hand(p, own, text);
            else
            {
                saved = p->selected;
                hand = 0;
                do
                {
                    (*(pick_hand__display *)pick_hand)(p, hand);
                    tell_hand(p, own, text);
                } while (p->hands > ++hand);
                (*(pick_hand__display *)pick_hand)(p, saved);
            }
        }
        prf(text_empty);
        (*(send_to__display *)send_to)(who);
        return 1;
    }
    return 0;
}

/*
 * Tell hand.
 * Original address: 0002:66C1.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds tell_hand(display_hand far *p, int own, char far *original)
{
    char far *text, *name, *description;
    int dealer, hidden;
    long bet;
    register int show;
    register int total;
    show = own;
    name = (*(player_name__display *)player_name)(p->user);
    bet = p->bet;
    switch (((tbl__display)tbl)->id)
    {
    case 4:
        dealer = (*(bj_points__display *)bj_points)((display_hand far *)((char far *)((tbl__display)tbl) + 14), 1, 0);
        total = (*(bj_points__display *)bj_points)(p, show, 0);
        text = (*(points_text__display *)points_text)(p);
        if ((*(is_dealer__display *)is_dealer)(p->user))
        {
            if (dealer > 21)
                prfmsg(212, (*(dealer_name__display *)dealer_name)(p->user), text);
            else if ((*(cards_down__display *)cards_down)(p))
                prfmsg(206, (*(dealer_name__display *)dealer_name)(p->user), total);
            else
                prfmsg(205, (*(dealer_name__display *)dealer_name)(p->user), text);
        }
        else if (total > 21)
        {
            if (show)
                prfmsg(211, text, name, (*(chips_text__display *)chips_text)(bet));
            else
                prfmsg(212, name, text);
        }
        else if (p->count < 0)
        {
            if (show)
                prfmsg(213, text, name, (*(chips_text__display *)chips_text)(bet));
            else
                prfmsg(214, name, text);
        }
        else if (((tbl__display)tbl)->phase != 14)
        {
            if (show)
                prfmsg(204, text, name);
            else if ((*(cards_down__display *)cards_down)(p))
                prfmsg(206, name, total);
            else
                prfmsg(205, name, text);
        }
        else if ((*(is_blackjack__display *)is_blackjack)(p) && !(*(is_blackjack__display *)is_blackjack)((display_hand far *)((char far *)((tbl__display)tbl) + 14)))
        {
            if (show)
                prfmsg(207, text, name, (*(chips_text__display *)chips_text)(bet));
            else
                prfmsg(208, name, text);
        }
        else if (dealer > 21 || total > dealer)
        {
            if (show)
                prfmsg(207, text, name, (*(chips_text__display *)chips_text)(bet));
            else
                prfmsg(208, name, text);
        }
        else if (total == dealer)
        {
            if (show)
                prfmsg(209, text, name, (*(chips_text__display *)chips_text)(bet));
            else
                prfmsg(210, name, text);
        }
        else
        {
            if (show)
                prfmsg(215, text, name, (*(chips_text__display *)chips_text)(bet));
            else
                prfmsg(216, name, text);
        }
        break;
    default:
        if (show)
        {
            description = hand_text((int far *)p);
            if ((hidden = (*(cards_down__display *)cards_down)(p)) > 0 && p->count != hidden && !sameas(description, original))
                prfmsg(293, description, original, name);
            else
                prfmsg(292, description, name);
        }
        else
            prfmsg((*(cards_down__display *)cards_down)(p) ? 295 : 294, name, hand_text((int far *)p));
    }
}

/*
 * Draw hand.
 * Original address: 0002:6A1F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds draw_hand(void far *p, int user, int show, int mode)
{
    if (mode == 1)
        draw_big(p, user, show);
    else
        draw_small(p, user, show);
}

/*
 * Draw big.
 * Original address: 0002:6A56.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds draw_big(display_hand far *p, int user, int show)
{
    int hidden;
    register int who;
    register int row;
    who = user;
    if (who >= 0)
    {
        pick_symbols(who);
        (*(copy_cards__display *)copy_cards)(p);
        hidden = (*(cards_down__display *)cards_down)(p);
        prf(text_0_1m);
        for (row = 0; row < 6; row++)
            draw_big_line(row, abs(p->count), hidden, show);
        if (p->user == who && ((tbl__display)tbl)->phase == 11 && (*(is_turn__display *)is_turn)(p->user))
        {
            prfmsg(223);
            prfmsg(277);
        }
        (*(send_to__display *)send_to)(who);
    }
}

/*
 * Draw big line.
 * Original address: 0002:6B02.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds draw_big_line(int line, int count, int hidden, int show)
{
    char far *text;
    register int i;
    register int row;
    row = line;
    prfmsg(223);
    for (i = 0; i < count; i++)
    {
        switch (row)
        {
        case 1:
            text = rank_symbol(-(i + 1));
            break;
        case 2:
            text = suit_symbol(-(i + 1));
            break;
        case 3:
            text = suit_symbol(i + 1);
            break;
        case 4:
            text = rank_symbol(i + 1);
            break;
        default:
            text = text_empty;
        }
        if (i < hidden)
        {
            if (show)
                prfmsg(i < hidden - 1 ? card_messages[useansi][row] : last_card_messages[useansi][row], text);
            else
                prfmsg(i < hidden - 1 ? hidden_card_messages[useansi][row] : last_hidden_card[useansi][row]);
        }
        else
        {
            if (hidden > 0 && i == hidden)
                prfmsg(224);
            prfmsg(i < count - 1 ? card_messages[useansi][row] : last_card_messages[useansi][row], text);
        }
    }
    prf(text_0_1m);
}

/*
 * Draw small.
 * Original address: 0002:6C24.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds draw_small(display_hand far *p, int user, int show)
{
    int count, saved;
    register int i;
    register int hand;
    if (user >= 0)
    {
        saved = p->selected;
        pick_symbols(user);
        prf(text_0_1m);
        hand = 0;
        do
        {
            (*(pick_hand__display *)pick_hand)(p, hand);
            (*(copy_cards__display *)copy_cards)(p);
            count = abs(p->count);
            prfmsg(223);
            for (i = 0; i < count; i++)
            {
                if (shown[i + 1] > 0 || show)
                    prfmsg(useansi ? 227 : 229, rank_symbol(i + 1));
                else
                    prfmsg(useansi ? 228 : 230);
            }
        } while (p->hands > ++hand);
        prf(text_0_1m);
        hand = 0;
        do
        {
            (*(pick_hand__display *)pick_hand)(p, hand);
            (*(copy_cards__display *)copy_cards)(p);
            count = abs(p->count);
            prfmsg(223);
            for (i = 0; i < count; i++)
            {
                if (shown[i + 1] > 0 || show)
                    prfmsg(useansi ? 227 : 229, suit_symbol(i + 1));
                else
                    prfmsg(useansi ? 228 : 230);
            }
        } while (p->hands > ++hand);
        prf(text_0_1m);
        if (p->user == user && p->hands > 1)
        {
            hand = 0;
            do
            {
                (*(pick_hand__display *)pick_hand)(p, hand);
                count = abs(p->count);
                prfmsg(223);
                prfmsg(225, hand + 1, (*(spr2__display *)spr2)(text_value, p->bet));
                for (i = 2; i < count; i++)
                    prfmsg(226);
            } while (p->hands > ++hand);
            prf(text_0_1m);
        }
        (*(send_to__display *)send_to)(user);
        (*(pick_hand__display *)pick_hand)(p, saved);
    }
}

/*
 * Pick symbols.
 * Original address: 0002:6E66.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds pick_symbols(int user)
{
    register int i;
    i = user;
    if (i >= 0)
    {
        useansi = 1;
        if ((*(plroff__display *)plroff)(i)->flags & 1)
            useansi = 0;
        useibm = 1;
        if (!useansi || ((*(plroff__display *)plroff)(i)->flags & 2))
            useibm = 0;
    }
}

/*
 * Rank symbol.
 * Original address: 0002:6EC0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds rank_symbol(int card)
{
    int c;
    register int rank;
    register int value;
    int suit, color;
    value = card;
    c = shown[abs(value)];
    rank = card_rank(c);
    suit = card_suit(c);
    color = 30;
    if (suit == 0 || suit == 2)
        color = 31;
    if (value > 0)
        return (*(spr2__display *)spr2)(text_arg_arg_m_arg, rank == 10 ? text_empty : text_empty_variant6, color, rank_symbols[rank]);
    else
        return (*(spr2__display *)spr2)(text_card_back_colour, color, rank_symbols[rank], rank == 10 ? text_empty : text_empty_variant6);
}

/*
 * Suit symbol.
 * Original address: 0002:6F61.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds suit_symbol(int card)
{
    int c;
    register int value;
    int suit, color;
    value = card;
    c = shown[abs(value)];
    suit = card_suit(c);
    color = 30;
    if (suit == 0 || suit == 2)
        color = 31;
    if (value > 0)
        return (*(spr2__display *)spr2)(text_value_m_value, color, useibm ? alternate_suit_symbols[suit] : suit_symbols[suit]);
    else
        return (*(spr2__display *)spr2)(text_arg_m_arg_alt, color, useibm ? alternate_suit_symbols[suit] : suit_symbols[suit]);
}

/*
 * Hand text.
 * Original address: 0002:7000.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds hand_text(int far *hand)
{
    switch (hand[0x9a / 2])
    {
    case 10:
        return (*(spr2__display *)spr2)(text_a_royal_flush);
    case 9:
        return (*(spr2__display *)spr2)(text_arg_high_strai_2, a_rank(hand[0x9c / 2]));
    case 8:
        return (*(spr2__display *)spr2)(text_four_value, ranks_text(hand[0x9e / 2]));
    case 7:
        return (*(spr2__display *)spr2)(text_full_house_arg, ranks_text(hand[0x9e / 2]), ranks_text(hand[0xa0 / 2]));
    case 6:
        return (*(spr2__display *)spr2)(text_a_flush);
    case 5:
        return (*(spr2__display *)spr2)(text_arg_high_straight, a_rank(hand[0x9c / 2]));
    case 4:
        return (*(spr2__display *)spr2)(text_three_value, ranks_text(hand[0x9e / 2]));
    case 3:
        return (*(spr2__display *)spr2)(text_pair_prefix, ranks_text(hand[0x9e / 2]), ranks_text(hand[0xa0 / 2]));
    case 2:
        return (*(spr2__display *)spr2)(text_a_pair_of_value, ranks_text(hand[0x9e / 2]));
    case 1:
        return (*(spr2__display *)spr2)(text_arg_for_high_card, a_rank(hand[0x9c / 2]));
    }
    return text_empty;
}

/*
 * A rank.
 * Original address: 0002:7134.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds a_rank(int rank)
{
    return (*(spr2__display *)spr2)(text_value_value, ((rank == 1 ? 14 : rank) == 14 || rank == 8) ? text_an : text_a_variant2, ranknames[rank]);
}

/*
 * Ranks text.
 * Original address: 0002:7180.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds ranks_text(int rank)
{
    return (*(spr2__display *)spr2)(text_arg_arg_alt, ranknames[rank], rank == 6 ? text_es : text_s);
}

/*
 * Card text.
 * Original address: 0002:71BB.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds card_text(int card)
{
    register int c;
    c = card;
    return (*(spr2__display *)spr2)(text_value_of_value, a_rank(card_rank(c)), suitnames[card_suit(c)]);
}

/* macros of part07[TSC_C=1,__BORLANDC__=1040] */
#define isdigit(c) (_ctype[(unsigned char)(c)+1]&2)

/*
 * Sort cards.
 * Original address: 0002:71F9.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

void far _loadds sort_cards(int n, int far *cards)
{
    register int i, j;
    int rank, temp;
    /* Discarded index expressions retain Borland's original SI allocation. */
    i = 0;
    (void)i;
    (void)i;
    (void)i;
    (void)i;
    if (i < n)
        do
        {
            j = i;
            ++j;
            if (j < n)
                do
                {
                    register int other;
                    rank = (*(card_rank__ranking_view2 *)card_rank)(cards[i]);
                    other = (*(card_rank__ranking_view2 *)card_rank)(cards[j]);
                    if ((other == 1 ? 14 : other) > (rank == 1 ? 14 : rank))
                    {
                        temp = cards[i];
                        cards[i] = cards[j];
                        cards[j] = temp;
                    }
                    ++j;
                } while (j < n);
            ++i;
        } while (i < n);
}

/*
 * Find the best poker category and its tie-breaking cards.
 * Original address: 0002:72AE.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

void far _loadds rank_hand(ranking_player far *p, int use_sorted)
{
    register int i, n;
    int a, group, swap;
    register int temp;
    int run, high, last;
    int ranks[7], suits[7], cards[7];
    register int j, card;
    casino_version.category = 0;
    casino_version.secondary = 0;
    casino_version.rank = 0;
    casino_version.primary = 0;
    if (casino_version.room->game != 4)
    {
        n = p->n;
        (*(movmem__ranking *)movmem)(p->cards, p->sorted, 14);
        sort_cards(n, p->sorted);
        i = 0;
        if (i < n)
            do
            {
                j = i;
                ++j;
                if (j < n)
                    do
                    {
                        card = p->cards[i];
                        a = p->cards[j];
                        if (card > 0 && a < 0)
                        {
                            p->cards[i] = a;
                            p->cards[j] = card;
                        }
                        ++j;
                    } while (j < n);
                ++i;
            } while (i < n);
        group = (*(cards_down__ranking_view2 *)cards_down)(p);
        sort_cards(group, p->cards);
        sort_cards(n - group, p->cards + group);
        if (use_sorted)
        {
            i = 0;
            if (i < n)
                do
                {
                    cards[i] = p->sorted[i];
                    ++i;
                } while (i < n);
        }
        else
        {
            n -= group;
            i = 0;
            if (i < n)
                do
                {
                    cards[i] = p->cards[group + i];
                    ++i;
                } while (i < n);
        }
        i = 0;
        if (i < n)
            do
            {
                ranks[i] = (*(card_rank__ranking_view2 *)card_rank)(cards[i]) == 1 ? 14 : (*(card_rank__ranking_view2 *)card_rank)(cards[i]);
                suits[i] = (*(card_suit__ranking_view2 *)card_suit)(cards[i]);
                ++i;
            } while (i < n);
        switch (n)
        {
        case 1:
            casino_version.category = 1;
            casino_version.primary = ranks[0];
            break;
        case 0:
            p->category = casino_version.category;
            p->primary = casino_version.primary;
            p->rank = casino_version.rank;
            p->secondary = casino_version.secondary;
            return;
        default:
            casino_version.category = 1;
            temp = 1;
            for (i = 0; i < (last = n - 1); i++)
            {
                if (ranks[i] == ranks[i + 1])
                {
                    casino_version.rank = ranks[i];
                    ++temp;
                }
                else if (temp > 1)
                    break;
            }
            switch (temp)
            {
            case 2:
                casino_version.category = 2;
                break;
            case 3:
                casino_version.category = 4;
                break;
            case 4:
                casino_version.category = 8;
                break;
            }
            if (casino_version.category == 2 || casino_version.category == 4)
            {
                temp = 1;
                run = 1;
                for (i = 0; last > i; i++)
                {
                    if (ranks[i] != casino_version.rank)
                    {
                        if (ranks[i] == ranks[i + 1])
                        {
                            if (++run > temp)
                            {
                                temp = run;
                                casino_version.secondary = ranks[i];
                                if (casino_version.category == 4)
                                    break;
                            }
                        }
                        else
                            run = 1;
                    }
                }
                if (temp > 1)
                    switch (temp)
                    {
                    case 2:
                        if (casino_version.category == 2)
                        {
                            casino_version.category = 3;
                            break;
                        }
                        casino_version.category = 7;
                        break;
                    case 3:
                        if (casino_version.category == 2)
                        {
                            swap = casino_version.rank;
                            casino_version.rank = casino_version.secondary;
                            casino_version.secondary = swap;
                        }
                        casino_version.category = 7;
                        break;
                    default:
                        casino_version.category = 8;
                        casino_version.rank = casino_version.secondary;
                        casino_version.secondary = 0;
                        break;
                    }
            }
            for (a = 0; a < 4 && casino_version.category < 9; a++)
                if (longest_run(n, cards, &high, a) == 5)
                {
                    casino_version.category = 9;
                    if (high == 14)
                        casino_version.category = 10;
                }
            if (casino_version.category < 5 && longest_run(n, cards, &high, -1) == 5)
                casino_version.category = 5;
            if (casino_version.category < 6 && most_of_suit(n, cards, 0) >= 5)
                casino_version.category = 6;
            casino_version.primary = ranks[0];
            switch (casino_version.category)
            {
            case 5:
            case 9:
            case 10:
                casino_version.primary = high;
                break;
            case 2:
            case 3:
            case 4:
            case 7:
            case 8:
                i = 0;
                if (i < n)
                    do
                    {
                        if (ranks[i] != casino_version.rank && ranks[i] != casino_version.secondary)
                        {
                            casino_version.primary = ranks[i];
                            break;
                        }
                        ++i;
                    } while (i < n);
            }
            break;
        }
        p->category = casino_version.category;
        p->primary = casino_version.primary;
        p->rank = casino_version.rank;
        p->secondary = casino_version.secondary;
    }
}

/*
 * Longest run.
 * Original address: 0002:7714.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

int far _loadds longest_run(int n, int far *cards, int far *high, int suit)
{
    register int r, j;
    int count, best;
    best = 0;
    for (r = 14; r >= 5 && best < 5; r--)
    {
        count = 0;
        for (j = r; j > r - 5; j--)
            if (holds_card(n, cards, j, suit))
                ++count;
        if (count > best)
        {
            best = count;
            if (high)
                *high = r;
        }
    }
    return best;
}

/*
 * Holds card.
 * Original address: 0002:7789.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

int far _loadds holds_card(int n, int far *cards, int rank, int suit)
{
    register int i, total = n;
    i = 0;
    if (i < total)
        do
        {
            if (((*(card_rank__ranking_view2 *)card_rank)(cards[i]) == 1 ? 14 : (*(card_rank__ranking_view2 *)card_rank)(cards[i])) == (rank == 1 ? 14 : rank) && (suit < 0 || (*(card_suit__ranking_view2 *)card_suit)(cards[i]) == suit))
                return 1;
            ++i;
        } while (i < total);
    return 0;
}

/*
 * Most of suit.
 * Original address: 0002:780A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

int far _loadds most_of_suit(int n, int far *cards, int far *suit)
{
    register int i, best;
    int counts[4];
    register int k;
    best = 0;
    counts[0] = counts[1] = counts[2] = counts[3] = 0;
    i = 0;
    if (i < n)
        do
        {
            k = (*(card_suit__ranking_view2 *)card_suit)(cards[i]);
            if (++counts[k] > best)
            {
                best = counts[k];
                if (suit)
                    *suit = k;
            }
            ++i;
        } while (i < n);
    return best;
}

/*
 * Start turn.
 * Original address: 0002:787A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

void far _loadds start_turn(void)
{
    casino_version.player->timer = casino_version.wait;
    casino_version.room->flags |= 1;
    ask_turn();
}

/*
 * Ask turn.
 * Original address: 0002:789D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

void far _loadds ask_turn(void)
{
    switch (casino_version.room->state)
    {
    case 6:
    case 7:
        tell_user(0xa8, casino_version.names[casino_version.room->game], chips_text(casino_version.room->stake), usaptr);
        break;
    case 10:
        if (casino_version.room->pot > 0)
            tell_user(0x10a, chips_text(casino_version.room->pot - casino_version.account->bet), usaptr);
        else
            tell_user(0x103, usaptr);
        break;
    case 11:
        (*(show_own_hand__ranking_view2 *)show_own_hand)();
        tell_user(0x114, usaptr);
        break;
    case 8:
        tell_user(0xb2, casino_version.names[casino_version.room->game], usaptr);
        break;
    case 12:
        (*(show_hand__ranking_view2 *)show_hand)(casino_version.room->hand, usrnum, 1);
        (*(show_hand__ranking_view2 *)show_hand)(casino_version.account, usrnum, 1);
        ask_blackjack();
        break;
    }
}

/*
 * Ask blackjack.
 * Original address: 0002:7A07.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds ask_blackjack(void)
{
    register int n = 0;
    n += (*(may_surrender__ranking_view2 *)may_surrender)();
    n += (*(may_double__ranking_view2 *)may_double)();
    n += (*(may_split__ranking_view2 *)may_split)();
    (*(prfmsg__ranking *)prfmsg)(0xb5);
    if (n > 0)
    {
        (*(prfmsg__ranking *)prfmsg)(0xb6);
        if ((*(may_surrender__ranking_view2 *)may_surrender)())
        {
            (*(prfmsg__ranking *)prfmsg)(0xb7);
            if (--n > 0)
                (*(prfmsg__ranking *)prfmsg)(n > 1 ? 0xba : 0xbb);
        }
        if ((*(may_double__ranking_view2 *)may_double)())
        {
            (*(prfmsg__ranking *)prfmsg)(0xb8);
            if (--n > 0)
                (*(prfmsg__ranking *)prfmsg)(0xbb);
        }
        if ((*(may_split__ranking_view2 *)may_split)())
            (*(prfmsg__ranking *)prfmsg)(0xb9);
        (*(prfmsg__ranking *)prfmsg)(0xbc);
    }
    (*(prf__ranking *)prf)(text_empty_variant5);
    send_to(usrnum);
}

/*
 * Set phase.
 * Original address: 0002:7AB6.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds set_phase(int state)
{
    casino_version.room->flags &= ~1;
    switch (casino_version.room->state = state)
    {
    default:
        start_phase(0);
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 13:
    case 14:;
    }
}

/*
 * Start phase.
 * Original address: 0002:7B0B.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

void far _loadds start_phase(int reset)
{
    register int u, i;
    ranking_player far *p;
    u = casino_version.room->first;
    do
    {
        p = (*(handoff__ranking *)handoff)(u);
        p->bet = 0;
        p->flags &= ~4;
        end_turn(u);
        if (reset)
        {
            i = 0;
            do
            {
                *((long far *)((char far *)p + 0x1a) + i) = 0;
                ++i;
            } while (i < 4);
            p->balance = 0;
        }
    } while ((u = (*(next_user__ranking_view2 *)next_user)(u)) != casino_version.room->first);
    casino_version.room->pot = 0;
    casino_version.room->step = 0;
    switch (casino_version.room->state)
    {
    case 6:
    case 7:
        casino_version.room->turn = (*(first_active__ranking_view2 *)first_active)(casino_version.room->dealer_user);
        break;

    case 10:
        ++casino_version.room->round;
        if (casino_version.room->game == 1 || casino_version.room->game == 2)
            casino_version.room->opener = (*(best_hand__ranking_view2 *)best_hand)(0);
    case 11:
        casino_version.room->turn = (*(first_active__ranking_view2 *)first_active)(casino_version.room->opener);
        break;
    default:
        casino_version.room->turn = (*(next_active__ranking_view2 *)next_active)(casino_version.room->dealer_user);
        break;
    }
}

/*
 * End turn.
 * Original address: 0002:7C38.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

void far _loadds end_turn(int user)
{
    casino_version.room->flags &= ~1;
    if (user >= 0)
        (*(plroff__ranking *)plroff)(user)->timer = 0;
}

/*
 * Chips text.
 * Original address: 0002:7C67.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

char far *far _loadds chips_text(long n)
{
    return (*(spr2__ranking *)spr2)(text_value_chip_value, n, n == 1 ? 0 : 0x73);
}

/*
 * Tell user.
 * Original address: 0002:7C99.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds tell_user(int msg, ...)
{
    va_list args;
    va_start(args, msg);
    (*(vprfmsg__ranking *)vprfmsg)(msg, args);
    send_to(usrnum);
}

/*
 * Tell others.
 * Original address: 0002:7CD0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds tell_others(int msg, ...)
{
    va_list args;
    if (!(*(is_hidden__ranking_view2 *)is_hidden)(usrnum))
    {
        va_start(args, msg);
        (*(vprfmsg__ranking *)vprfmsg)(msg, args);
        send_table(usrnum, -1);
    }
}

/*
 * Tell table.
 * Original address: 0002:7D1E.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds tell_table(int msg, ...)
{
    va_list args;
    va_start(args, msg);
    (*(vprfmsg__ranking *)vprfmsg)(msg, args);
    send_table(-1, -1);
}

/*
 * Send to.
 * Original address: 0002:7D51.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds send_to(int user)
{
    register int u = user;
    if (u >= 0)
    {
        (*(plroff__ranking *)plroff)(u)->output_flags |= 0x20;
        (*(outprf__ranking *)outprf)(u);
    }
    prfptr = prfbuf;
}

/*
 * Send table.
 * Original address: 0002:7D9A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds send_table(int a, int b)
{
    register int u;
    for (u = casino_version.room->first; u >= 0; u = (*(next_user__ranking_view2 *)next_user)(u))
        if (u != a && u != b)
            send_to(u);
    (*(clrprf__ranking *)clrprf)();
}

/*
 * Test number.
 * Original address: 0002:7DD4.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

int far _loadds is_number(char far *s)
{
    char far *p = s;
    while (*p)
    {
        if (!isdigit(*p))
            break;
        p++;
    }
    return p != s && *p == '\0';
}

/*
 * Drop broke.
 * Original address: 0002:7E36.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds drop_broke(void)
{
    register int u, check;
    check = 1;
    if ((*(free_table__ranking_view2 *)free_table)(0))
        check = 0;
    for (u = casino_version.room->first; u >= 0; u = (*(plroff__ranking *)plroff)(u)->next)
    {
        if ((*(is_seated__ranking_view2 *)is_seated)(u) && (*(plroff__ranking *)plroff)(u)->credit <= 0 &&
            (!check || !(*(otstcrd__ranking *)otstcrd)(u, 1L, !casino_version.credit_mode)))
        {
            (*(reset_hand__ranking_view2 *)reset_hand)((*(handoff__ranking *)handoff)(u));
            (*(prfmsg__ranking *)prfmsg)(0x5f, (*(player_name__ranking_view2 *)player_name)(u));
            send_table(u, -1);
            (*(prfmsg__ranking *)prfmsg)(0x67);
            send_to(u);
        }
    }
}

/*
 * Start round.
 * Original address: 0002:7EF4.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds start_round(void)
{
    register int u;
    u = casino_version.room->first;
    do
    {
        (*(clear_hand__ranking_view2 *)clear_hand)((*(handoff__ranking *)handoff)(u));
        if ((*(is_seated__ranking_view2 *)is_seated)(u))
            (*(handoff__ranking *)handoff)(u)->flags |= 2;
    } while ((u = (*(next_user__ranking_view2 *)next_user)(u)) != casino_version.room->first);
    casino_version.room->phase = (*(rndint__ranking *)rndint)(0, 3);
    casino_version.room->flags |= 8;
}

/*
 * Advance player timers and send delayed prompts.
 * Original address: 0002:7F64.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -Od -O1 -Z- -Oc

void far _loadds tick_every_second(void)
{
    register int u;
    extern void far setmbk(void far *);
    setmbk(casino_version.mbk);
    for (u = 0; u < nterms; u++)
    {
        if ((*(in_casino__ranking_view2 *)in_casino)(u))
        {
            (*(select_user__ranking_view2 *)select_user)(u);
            if ((*(in_lounge__ranking *)in_lounge)())
            {
                if (casino_version.player->output_flags & 0x10)
                {
                    casino_version.player->output_flags &= ~0x10;
                    tell_user(0x89, casino_version.timeout - 1);
                }
            }
            else if ((*(is_turn__ranking *)is_turn)(usrnum) && --casino_version.player->timer == 0)
            {
                switch (casino_version.room->state)
                {
                case 6:
                case 7:
                    tell_others(0xa1, usaptr);
                    tell_user(0xab);
                    casino_version.account->flags &= ~2;
                    break;
                case 10:
                    if (casino_version.room->pot > 0)
                        (*(fold_hand__ranking_view2 *)fold_hand)(0x10d);
                    else
                    {
                        tell_others(0x105, usaptr);
                        tell_user(0x109);
                    }
                    break;
                case 11:
                    tell_others(0x117, usaptr);
                    tell_user(0x116);
                    break;
                case 8:
                    tell_others(0xa1, usaptr);
                    tell_user(0xac);
                    casino_version.account->flags &= ~2;
                    break;
                case 12:
                    tell_others(0xae, usaptr, (*(points_text__ranking_view2 *)points_text)(casino_version.account));
                    tell_user(0xad);
                    (*(next_hand__ranking_view2 *)next_hand)();
                    break;
                }
                end_turn(usrnum);
            }
        }
    }
    (*(send_prompts__ranking_view2 *)send_prompts)();
    (*(rtkick__ranking *)rtkick)(1, tick_every_second);
}

/*
 * Clear table.
 * Original address: 0002:8136.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds clear_table(int msg)
{
    register int u, message = msg;
    ranking_room far *saved = casino_version.room;
    for (u = saved->first; u >= 0;)
    {
        (*(select_user__ranking_view2 *)select_user)(u);
        u = casino_version.player->next;
        tell_user(message);
        if (regdemo && message == 0x12c)
        {
            (*(leave_casino__ranking_view2 *)leave_casino)();
            send_to(usrnum);
        }
        else
            (*(go_to_table__ranking_view2 *)go_to_table)(0);
    }
    casino_version.room = saved;
    reset_table();
}

/*
 * Reset table.
 * Original address: 0002:81BA.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

void far _loadds reset_table(void)
{
    void far *saved = casino_version.room->saved;
    (*(setmem__ranking *)setmem)(casino_version.room, 0x102, 0);
    casino_version.room->saved = saved;
    casino_version.room->dealer_user = -1;
    casino_version.room->opener = -1;
    casino_version.room->turn = -1;
    casino_version.room->first = -1;
}

/*
 * Deck is low.
 * Original address: 0002:822C.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -rd

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -G- -r

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Od -O -Z-

#pragma option -Od -O1 -Z- -Oc

int far _loadds deck_is_low(void)
{
    if (casino_version.room->count == casino_version.room->decks * 52)
        return 1;
    if ((*(count_players__ranking_view2 *)count_players)(1, 1, 1) * 7 > casino_version.room->count)
        return 1;
    return 0;
}

/* end of the macros of part07[TSC_C=1,__BORLANDC__=1040] */
#undef isdigit

/*
 * Advance each table whose house player is ready to act.
 * Original address: 0002:826E.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -Oc

void far _loadds run_tables()
{
    register int i;
    (*(setmbk__scheduler *)setmbk)((*(casino_version__scheduler *)&casino_version).mbk);
    for (i = 1; i < (*(casino_version__scheduler *)&casino_version).timeout; i++)
    {
        (*(casino_version__scheduler *)&casino_version).room = &(*(casino_version__scheduler *)&casino_version).rooms[i];
        if ((*(casino_version__scheduler *)&casino_version).room->state == 1)
            (*(check_house__scheduler *)check_house)();
        if ((*(count_players__scheduler *)count_players)(0, 1, 1) > 0 && !(*(count_players__scheduler *)count_players)(1, 0, 1))
        {
            if ((*(casino_version__scheduler *)&casino_version).room->pot)
                (*(tell_table__scheduler *)tell_table)((*(rndint__scheduler *)rndint)(0x12d, 0x12f), (*(casino_version__scheduler *)&casino_version).room->pot);
            (*(clear_table__scheduler *)clear_table)(0x12b);
        }
        else if ((*(in_round__scheduler *)in_round)())
        {
            switch ((*(count_players__scheduler *)count_players)(2, 1, 1))
            {
            case 0:
                (*(set_phase__scheduler *)set_phase)(1);
                break;
            case 1:
                (*(settle_round__scheduler *)settle_round)();
                break;
            }
        }
        if (!((*(casino_version__scheduler *)&casino_version).room->flags & 1))
        {
            switch ((*(casino_version__scheduler *)&casino_version).room->state)
            {
            case 1:
                (*(end_round__scheduler *)end_round)();
                (*(casino_version__scheduler *)&casino_version).room->next = (*(casino_version__scheduler *)&casino_version).room->kind == 4 ? (*(casino_version__scheduler *)&casino_version).room->current : next_active((*(casino_version__scheduler *)&casino_version).room->next);
                (*(start_phase__scheduler *)start_phase)(1);
                if ((*(casino_version__scheduler *)&casino_version).room->current >= 0)
                {
                    (*(prfmsg__scheduler *)prfmsg)(0x8c, player_name((*(casino_version__scheduler *)&casino_version).room->current));
                    (*(send_to__scheduler *)send_to)((*(casino_version__scheduler *)&casino_version).room->current);
                    (*(casino_version__scheduler *)&casino_version).room->flags |= 1;
                    break;
                }
                if ((*(casino_version__scheduler *)&casino_version).room->kind == 4)
                {
                    if ((*(deck_is_low__scheduler *)deck_is_low)())
                        (*(set_phase__scheduler *)set_phase)(3);
                    else
                    {
                        (*(start_round__scheduler *)start_round)();
                        (*(set_phase__scheduler *)set_phase)(8);
                    }
                    break;
                }
            case 2:
                if ((*(house_picks_game__scheduler *)house_picks_game)())
                    break;
            case 5:
                if ((*(casino_version__scheduler *)&casino_version).room->current >= 0)
                {
                    (*(prfmsg__scheduler *)prfmsg)(0x8c, player_name((*(casino_version__scheduler *)&casino_version).room->current));
                    (*(send_to__scheduler *)send_to)((*(casino_version__scheduler *)&casino_version).room->current);
                    (*(casino_version__scheduler *)&casino_version).room->flags |= 1;
                    break;
                }
            case 3:
                (*(shuffle_deck__scheduler *)shuffle_deck)();
                (*(tell_table__scheduler *)tell_table)(0x92, (*(casino_version__scheduler *)&casino_version).room->pot);
                if ((*(rndint__scheduler *)rndint)(1, 100) <= (*(casino_version__scheduler *)&casino_version).room->timer + 60)
                {
                    (*(casino_version__scheduler *)&casino_version).room->timer = 0;
                    if ((*(casino_version__scheduler *)&casino_version).room->kind == 4)
                    {
                        (*(start_round__scheduler *)start_round)();
                        (*(set_phase__scheduler *)set_phase)(8);
                    }
                    else if ((*(casino_version__scheduler *)&casino_version).room->state == 5)
                        (*(set_phase__scheduler *)set_phase)(6);
                    else
                        (*(set_phase__scheduler *)set_phase)(4);
                }
                else
                    (*(casino_version__scheduler *)&casino_version).room->timer += 10;
                break;
            case 4:
                (*(start_round__scheduler *)start_round)();
                (*(set_phase__scheduler *)set_phase)(7);
                if (!*(long far *)((char far *)(*(casino_version__scheduler *)&casino_version).room + 0xca))
                    (*(set_ante__scheduler *)set_ante)();
            case 6:
            case 7:
                (*(next_ante__scheduler *)next_ante)();
                break;
            case 9:
                (*(deal_round__scheduler *)deal_round)();
                break;
            case 10:
                (*(next_bet__scheduler *)next_bet)();
                break;
            case 11:
                (*(next_discard__scheduler *)next_discard)();
                break;
            case 8:
                (*(next_bj_bet__scheduler *)next_bj_bet)();
                break;
            case 12:
                (*(next_bj_play__scheduler *)next_bj_play)();
                break;
            case 13:
                (*(dealer_plays__scheduler *)dealer_plays)();
                break;
            case 14:
                (*(settle_round__scheduler *)settle_round)();
                break;
            }
        }
    }
    (*(send_prompts__scheduler *)send_prompts)();
    (*(rtkick__scheduler *)rtkick)((*(casino_version__scheduler *)&casino_version).interval, run_tables);
}

/*
 * Count casino.
 * Original address: 0002:8513.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds count_casino()
{
    register int i, n = 0;
    for (i = 0; i < nterms; i++)
        if ((*(in_casino__scheduler *)in_casino)(i))
            n++;
    return n;
}

/*
 * Test dealer.
 * Original address: 0002:853F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds is_dealer(int n)
{
    return (*(casino_version__scheduler *)&casino_version).room->current == n;
}

/*
 * Test membership in the lounge.
 * Original address: 0002:8560.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds in_lounge()
{
    return (*(casino_version__scheduler *)&casino_version).hand->count == 0;
}

/*
 * Test turn.
 * Original address: 0002:857A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

int far _loadds is_turn(register int n)
{
    return handoff(n)->count > 0 && ((*(casino_version__scheduler *)&casino_version).room->flags & 1) && (*(casino_version__scheduler *)&casino_version).room->owner == n;
}

/*
 * Plroff.
 * Original address: 0002:85BC.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

scheduler_player far *far _loadds plroff(int n)
{
    if (n < 0)
        return (scheduler_player far *)0;
    return (*(vdaoff__scheduler *)vdaoff)(n);
}

/*
 * Handoff.
 * Original address: 0002:85DC.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

scheduler_hand far *far _loadds handoff(int n)
{
    if (n < 0)
        return (scheduler_hand far *)((char far *)(*(casino_version__scheduler *)&casino_version).room + 14);
    return &plroff(n)->hand;
}

/*
 * Txv blackjack.
 * Original address: 0002:8604.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds txv_blackjack()
{
    (*(spr2__scheduler *)spr2)(text_value_variant3, (*(casino_version__scheduler *)&casino_version).message);
}

/*
 * Txv highest.
 * Original address: 0002:861C.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

void far _loadds txv_highest()
{
    (*(spr2__scheduler *)spr2)(text_value_variant3, (*(casino_version__scheduler *)&casino_version).timeout - 1);
}

/*
 * Cas stsrou.
 * Original address: 0002:8635.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

void far _loadds cas_stsrou()
{
    (*(setmbk__scheduler *)setmbk)((*(casino_version__scheduler *)&casino_version).mbk);
    (*(select_user__scheduler *)select_user)(usrnum);
    switch (status)
    {
    case 0xf0:
        switch (usrptr->substt)
        {
        case 0x1e7:
            if (!(*(showpage__scheduler *)showpage)((char far *)(*(casino_version__scheduler *)&casino_version).player + 0x1b1))
            {
                (*(enter_state__scheduler *)enter_state)(0x4e);
                (*(send_to__scheduler *)send_to)(usrnum);
            }
            return;
        }
    }
    (*(dfsthn__scheduler *)dfsthn)();
}

/*
 * Cas mcurou.
 * Original address: 0002:86B1.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -Oc

void far _loadds cas_mcurou()
{
    (*(audit_house__scheduler *)audit_house)();
}

/*
 * Cas huprou.
 * Original address: 0002:86BD.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -Oc

void far _loadds cas_huprou()
{
    if (usrptr->state == (*(casino_version__scheduler *)&casino_version).module)
    {
        (*(setmbk__scheduler *)setmbk)((*(casino_version__scheduler *)&casino_version).mbk);
        (*(select_user__scheduler *)select_user)(usrnum);
        (*(closefile__scheduler *)closefile)((char far *)(*(casino_version__scheduler *)&casino_version).player + 0x1b1);
        (*(btuclo__scheduler *)btuclo)(usrnum);
        if (usrptr->substt == 0x1e6)
        {
            (*(leave_casino__scheduler *)leave_casino)();
            (*(send_prompts__scheduler *)send_prompts)();
        }
        (*(clrprf__scheduler *)clrprf)();
    }
}

/*
 * Cas finrou.
 * Original address: 0002:873A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -O-c

#pragma option -Oc

void far _loadds cas_finrou()
{
    if (errcod)
        (*(audit_house__scheduler *)audit_house)();
    (*(clsmsg__scheduler *)clsmsg)((*(casino_version__scheduler *)&casino_version).mbk);
    (*(clsbtv__scheduler *)clsbtv)((*(casino_version__scheduler *)&casino_version).db);
}
