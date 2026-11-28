#include    "_ls.h"

static char s_type;
static char s_perms [10];
static char s_inode [10];
static char s_note;
static char s_hlink [10];
static char s_slink [100];
static char s_owner [10];
static char s_group [10];
static char s_age;
static char s_aged  [LEN_TERSE];
static char s_unit;
static char s_size  [LEN_TERSE];
static char s_dense;
static char s_name  [LEN_PATH];
static char s_recd  [150];

/*> if (my.m_detail == LS_LONG) {                                                                                                                                                                                                                                                                                                                                                                                                                                                                      <* 
 *>    /+> if (c % 25 == 0)      printf ("ref t tdesc····· ·uid owner······· ·gid group······· ··prm perms····· pdisp····· age r used l allc pct d maj min inode·· hash···································· Ï\n");   <+/                                                                                                                                                                                                                                                                               <* 
 *>    /+> else if (c % 5 == 0)  printf ("Ï·· Ï Ï········· Ï··· Ï··········· Ï··· Ï··········· Ï···· Ï········· Ï········· Ï·· Ï Ï··· Ï Ï··· Ï·· Ï Ï·· Ï·· Ï······ Ï······································· Ï\n");   <+/                                                                                                                                                                                                                                                                               <* 
 *>    if (c % 25 == 0)      printf ("\n´·· t tdesc····· ·uid owner······· ·gid group······· ··prm s x perms····· pdisp····· age r used l allc pct d maj min inode·· hash···································· ext······· format··· mime····· i k len t q name································································································ link································································································ Ï\n\n");                            <* 
 *>    else if (c % 5 == 0)  printf ("\n´·· ´ ´········· ´··· ´··········· ´··· ´··········· ´···· ´ ´ ´········· ´········· ´·· ´ ´··· ´ ´··· ´·· ´ ´·· ´·· ´······ ´······································· ´········· ´········ ´········ ´ ´ ´·· ´ ´ ´··································································································· Ï\n\n");                                                                                                                                 <* 
 *>    if (x_type == YENV_SYM) {                                                                                                                                                                                                                                                                                                                                                                                                                                                                       <* 
 *>       printf ("%3d %c %-10.10s    - -···········    - -···········     - - - -········· -········· ··- - ···- - ···- ··- - -·· -·· %-7.7s -······································· %-10.10s %-9.9s %-9.9s %c %c %3d %c %c %-100.100s %s\n", c, x_type, x_tdesc, x_tinode, x_ext, x_format, x_mime, x_imp, x_keep, a_len, x_trunc, x_quality, a_name, x_link);                                                                                                                                      <* 
 *>    } else {                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        <* 
 *>       printf ("%3d %c %-10.10s %4d %-12.12s %4d %-12.12s %5o %c %c %-10.10s %-10.10s %-3.3s %c %-4.4s %c %-4.4s %3d %c %-3.3s %-3.3s %-7.7s %-40.40s %-10.10s %-9.9s %-9.9s %c %c %3d %c %c %-100.100s %s\n", c, x_type, x_tdesc, x_uid, x_owner, x_gid, x_group, x_prm, x_super, x_exec, x_perms, x_pdisp, x_aged, x_recent, x_used, x_large, x_size, x_pct, x_dense, x_tmajor, x_tminor, x_tinode, x_hash, x_ext, x_format, x_mime, x_imp, x_keep, a_len, x_trunc, x_quality, a_name, x_link);   <* 
 *>    }                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               <* 
 *> }                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  <*/
