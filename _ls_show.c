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


char
SHOW__titles            (void)
{
   if (my.c_titles != 'y')  return 0;
   switch (my.c_detail) {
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
   if (my.c_titles != 'y')  return 0;
   switch (my.c_detail) {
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
   if (my.c_titles != 'y')  return 0;
   printf ("  --- %s : showing %d (%dd %dh, %df %dh) of %d total (%dd %dh, %df %dh)\n",
         (my.i_entry == my.a_entry) ? "FULL" : "partial",
         my.i_entry, my.i_dirs, my.i_hdirs, my.i_files, my.i_hids,
         my.a_entry, my.a_dirs, my.a_hdirs, my.a_files, my.a_hids);
   /*---(complete)-----------------------------------*/
   return 0;
}

char
SHOW__prepare            (void)
{
   s_type  = '-';
   strcpy (s_name  , "");
   strcpy (s_perms , "");
   strcpy (s_inode , "");
   s_note  = ' ';
   strcpy (s_hlink , "");
   strcpy (s_slink , "");
   strcpy (s_owner , "");
   strcpy (s_group , "");
   s_age   = '-';
   strcpy (s_aged  , "");
   s_unit  = '-';
   strcpy (s_size  , "");
   s_dense = '-';
   strcpy  (s_recd  , "");
   return 0;
}

char
SHOW__perms             (tSTAT s, char a_detail, char a_perms [10])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        t           [10]        = "";
   char        o           =  '-';
   char        g           =  '-';
   char        c           =  '·';
   /*---(defense)------------------------*/
   --rce;  if (a_perms == NULL) return rce;
   /*---(prepare)------------------------*/
   switch (s.st_uid) {
   case    0 : o = 'r'; break;
   case 1000 : o = 'm'; break;
   }
   switch (s.st_gid) {
   case    0 : g = 'r'; break;
   case  100 : g = 'u'; break;
   }
   /*---(prepare)------------------------*/
   snprintf (t, 10, "%06o", s.st_mode);
   /*---(assign perms)-------------------*/
   switch (a_detail) {
      /*> case LS_MEDIUM : case LS_LONG :                                                <* 
       *>    snprintf (a_perms, 10, "%s", t);                                            <* 
       *>    break;                                                                      <*/
   default :
      /*> snprintf (a_perms, 10, "%c%c %c%c %c", o, t[3], g, t[4], t[5]);             <* 
       *> if (a_perms [2] == '0')  a_perms [2] = '-';                                 <* 
       *> if (a_perms [5] == '0')  a_perms [5] = '-';                                 <*/
      snprintf (a_perms, 10, "%c%c%c %c %c", t[3], t[4], t[5], o, g);
      if (my.c_term != 'y')  c = '-';
      if (a_perms [0] == '0')  a_perms [0] = c;
      if (a_perms [1] == '0')  a_perms [1] = c;
      if (a_perms [2] == '0')  a_perms [2] = c;
      break;
   }
   /*---(complete)-----------------------*/
   return 0;
}

char
SHOW__type               (tSTAT s)
{
   /*---(locals)-----------+-----+-----+-*/
   char        t           [10]        = "";
   /*---(prepare)------------------------*/
   snprintf (t, 10, "%06o", s.st_mode);
   /*---(assign type)--------------------*/
   if      (S_ISREG (s.st_mode)) {
      if      (t [2] > '0')       s_type = 's';
      else if (my.c_term == 'y')  s_type = '·';
      else                        s_type = '-';
   }
   else if (S_ISDIR  (s.st_mode))   s_type = 'd';
   else if (S_ISLNK  (s.st_mode))   s_type = '>';
   else if (S_ISCHR  (s.st_mode))   s_type = 'c';
   else if (S_ISBLK  (s.st_mode))   s_type = 'b';
   else if (S_ISFIFO (s.st_mode))   s_type = 'p';
   else                             s_type = 'x';
   /*---(complete)-----------------------*/
   return 0;
}

char
SHOW__age                 (tSTAT s)
{
   ystrlage  (s.st_mtime, 'U', s_aged);
   if (my.c_term != 'y')   ystrldchg (s_aged, '·', ' ', LEN_TERSE);
   return 0;
}

char
SHOW__size                (tSTAT s)
{
   /*---(locals)-----------+-----+-----+-*/
   int         x_size      =    0;
   char        x_unit      =  'b';
   int         x_pct       =    0;
   char        x_full      =  '´';
   char        x_empty     =  '·';
   x_pct  = (int) (((float) s.st_size / (s.st_blocks * 512)) * 10);
   if (my.c_term != 'y')  {
      if (S_ISDIR  (s.st_mode))  x_full  = ' ';
      else                       x_full  = '*';
      x_empty = ' ';
   }
   if      (x_pct >  9) s_dense = x_full;
   else if (x_pct <= 0) s_dense = x_empty;
   else                 s_dense = x_pct + '0';
   ystrlsize (s.st_size, 'U', s_size);
   if (my.c_term != 'y')   ystrldchg (s_size, '·', ' ', LEN_TERSE);
   /*---(complete)-----------------------*/
   return 0;
}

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
   switch (my.c_detail) {
   case LS_LONG : case LS_MEDIUM :
      /*> snprintf (s_recd, 110, "%c %s %s %s %s %s %4.4s %4.4s %s  %s", s_type, s_perms, s_inode, s_hlink, s_owner, s_group, s_aged, s_size, s_dense, s_name);   <*/
      if (s_type == '>')  snprintf (s_recd, 110, "%c%c  %s  %s  %s  %c  %s %s", s_type, s_note, s_perms, s_aged, s_size, s_dense, s_name, s_slink);
      else                snprintf (s_recd, 110, "%c%c  %s  %s  %s  %c  %s", s_type, s_note, s_perms, s_aged, s_size, s_dense, s_name);
      break;
   case LS_SHORT :
      if (s_type == '>')  snprintf (s_recd, 110, "%c%c  %s  %s   %s %s", s_type, s_note, s_aged, s_size, s_name, s_slink);
      else                snprintf (s_recd, 110, "%c%c  %s  %s   %s", s_type, s_note, s_aged, s_size, s_name);
      break;
   case LS_FLIP  :
      if (s_type == '>')  snprintf (s_recd, 110, "%c%c  %-20.20s  %s  %s  %s", s_type, s_note, s_name, s_aged, s_size, s_slink);
      else                snprintf (s_recd, 110, "%c%c  %-20.20s  %s  %s", s_type, s_note, s_name, s_aged, s_size);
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
SHOW_driver             (void)
{
   /*---(local variables)--+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   char        n           =    0;
   int         c           =    0;
   tKEEP      *x_keep      =    0;
   tSTAT       s;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(prepare)------------------------*/
   /*> SHOW__titles ();                                                               <*/
   n = ySORT_by_cursor (B_ENTRY, '[', &x_keep);
   DEBUG_DATA   yLOG_value   ("n"         , n);
   /*---(walk)---------------------------*/
   while (n >=  0) {
      SHOW__prepare ();
      rc = lstat    (x_keep->name, &s);
      DEBUG_DATA   yLOG_value   ("lstat"     , rc);
      if (rc >= 0) {
         if (my.c_spaced == 'y') {
            if      (c % 45 == 0)  SHOW__titles ();
            else if (c %  5 == 0)  SHOW__breaks ();
         } else {
            if (c % 45 == 0)  SHOW__titles ();
         }
         ystrlcpy (s_name, x_keep->name, LEN_PATH);
         SHOW__perms   (s, my.c_detail, s_perms);
         SHOW__type    (s);
         SHOW__age     (s);
         SHOW__size    (s);
         SHOW__other   (s);
         SHOW__current ();
         ++c;
      }
      n = ySORT_by_cursor (B_ENTRY, '>', &x_keep);
      DEBUG_DATA   yLOG_value   ("n"         , n);
   }
   SHOW__titles ();
   SHOW__totals ();
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 0;
}


