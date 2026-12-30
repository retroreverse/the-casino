#ifdef GCWINNT
/***************************************************************************
 *   PROMPT.C                                                              *
 *                                                                         *
 *   What msgreprompt() calls in a module without a show_prompt() of its own.*
 ***************************************************************************/
#else
/***************************************************************************
 *   PROMPT.C                                                              *
 *                                                                         *
 *   What msgreprompt() calls in a module without its own show_prompt().   *
 ***************************************************************************/
#endif

#ifdef GCWINNT
/* An int here, although SFALIBI.H and its caller say short: the 16-bit version
   of the library did not have to tell them apart. */

int
#else
void
#endif
show_prompt(
int substt)
{
#ifdef GCWINNT
     return(substt);
#endif
}