char
SHOW__exim              (char a_path [LEN_FULL], int c, char c_exim, char c_detail, char c_titles)
{
   char       *x_otitle    = "name·······························································································> Ï";
   char       *x_ospace    = "´··································································································> Ïæ";
   char       *x_oheader   = "#·name·····························································································> Ï";
   char       *x_obreak    = "#··································································································> Ïæ";
   char       *x_stitle    = "t age used name·······························································································> Ï";
   char       *x_sspace    = "´ ´·· ´··· ´··································································································> Ïæ";
   char       *x_sheader   = "# age used name·······························································································> Ï";
   char       *x_sbreak    = "# ··- ···- -·································································································> Ï";
   char       *x_mtitle    = "t owner······· group······· pdisp···· age used name·······························································································> Ï";
   char       *x_mspace    = "´ ´··········· ´··········· ´········ ´·· ´··· ´··································································································> Ïæ";
   char       *x_mheader   = "# owner······· group······· pdisp···· age used name·······························································································> Ï";
   char       *x_mbreak    = "# -··········· -··········· -········ ··- ···- -··································································································> Ï";
   char       *x_ltitle    = "t ·uid owner······· ·gid group······· ··prm s x perms···· pdisp···· age used maj min name·······························································································> Ï";
   char       *x_lspace    = "´ ´··· ´··········· ´··· ´··········· ´···· ´ ´ ´········ ´········ ´·· ´··· ´·· ´·· ´··································································································> Ïæ";
   char       *x_lheader   = "# ·uid owner······· ·gid group······· ··prm s x perms···· pdisp···· age used maj min name·······························································································> Ï";
   char       *x_lbreak    = "# ···- -··········· ···- -··········· ····- - - -········ -········ ··- ···- -·· -·· -··································································································> Ï";
   char       *x_ftitle    = "´·· t tdesc···· ·uid owner······· ·gid group······· ··prm s x perms···· pdisp···· age r used l allc pct d maj min inode·· hash···································· ext······· format··· mime····· i k len t q name·······························································································> Ï";
   char       *x_fspace    = "´·· ´ ´········ ´··· ´··········· ´··· ´··········· ´···· ´ ´ ´········ ´········ ´·· ´ ´··· ´ ´··· ´·· ´ ´·· ´·· ´······ ´······································· ´········· ´········ ´········ ´ ´ ´·· ´ ´ ´··································································································> Ïæ";
   char       *x_fheader   = "#·· t tdesc···· ·uid owner······· ·gid group······· ··prm s x perms···· pdisp···· age r used l allc pct d maj min inode·· hash···································· ext······· format··· mime····· i k len t q name·······························································································> Ï";
   char       *x_fbreak    = "#·· - -········ ···- -··········· ···- -··········· ····- - - -········ -········ ··- - ···- - ···- ··- - -·· -·· -······ -······································· -········· ´········ ´········ ´ ´ ´·· ´ ´ ´··································································································> Ï";
   char       *t            = x_otitle;
   char       *s            = x_ospace;
   char       *h            = x_obreak;
   char       *b            = x_obreak;
   /*---(configure content)--------------*/
   switch (c_detail) {
   case LS_ONE     :  t = x_otitle; s = x_ospace;  h = x_oheader;  b = x_obreak;  break;
   case LS_SHORT   :  t = x_stitle; s = x_sspace;  h = x_sheader;  b = x_sbreak;  break;
   case LS_MEDIUM  :  t = x_mtitle; s = x_mspace;  h = x_mheader;  b = x_mbreak;  break;
   case LS_LONG    :  t = x_ltitle; s = x_lspace;  h = x_lheader;  b = x_lbreak;  break;
   case LS_FULL    :  t = x_ftitle; s = x_fspace;  h = x_fheader;  b = x_fbreak;  break;
   }
   /*---(handle openning)----------------*/
   if (c == 0) {
      if ( c_exim == 'y') {
         printf ("#!/usr/local/bin/gyges\n");
         printf ("\n");
         printf ("## %s\n", P_ONELINE);
         printf ("## version    å%s: %sæ\n", P_VERNUM, P_VERTXT);
         printf ("## report     åexported directory listingæ\n");
         printf ("## path       å%sæ\n", a_path);
         printf ("\n");
         printf ("#ú titles  %3då%sæ\n", strlen (t), t);
         printf ("#ù spacing %3då%sæ\n", strlen (s), s);
      } else if (c_titles == 'y') {
         printf ("## directory listing\n");
         printf ("## %s\n", a_path);
      }
   }
   /*---(handle titles)------------------*/
   if (c_titles == 'y') {
      if      (c % 25 == 0) printf ("\n%s\n\n", h);
      else if (c %  5 == 0) printf ("\n%s\n\n", b);
   }
   /*---(handle closing)-----------------*/
   if (c == -1) {
      if (c_titles == 'y' && c %  5 >= 3) printf ("\n%s\n", b);
      if (c_exim   == 'y')                printf ("\n# end-of-data.  fatto, completare, finito, morto, sepolta, y la signora grassa sta cantando.\n");
   }
   /*---(complete)-----------------------*/
   return 0;
}

