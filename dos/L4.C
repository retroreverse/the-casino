/* Casino: generated from the local naming catalog. */
#include "L4.H"

/*
 * Time text.
 * Original address: 0004:0000.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds time_text(int f)
{
    return format_time(f, time_now());
}

/*
 * Date text.
 * Original address: 0004:001D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds date_text(int f)
{
    return format_date(f, date_today());
}

/*
 * Weekday text.
 * Original address: 0004:003A.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds weekday_text(int f)
{
    return format_weekday(f, date_today());
}

/*
 * Format time.
 * Original address: 0004:0057.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds format_time(int format, int time)
{
    register int f = format, t = time;
    char far *s;
    int minute, second, pm;
    register int hour;
    s = next_text();
    pm = 0;
    if ((hour = (t >> 11) & 31) >= 12)
    {
        pm = 1;
        if (f != 0 && f != 10)
        {
            if ((hour %= 12) == 0)
                hour = 12;
        }
    }
    minute = (t >> 5) & 63;
    second = t & 31;
    sprintf(s, f >= 10 ? D(0x141) : D(0x14b), hour, minute, second);
    switch (f)
    {
    case 2:
    case 3:
    case 6:
    case 7:
    case 12:
    case 13:
    case 16:
    case 17:
        strcat(s, D(0x15a));
    }
    switch (f)
    {
    default:
        strcat(s, pm ? D(0x15c) : D(0x15e));
        if (f % 2)
            strcat(s, D(0x160));
    case 0:
    case 1:
    case 10:
    case 11:
        break;
    }
    if ((f >= 2 && f <= 5) || (f >= 12 && f <= 15))
        capitals(s);
    return s;
}

/*
 * Format date.
 * Original address: 0004:01B2.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

char far *far _loadds format_date(int format, int date)
{
    register int f = format;
    register int day;
    int month, year;
    char far *s;
    unsigned char sep;
    s = next_text();
    if ((month = (date >> 5) & 15) <= 0)
        month = 1;
    if ((day = date & 31) <= 0)
        day = 1;
    year = ((date >> 9) & 127) + 1980;
    sprintf(D(0x1c), f > 19 ? D(0x1b8) : D(0x1bb), months[month]);
    sprintf(D(0x26), f > 8 ? D(0x1c2) : D(0x146), f > 8 ? year : year % 100);
    if ((f > 2 && f < 6) || (f > 11 && f < 15) || f == 18 || f == 20)
        capitals(D(0x1c));
    switch (f % 3)
    {
    case 0:
        sep = ' ';
        break;
    case 1:
        sep = '/';
        break;
    default:
        sep = '-';
    }
    switch (f)
    {
    case 0:
    case 1:
    case 2:
    case 9:
    case 10:
    case 11:
        sprintf(s, D(0x1c7), month, sep, day, sep, D(0x26));
        break;
    case 18:
    case 19:
    case 20:
    case 21:
        sprintf(s, D(0x1d6), D(0x1c), day, D(0x26));
        break;
    default:
        sprintf(s, D(0x1e2), day, sep, D(0x1c), sep, D(0x26));
    }
    return s;
}

/*
 * Format weekday.
 * Original address: 0004:0349.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds format_weekday(int format, int date)
{
    register int f = format;
    char far *s;
    s = next_text();
    sprintf(s, D(0x1b8), weekdays[day_of_week(date)]);
    if (f % 2)
        capitals(s);
    if (f == 0)
        s[1] = 0;
    else if (f < 3)
        s[2] = 0;
    else if (f < 5)
        s[3] = 0;
    return s;
}

/*
 * Day of week.
 * Original address: 0004:03D8.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds day_of_week(int date)
{
    register int day;
    day = day_number(date) % 7 + 2;
    if (day > 6)
        day -= 7;
    return day;
}

/*
 * Date today.
 * Original address: 0004:0402.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds date_today(void)
{
    union REGS r;
    r.h.ah = 0x2a;
    intdos(&r, &r);
    return ((r.x.cx - 1980) << 9) + (r.h.dh << 5) + r.h.dl;
}

/*
 * Time now.
 * Original address: 0004:0441.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds time_now(void)
{
    union REGS r;
    r.h.ah = 0x2c;
    intdos(&r, &r);
    return (r.h.ch << 11) + (r.h.cl << 5) + r.h.dh;
}

/*
 * Parse date.
 * Original address: 0004:047D.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds parse_date(char far *s)
{
    int month, day, year;
    switch (sscanf(s, D(0x228), &month, &day, &year))
    {
    case 2:
        year = (((date_today() >> 9) & 127) + 1980) % 100;
    case 3:
        return (((year + (year < 80 ? 2000 : 1900)) - 1980) << 9) + (month << 5) + day;
    default:
        return -1;
    }
}

/*
 * Parse time.
 * Original address: 0004:04F8.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds parse_time(char far *s)
{
    int h, m, sec;
    switch (sscanf(s, D(0x231), &h, &m, &sec))
    {
    case 3:
        return (h << 11) + (m << 5) + sec;
    case 2:
        return (h << 11) + (m << 5);
    }
    return -1;
}

/*
 * Day number.
 * Original address: 0004:0556.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds day_number(int date)
{
    register int days;
    register int d;
    int month;
    register int year, years;
    d = date;
    year = ((d >> 9) & 127) + 1980;
    years = year - 1980;
    month = (d >> 5) & 15;
    days = years * 365 + (years + 3) / 4;
    days += cumulative[month];
    if (is_leap_year(year) && month > 2)
        ++days;
    days += d & 31;
    return days - 1;
}

/*
 * Date of day.
 * Original address: 0004:05C0.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds date_of_day(int day)
{
    register int days = day;
    register int year = 1980;
    int month, yearlength;
    while ((yearlength = 365 + is_leap_year(year)) <= days)
    {
        days -= yearlength;
        ++year;
    }
    for (month = 1; month <= 12; month++)
    {
        if (days_in_month(month, year) > days)
            break;
        days -= days_in_month(month, year);
    }
    return ((year - 1980) << 9) + (month << 5) + days + 1;
}

/*
 * Test date.
 * Original address: 0004:062F.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds is_date(char far *s)
{
    register int day;
    int year;
    register int date, month;
    if ((date = parse_date(s)) != -1)
    {
        month = (date >> 5) & 15;
        day = date & 31;
        year = ((date >> 9) & 127) + 1980;
        if (month >= 1 && month <= 12 && day >= 1 && days_in_month(month, year) >= day)
            return 1;
    }
    return 0;
}

/*
 * Days in month.
 * Original address: 0004:0693.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds days_in_month(int month, int year)
{
    register int m;
    register int days;
    m = month;
    days = cumulative[m + 1] - cumulative[m];
    if (is_leap_year(year) && m == 2)
        ++days;
    return days;
}

/*
 * Test leap year.
 * Original address: 0004:06CD.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

int far _loadds is_leap_year(int year)
{
    if ((year & 3) == 0)
        return 1;
    return 0;
}

/*
 * Capitals.
 * Original address: 0004:06E7.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

void far _loadds capitals(char far *s)
{
    while (*s)
    {
        *s = toupper(*s);
        ++s;
    }
}

/*
 * Next text.
 * Original address: 0004:0716.
 */
#pragma option -a- -Od -O -Z- -G- -k -r

#pragma pack()

#pragma option -k-

#pragma option -Od -O1 -Z- -Oc

#pragma option -Og

#pragma option -Od -O1 -Z- -Oc

char far *far _loadds next_text(void)
{
    nextindex = (nextindex + 1) % 10;
    return (char far *)(D(0x77) + nextindex * 20);
}
