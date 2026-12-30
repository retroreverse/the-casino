#ifdef GCWINNT
/***************************************************************************
 *   SHOWFILE.C                                                            *
 *                                                                         *
 *   Show a text file, as fast as the channel can send it.  Status 240 asks*
 *   for the next part.                                                    *
 ***************************************************************************/
#else
/***************************************************************************
 *                                                                         *
 *   SHOWFILE.C                                                            *
 *                                                                         *
 *   Paged display of a text file for The Casino.  showopen() opens the   *
 *   file and starts the display, showpage() sends as much of it as the    *
 *   player's output buffer will take, and closefile() closes it again.    *
 *   readline() reads one line at a time, treating CR, LF or CR LF as      *
 *   the end of a line.                                                    *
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
FILE *                             /* returns NULL if there is no such file  */
showopen(
char *name)
#else
/*
Opens the named file for reading.  When it opens, the status code 0xF0 is
injected into the player's channel (btuinj(), the "cycle again" status
that makes the kernel call the state routine once more) and cncall() runs
the rest of the input line, so that showpage() is reached on the next cycle.

Returns the open file, or NULL when it cannot be opened.
*/
FILE* showopen(            /* open a text file for paged display   */
               char* name) /*   path of the file                   */
#endif
{
#ifdef GCWINNT
     FILE *fp;
#else
  FILE* fp;
#endif

#ifdef GCWINNT
     regguard();
     if ((fp=fopen(name,"rb")) != NULL) {
          btuinj(usrnum,240);
          cncall();
     }
     return(fp);
#else
  regguard();
  /* the file opened */
  if ((fp = fopen(name, "rb")) != NULL) {
    /* make the channel call for the first page */
    btuinj(usrnum, 0xF0);
    /* the rest of the command line is not used */
    cncall();
  }
  return (fp);
#endif
}

#ifdef GCWINNT
short                              /* returns 0 at the end of the file       */
showpage(
FILE **fpp)
#else
/*
Sends the next page of the open file.  Nothing is sent unless the player's
output buffer is empty (btuoba() equals outbsz-1); at most 1024 bytes are
queued, a line at a time
(each line goes through prf() as its own format string, so a % in the file
is read as a format code).  When the file has run out and nothing was
queued, the file is closed and 0 is returned; otherwise the page is sent
and 1 is returned, so that the caller keeps going.
*/
int showpage(            /* send the next page of the file       */
             FILE** fpp) /*   the open file (closed at its end)  */
#endif
{
#ifdef GCWINNT
     char line[256];
     short space,n;
#else
  char line[0x100];
  int room, n;
#endif

#ifdef GCWINNT
     if ((space=btuoba(usrnum)) == outbsz-1) {
          if ((space=space < 1024 ? space : 1024) > 256) {
               clrprf();
               do {
                    if ((n=readline(line,256,*fpp)) == 0) {
                         break;
                    }
                    prf(line);
                    space-=n;
               } while (space > 256);
               if (!*prfbuf) {
                    closefile(fpp);
                    return(0);
               }
               xlttxv(prfbuf,outbsz);
               outprf(usrnum);
          }
     }
     btuinj(usrnum,240);
     return(1);
#else
  /* send only when the output buffer is empty */
  if ((room = btuoba(usrnum)) == outbsz - 1) {
    if ((room = (room < 0x400 ? room : 0x400)) > 0x100) {
      /* fill the output buffer with lines of the file */
      clrprf();
      do {
        if ((n = readline(line, 0x100, *fpp)) == 0) {
          break;
        }
        prf(line);
        room -= n;
      } while (room > 0x100);
      /* nothing was read: the file is finished */
      if (*prfbuf == '\0') {
        closefile(fpp);
        return (0);
      }
      /* put in the user's text variables and send the page */
      xlttxv(prfbuf, outbsz);
      outprf(usrnum);
    }
  }
  /* ask for the next page */
  btuinj(usrnum, 0xF0);
  return (1);
#endif
}

#ifdef GCWINNT
void
closefile(
FILE **fpp)
#else
/*
Closes the file *fpp points to, if it is open, and sets the handle to NULL
so that a second call does nothing.
*/
void closefile(            /* close a file and forget the handle   */
               FILE** fpp) /*   handle to close, set to NULL       */
#endif
{
#ifdef GCWINNT
     if (*fpp) {
          fclose(*fpp);
          *fpp=NULL;
     }
#else
  if (*fpp != NULL) {
    fclose(*fpp);
    *fpp = NULL;
  }
#endif
}

#ifdef GCWINNT
short                              /* returns its length                     */
readline(                          /* read a line, which ends with one \r    */
char *line,
short size,
FILE *fp)
#else
/*
Reads one line of at most size-1 characters into buf and ends it with a
NUL.  A CR, an LF-less CR or a CR LF pair ends the line and is stored as a
single CR; the end of the file also ends it.

Returns the number of characters stored, so 0 means the end of the file.
*/
int readline(           /* read one line, CR/LF/CRLF ends it    */
                    char* buf, /*   where the line is built            */
                    int size,  /*   size of buf                        */
                    FILE* fp)  /*   file to read                       */
#endif
{
#ifdef GCWINNT
     short n,c;
#else
  int n, c;
#endif

#ifdef GCWINNT
     n=0;
     while (n < size-1) {
          if ((c=fgetc(fp)) == EOF) {
               break;
          }
          if (c == '\r') {
               if ((c=fgetc(fp)) != '\n') {
                    ungetc(c,fp);
               }
               line[n++]='\r';
               break;
          }
          line[n++]=c;
     }
     line[n]='\0';
     return(n);
#else
  /* nothing read yet */
  n = 0;
  while (n < size - 1) {
    /* end of file ends the line */
    if ((c = fgetc(fp)) == EOF) {
      break;
    }
    /* CR ends the line; a LF after it is part of it */
    if (c == '\r') {
      if ((c = fgetc(fp)) != '\n') {
        /* something else after the CR belongs to the next line */
        ungetc(c, fp);
      }
      buf[n++] = '\r';
      break;
    }
    buf[n++] = c;
  }
  /* end the text */
  buf[n] = '\0';
  return (n);
#endif
}