char
SHOW__titles            (int c, char c_titles)
{
   char       *x_ospace    = "#··································································································> Ïæ";
   char       *x_sspace    = "# ´·· ´··· ´··································································································> Ïæ";
   char       *x_mspace    = "# ´··········· ´··········· ´········· ´·· ´··· ´··································································································> Ïæ";
   char       *x_lspace    = "# ´··· ´··········· ´··· ´··········· ´···· ´ ´ ´········· ´········· ´·· ´··· ´·· ´·· ´··································································································> Ïæ";
   char       *x_fspace    = "#·· ´ ´········· ´··· ´··········· ´··· ´··········· ´···· ´ ´ ´········· ´········· ´·· ´ ´··· ´ ´··· ´·· ´ ´·· ´·· ´······ ´······································· ´········· ´········ ´········ ´ ´ ´·· ´ ´ ´··································································································> Ïæ";
   if (c_titles != 'y')  return 0;
   switch (my.m_detail) {
   case LS_MEDIUM :
   case LS_LONG   :  printf("--  --ugo--  age  size  -  name------------------------------------");  break;
   case LS_SHORT  :  printf("t  age size  name----------------");   break;
   case LS_ONE    :  printf("name----------------");  break;
   default        :  printf("t  age size  name----------------");   break;
   }
   switch (my.c_sort) {
   case LS_NAME   :  printf(" (by name)\n");
   case LS_SIZE   :  printf(" (by size)\n");
   case LS_DATE   :  printf(" (by date)\n");
   default        :  printf("\n");
   }
   /*---(complete)-----------------------------------*/
   return 0;
}

char
SHOW__breaks            (void)
{
   if (my.m_titles != 'y')  return 0;
   switch (my.m_detail) {
   case LS_MEDIUM :
   case LS_LONG   :
      if (my.c_term == 'y')  printf("--  ·······  ···  ····  ·  --····································--");
      else                   printf("--  -------  ---  ----  -  ----------------------------------------");
      break;
   case LS_SHORT  :  printf("t  age size  name----------------");   break;
   case LS_ONE    :  printf("name----------------");  break;
   default        :  printf("t  age size  name----------------");   break;
   }
   switch (my.c_sort) {
   case LS_NAME   :  printf(" (by name)\n");
   case LS_SIZE   :  printf(" (by size)\n");
   case LS_DATE   :  printf(" (by date)\n");
   default        :  printf("\n");
   }
   /*---(complete)-----------------------------------*/
   return 0;
}

char
SHOW__totals            (void)
{
   if (my.m_titles != 'y')  return 0;
   printf ("  --- %s : showing %d (%dd %dh, %df %dh) of %d total (%dd %dh, %df %dh)\n",
         (my.i_entry == my.a_entry) ? "FULL" : "partial",
         my.i_entry, my.i_dirs, my.i_hdirs, my.i_files, my.i_hids,
         my.a_entry, my.a_dirs, my.a_hdirs, my.a_files, my.a_hids);
   /*---(complete)-----------------------------------*/
   return 0;
}

/*> char                                                                              <* 
 *> SHOW__prepare            (void)                                                   <* 
 *> {                                                                                 <* 
 *>    s_type  = '-';                                                                 <* 
 *>    strcpy (s_name  , "");                                                         <* 
 *>    strcpy (s_perms , "");                                                         <* 
 *>    strcpy (s_inode , "");                                                         <* 
 *>    s_note  = ' ';                                                                 <* 
 *>    strcpy (s_hlink , "");                                                         <* 
 *>    strcpy (s_slink , "");                                                         <* 
 *>    strcpy (s_owner , "");                                                         <* 
 *>    strcpy (s_group , "");                                                         <* 
 *>    s_age   = '-';                                                                 <* 
 *>    strcpy (s_aged  , "");                                                         <* 
 *>    s_unit  = '-';                                                                 <* 
 *>    strcpy (s_size  , "");                                                         <* 
 *>    s_dense = '-';                                                                 <* 
 *>    strcpy  (s_recd  , "");                                                        <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

/*> char                                                                                           <* 
 *> SHOW__perms             (tSTAT s, char a_detail, char a_perms [10])                            <* 
 *> {                                                                                              <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                    <* 
 *>    char        rce         =  -10;                                                             <* 
 *>    char        t           [10]        = "";                                                   <* 
 *>    char        o           =  '-';                                                             <* 
 *>    char        g           =  '-';                                                             <* 
 *>    char        c           =  '·';                                                             <* 
 *>    /+---(defense)------------------------+/                                                    <* 
 *>    --rce;  if (a_perms == NULL) return rce;                                                    <* 
 *>    /+---(prepare)------------------------+/                                                    <* 
 *>    switch (s.st_uid) {                                                                         <* 
 *>    case    0 : o = 'r'; break;                                                                 <* 
 *>    case 1000 : o = 'm'; break;                                                                 <* 
 *>    }                                                                                           <* 
 *>    switch (s.st_gid) {                                                                         <* 
 *>    case    0 : g = 'r'; break;                                                                 <* 
 *>    case  100 : g = 'u'; break;                                                                 <* 
 *>    }                                                                                           <* 
 *>    /+---(prepare)------------------------+/                                                    <* 
 *>    snprintf (t, 10, "%06o", s.st_mode);                                                        <* 
 *>    /+---(assign perms)-------------------+/                                                    <* 
 *>    switch (a_detail) {                                                                         <* 
 *>       /+> case LS_MEDIUM : case LS_LONG :                                                <*    <* 
 *>        *>    snprintf (a_perms, 10, "%s", t);                                            <*    <* 
 *>        *>    break;                                                                      <+/   <* 
 *>    default :                                                                                   <* 
 *>       /+> snprintf (a_perms, 10, "%c%c %c%c %c", o, t[3], g, t[4], t[5]);             <*       <* 
 *>        *> if (a_perms [2] == '0')  a_perms [2] = '-';                                 <*       <* 
 *>        *> if (a_perms [5] == '0')  a_perms [5] = '-';                                 <+/      <* 
 *>       snprintf (a_perms, 10, "%c%c%c %c %c", t[3], t[4], t[5], o, g);                          <* 
 *>       if (my.c_term != 'y')  c = '-';                                                          <* 
 *>       if (a_perms [0] == '0')  a_perms [0] = c;                                                <* 
 *>       if (a_perms [1] == '0')  a_perms [1] = c;                                                <* 
 *>       if (a_perms [2] == '0')  a_perms [2] = c;                                                <* 
 *>       break;                                                                                   <* 
 *>    }                                                                                           <* 
 *>    /+---(complete)-----------------------+/                                                    <* 
 *>    return 0;                                                                                   <* 
 *> }                                                                                              <*/

/*> char                                                                              <* 
 *> SHOW__type               (tSTAT s)                                                <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        t           [10]        = "";                                      <* 
 *>    /+---(prepare)------------------------+/                                       <* 
 *>    snprintf (t, 10, "%06o", s.st_mode);                                           <* 
 *>    /+---(assign type)--------------------+/                                       <* 
 *>    if      (S_ISREG (s.st_mode)) {                                                <* 
 *>       if      (t [2] > '0')       s_type = 's';                                   <* 
 *>       else if (my.c_term == 'y')  s_type = '·';                                   <* 
 *>       else                        s_type = '-';                                   <* 
 *>    }                                                                              <* 
 *>    else if (S_ISDIR  (s.st_mode))   s_type = 'd';                                 <* 
 *>    else if (S_ISLNK  (s.st_mode))   s_type = '>';                                 <* 
 *>    else if (S_ISCHR  (s.st_mode))   s_type = 'c';                                 <* 
 *>    else if (S_ISBLK  (s.st_mode))   s_type = 'b';                                 <* 
 *>    else if (S_ISFIFO (s.st_mode))   s_type = 'p';                                 <* 
 *>    else                             s_type = 'x';                                 <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

/*> char                                                                              <* 
 *> SHOW__age                 (tSTAT s)                                               <* 
 *> {                                                                                 <* 
 *>    ystrlage  (s.st_mtime, 'U', s_aged);                                           <* 
 *>    if (my.c_term != 'y')   ystrldchg (s_aged, '·', ' ', LEN_TERSE);               <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

/*> char                                                                              <* 
 *> SHOW__size                (tSTAT s)                                               <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    int         x_size      =    0;                                                <* 
 *>    char        x_unit      =  'b';                                                <* 
 *>    int         x_pct       =    0;                                                <* 
 *>    char        x_full      =  '´';                                                <* 
 *>    char        x_empty     =  '·';                                                <* 
 *>    x_pct  = (int) (((float) s.st_size / (s.st_blocks * 512)) * 10);               <* 
 *>    if (my.c_term != 'y')  {                                                       <* 
 *>       if (S_ISDIR  (s.st_mode))  x_full  = ' ';                                   <* 
 *>       else                       x_full  = '*';                                   <* 
 *>       x_empty = ' ';                                                              <* 
 *>    }                                                                              <* 
 *>    if      (x_pct >  9) s_dense = x_full;                                         <* 
 *>    else if (x_pct <= 0) s_dense = x_empty;                                        <* 
 *>    else                 s_dense = x_pct + '0';                                    <* 
 *>    ystrlsize (s.st_size, 'U', s_size);                                            <* 
 *>    if (my.c_term != 'y')   ystrldchg (s_size, '·', ' ', LEN_TERSE);               <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

char
SHOW__other              (tSTAT s)
{
   /*---(locals)-----------+-----+-----+-*/
   int         links       =    0;
   int         c           =    0;
   tSTAT       t;
   char        x_type      =  '-';
   char        x_slink     [100] = "";
   /*---(gather others)------------------*/
   links = s.st_nlink;
   if (links > 999) links = 999;
   if (S_ISREG (t.st_mode) && links > 1)   s_note = '+';
   else if (my.c_term == 'y')              s_note = '·';
   else                                    s_note = ' ';
   snprintf (s_hlink, 10, "%03d", links);
   if (S_ISLNK  (s.st_mode))  {
      c = readlink (s_name, x_slink, 100);
      if (c < 0)  c = 0;
      x_slink [c] = '\0';
      lstat (x_slink, &t);
      if      (S_ISREG  (t.st_mode)) {
         if (my.c_term == 'y')  x_type = '·';
         else                   x_type = '-';
      }
      else if (S_ISDIR  (t.st_mode))  x_type = 'd';
      else if (S_ISLNK  (t.st_mode))  x_type = '>';
      else if (S_ISCHR  (t.st_mode))  x_type = 'c';
      else if (S_ISBLK  (t.st_mode))  x_type = 'b';
      else if (S_ISFIFO (t.st_mode))  x_type = 'p';
      else                            x_type = 'x';
      if (my.c_term == 'y')   sprintf (s_slink, " Ö%c %s", x_type, x_slink);
      else                    sprintf (s_slink, "-> [%c] %s", x_type, x_slink);
   }
   snprintf (s_inode, 10, "%07x", (int) s.st_ino);
   /*> if (s.st_uid == 0)                                                             <*/
   snprintf (s_owner, 10, "%04d", s.st_uid);
   snprintf (s_group, 10, "%04d", s.st_gid);
   /*---(complete)-----------------------*/
   return 0;
}

char
SHOW__current           ()
{
   /*---(filter)----------------------------------*/
   /*> if (strchr (my.c_ages , s_age ) == NULL)   return 0;                           <*/
   /*> if (strchr (my.c_sizes, s_unit) == NULL)   return 0;                           <*/
   /*---(print name)------------------------------*/
   switch (my.m_detail) {
   case LS_LONG : case LS_MEDIUM :
      /*> snprintf (s_recd, 110, "%c %s %s %s %s %s %4.4s %4.4s %s  %s", s_type, s_perms, s_inode, s_hlink, s_owner, s_group, s_aged, s_size, s_dense, s_name);   <*/
      if (s_type == '>')  snprintf (s_recd, 110, "%c%c  %s  %s  %s  %c  %s %s", s_type, s_note, s_perms, s_aged, s_size, s_dense, s_name, s_slink);
      else                snprintf (s_recd, 110, "%c%c  %s  %s  %s  %c  %s", s_type, s_note, s_perms, s_aged, s_size, s_dense, s_name);
      break;
   case LS_SHORT :
      if (s_type == '>')  snprintf (s_recd, 110, "%c%c  %s  %s   %s %s", s_type, s_note, s_aged, s_size, s_name, s_slink);
      else                snprintf (s_recd, 110, "%c%c  %s  %s   %s", s_type, s_note, s_aged, s_size, s_name);
      break;
   case LS_ONE :
      if (s_type == '>')  snprintf (s_recd, 110, "%s>", s_name);
      else                snprintf (s_recd, 110, "%s", s_name);
      break;
   }
   printf("%s\n", s_recd);
   /*---(complete)-----------------------------------*/
   return 0;
}

char
SHOW__entry             (int c, char a_path [LEN_PATH], int a_len, char a_name [LEN_HUND])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_full      [LEN_PATH]  = "";
   char        x_style     =  '-';
   char        x_type      =  '-';
   char        x_tdesc     [LEN_TERSE] = "";
   int         x_uid       =    0;
   char        x_owner     [LEN_USER]  = "";
   int         x_gid       =    0;
   char        x_group     [LEN_USER]  = "";
   int         x_prm       =    0;
   char        x_perms     [LEN_TERSE] = "";
   char        x_pdisp     [LEN_TERSE] = "";
   long        x_bytes     =    0;
   long        x_alloc     =    0;
   int         x_epoch     =    0;
   int         x_major     =    0;
   int         x_minor     =    0;
   char        x_link      [LEN_PATH]  = "";
   int         x_dev       =    0;
   int         x_inode     =    0;
   char        x_hash      [LEN_DESC]  = "";
   char        x_ltype     =  '-';
   char        x_aged      [LEN_TERSE] = "";
   char        x_recent    =  '-';
   char        x_used      [LEN_TERSE] = "";
   char        x_large     =  '-';
   char        x_size      [LEN_TERSE] = "";
   char        x_pct       =    0;
   char        x_dense     =  '-';
   char        x_tmajor    [LEN_SHORT] = "-";
   char        x_tminor    [LEN_SHORT] = "-";
   char        x_tinode    [LEN_TERSE] = "";
   char        x_trunc     =  '-';
   char        x_ext       [LEN_TERSE] = "";
   char        x_format    [LEN_TERSE] = "";
   char        x_mime      [LEN_TERSE] = "";
   char        x_quality   =  '-';
   char        x_super     =  '-';
   char        x_exec      =  '-';
   char        x_imp       =  '-';
   char        x_keep      =  '·';
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(combine parts)------------------*/
   rc = yENV_name_full  (a_path, a_name, &x_style, x_full);
   DEBUG_DATA   yLOG_value   ("name"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("x_full"    , x_full);
   /*---(get details)--------------------*/
   if (my.m_detail == LS_FULL)  x_type = yENV_detail     (x_full, x_tdesc, &x_uid, x_owner, &x_gid, x_group, &x_prm, x_perms, x_pdisp, &x_bytes, &x_alloc, &x_epoch, &x_major, &x_minor, x_link, &x_dev, &x_inode, x_hash);
   else                         x_type = yENV_detail     (x_full, x_tdesc, &x_uid, x_owner, &x_gid, x_group, &x_prm, x_perms, x_pdisp, &x_bytes, &x_alloc, &x_epoch, &x_major, &x_minor, x_link, NULL, NULL, NULL);
   DEBUG_DATA   yLOG_char    ("x_type"    , x_type);
   --rce;  if (x_type == '-') {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   if (x_type == YENV_SYM) {
      x_ltype = yENV_detail (x_link, NULL, &x_uid, x_owner, &x_gid, x_group, &x_prm, x_perms, x_pdisp, NULL, NULL, &x_epoch, NULL, NULL, NULL, NULL, NULL, NULL);
   }
   /*---(human-readable)-----------------*/
   rc = yconv_age (x_epoch, 'n', x_aged, &x_recent);
   DEBUG_DATA   yLOG_value   ("age"       , rc);
   rc = yconv_size_full (x_bytes, 'n', x_used, &x_large, x_alloc, x_size, &x_pct, &x_dense);
   DEBUG_DATA   yLOG_value   ("size"      , rc);
   /*---(display))-----------------------*/
   if (x_major >= 0)  sprintf (x_tmajor, "%3d");
   if (x_minor >= 0)  sprintf (x_tminor, "%3d");
   sprintf (x_tinode, "%07x", x_inode);
   /*---(mime)---------------------------*/
   yENV_mime  (x_full, x_type, x_ltype, x_prm, NULL, x_format, x_mime, NULL, NULL, &x_imp, &x_keep);
   /*---(name)---------------------------*/
   yENV_name_detail  (x_full, NULL, NULL, NULL, NULL, NULL, x_ext, NULL, &x_quality);
   if (a_len != strlen (a_name))  x_trunc = 'Ï';
   if (strcmp (x_ext, "") == 0)  strcpy (x_ext, "-");
   /*---(formatting)---------------------*/
   SHOW__exim   (a_path, c, my.m_exim, my.m_detail, my.m_titles);
   /*> SHOW__titles (my.m_titles);                                                    <*/
   /*---(display))-----------------------*/
   switch (my.m_detail) {
   case LS_ONE    :
      printf ("%s", a_name);
      break;
   case LS_SHORT  :
      printf ("%c %-3.3s %-4.4s %s", x_type, x_aged, x_used, a_name);
      break;
   case LS_MEDIUM :
      printf ("%c %-12.12s %-12.12s %-9.9s %-3.3s %-4.4s %s", x_type, x_owner, x_group, x_pdisp, x_aged, x_used, a_name);
      break;
   case LS_LONG   :
      printf ("%c %4d %-12.12s %4d %-12.12s %5o %-9.9s %-9.9s %-3.3s %-4.4s %-3.3s %-3.3s %s", x_type, x_uid, x_owner, x_gid, x_group, x_prm, x_perms, x_pdisp, x_aged, x_used, x_tmajor, x_tminor, a_name);
      break;
   case LS_FULL   :
      if (strchr ("rh", x_type) != NULL) {
         if      (strchr ("Ss", x_pdisp [2]) != NULL) { x_super = 'Ï';  x_exec = 'Ï'; }
         else if (strchr ("Ss", x_pdisp [5]) != NULL) { x_super = '!';  x_exec = 'Ï'; }
         if      (strchr ("x" , x_pdisp [2]) != NULL) { x_exec  = 'Ï'; }
         else if (strchr ("x" , x_pdisp [5]) != NULL) { x_exec  = 'Ï'; }
         else if (strchr ("x" , x_pdisp [8]) != NULL) { x_exec  = 'Ï'; }
      }
      printf ("%3d %c %-9.9s %4d %-12.12s %4d %-12.12s %5o %c %c %-9.9s %-9.9s %-3.3s %c %-4.4s %c %-4.4s %3d %c %-3.3s %-3.3s %-7.7s %-40.40s %-10.10s %-9.9s %-9.9s %c %c %3d %c %c %s", c, x_type, x_tdesc, x_uid, x_owner, x_gid, x_group, x_prm, x_super, x_exec, x_perms, x_pdisp, x_aged, x_recent, x_used, x_large, x_size, x_pct, x_dense, x_tmajor, x_tminor, x_tinode, x_hash, x_ext, x_format, x_mime, x_imp, x_keep, a_len, x_trunc, x_quality, a_name);
      break;
   }
   if (my.m_detail != LS_ONE)  if (x_type == YENV_SYM)  printf (" >[%c] %s", x_ltype, x_link);
   printf ("\n");


   /*> if (my.m_detail == LS_LONG) {                                                                                                                                                                                                                                                                                                                                                                                                                                                                      <* 
    *>    /+> if (c % 25 == 0)      printf ("ref t tdesc····· ·uid owner······· ·gid group······· ··prm perms····· pdisp····· age r used l allc pct d maj min inode·· hash···································· Ï\n");   <+/                                                                                                                                                                                                                                                                               <* 
    *>    /+> else if (c % 5 == 0)  printf ("Ï·· Ï Ï········· Ï··· Ï··········· Ï··· Ï··········· Ï···· Ï········· Ï········· Ï·· Ï Ï··· Ï Ï··· Ï·· Ï Ï·· Ï·· Ï······ Ï······································· Ï\n");   <+/                                                                                                                                                                                                                                                                               <* 
    *>    if (c % 25 == 0)      printf ("\n´·· t tdesc····· ·uid owner······· ·gid group······· ··prm s x perms····· pdisp····· age r used l allc pct d maj min inode·· hash···································· ext······· format··· mime····· i k len t q name································································································ link································································································ Ï\n\n");                            <* 
    *>    else if (c % 5 == 0)  printf ("\n´·· ´ ´········· ´··· ´··········· ´··· ´··········· ´···· ´ ´ ´········· ´········· ´·· ´ ´··· ´ ´··· ´·· ´ ´·· ´·· ´······ ´······································· ´········· ´········ ´········ ´ ´ ´·· ´ ´ ´··································································································· Ï\n\n");                                                                                                                                 <* 
    *>    if (x_type == YENV_SYM) {                                                                                                                                                                                                                                                                                                                                                                                                                                                                       <* 
    *>       printf ("%3d %c %-10.10s    - -···········    - -···········     - - - -········· -········· ··- - ···- - ···- ··- - -·· -·· %-7.7s -······································· %-10.10s %-9.9s %-9.9s %c %c %3d %c %c %-100.100s %s\n", c, x_type, x_tdesc, x_tinode, x_ext, x_format, x_mime, x_imp, x_keep, a_len, x_trunc, x_quality, a_name, x_link);                                                                                                                                      <* 
    *>    } else {                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        <* 
    *>       printf ("%3d %c %-10.10s %4d %-12.12s %4d %-12.12s %5o %c %c %-10.10s %-10.10s %-3.3s %c %-4.4s %c %-4.4s %3d %c %-3.3s %-3.3s %-7.7s %-40.40s %-10.10s %-9.9s %-9.9s %c %c %3d %c %c %-100.100s %s\n", c, x_type, x_tdesc, x_uid, x_owner, x_gid, x_group, x_prm, x_super, x_exec, x_perms, x_pdisp, x_aged, x_recent, x_used, x_large, x_size, x_pct, x_dense, x_tmajor, x_tminor, x_tinode, x_hash, x_ext, x_format, x_mime, x_imp, x_keep, a_len, x_trunc, x_quality, a_name, x_link);   <* 
    *>    }                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               <* 
    *> }                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                  <*/
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
SHOW_driver             (char a_path [LEN_PATH])
{
   /*---(local variables)--+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   char        n           =    0;
   int         c           =    0;
   tKEEP      *x_keep      =    0;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(prepare)------------------------*/
   n = ySORT_by_cursor (B_ENTRY, '[', &x_keep, NULL);
   DEBUG_DATA   yLOG_value   ("n"         , n);
   /*---(walk)---------------------------*/
   while (n >=  0) {
      SHOW__entry (c, a_path, x_keep->k_len, x_keep->k_name);
      ++c;
      n = ySORT_by_cursor (B_ENTRY, '>', &x_keep, NULL);
      DEBUG_DATA   yLOG_value   ("n"         , n);
   }
   SHOW__exim ("", -1, my.m_exim, my.m_detail, my.m_titles);
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 0;
}


