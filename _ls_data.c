#include    "_ls.h"


/*> static char     s_name    [LEN_PATH]  = "";                                       <*/
/*> static DIR     *s_dir     = NULL;                                                 <*/

/*> char                                                                                  <* 
 *> DATA__filter            (tENTRY *a_entry, tSTAT *a_stat)                              <* 
 *> {                                                                                     <* 
 *>    /+---(local variables)--+-----+-----+-+/                                           <* 
 *>    char        rce         =  -10;                                                    <* 
 *>    char        rc          =    0;                                                    <* 
 *>    int         l           =    0;                                                    <* 
 *>    /+---(header)-------------------------+/                                           <* 
 *>    DEBUG_DATA   yLOG_enter   (__FUNCTION__);                                          <* 
 *>    /+---(defense)------------------------+/                                           <* 
 *>    DEBUG_DATA   yLOG_point   ("a_entry"   , a_entry);                                 <* 
 *>    --rce;  if (a_entry  == NULL) {                                                    <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                  <* 
 *>       return rce;                                                                     <* 
 *>    }                                                                                  <* 
 *>    DEBUG_DATA   yLOG_point   ("a_stat"    , a_stat);                                  <* 
 *>    --rce;  if (a_stat  == NULL) {                                                     <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                  <* 
 *>       return rce;                                                                     <* 
 *>    }                                                                                  <* 
 *>    /+---(get stat)-----------------------+/                                           <* 
 *>    DEBUG_DATA   yLOG_info    ("d_name"    , a_entry->d_name);                         <* 
 *>    rc = lstat (a_entry->d_name, a_stat);                                              <* 
 *>    DEBUG_DATA   yLOG_value   ("lstat"     , rc);                                      <* 
 *>    --rce;  if (rc < 0) {                                                              <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                  <* 
 *>       return rce;                                                                     <* 
 *>    }                                                                                  <* 
 *>    /+---(accum stats)--------------------+/                                           <* 
 *>    ++(my.a_entry);                                                                    <* 
 *>    if      (S_ISDIR (a_stat->st_mode))  {                                             <* 
 *>       if (a_entry->d_name[0] == '.')      ++(my.a_hdirs);                             <* 
 *>       else                                ++(my.a_dirs);                              <* 
 *>    } else {                                                                           <* 
 *>       if (a_entry->d_name[0] == '.')      ++(my.a_hids);                              <* 
 *>       else                                ++(my.a_files);                             <* 
 *>    }                                                                                  <* 
 *>    /+---(all files)------------------------+/                                         <* 
 *>    rc = 1;                                                                            <* 
 *>    if (my.c_scope == 'a') {                                                           <* 
 *>       DEBUG_DATA   yLOG_note    ("requested all, no filter");                         <* 
 *>    }                                                                                  <* 
 *>    /+---(normal)---------------------------+/                                         <* 
 *>    else {                                                                             <* 
 *>       l = strlen (a_entry->d_name);                                                   <* 
 *>       if (my.c_scope == 'o') {                                                        <* 
 *>          rc = 0;                                                                      <* 
 *>          if      (strcmp (a_entry->d_name, ".") == 0)   ;                             <* 
 *>          else if (strcmp (a_entry->d_name, "..") == 0)  ;                             <* 
 *>          else if (a_entry->d_name[0] == '.')            rc = 1;                       <* 
 *>       } else {                                                                        <* 
 *>          if      (l > 1 && strcmp (a_entry->d_name + (l - 1), "~") == 0)    rc = 0;   <* 
 *>          else if (l > 4 && strcmp (a_entry->d_name + (l - 4), ".swp") == 0) rc = 0;   <* 
 *>          else if (a_entry->d_name[0] == '.')                                rc = 0;   <* 
 *>       }                                                                               <* 
 *>    }                                                                                  <* 
 *>    /+---(accum stats)--------------------+/                                           <* 
 *>    if (rc == 1) {                                                                     <* 
 *>       ++(my.i_entry);                                                                 <* 
 *>       if      (S_ISDIR (a_stat->st_mode)) {                                           <* 
 *>          if (a_entry->d_name[0] == '.')      ++(my.i_hdirs);                          <* 
 *>          else                                ++(my.i_dirs);                           <* 
 *>       }                                                                               <* 
 *>       else {                                                                          <* 
 *>          if (a_entry->d_name[0] == '.')      ++(my.i_hids);                           <* 
 *>          else                                ++(my.i_files);                          <* 
 *>       }                                                                               <* 
 *>    }                                                                                  <* 
 *>    /+---(complete)-----------------------------------+/                               <* 
 *>    DEBUG_DATA   yLOG_exit    (__FUNCTION__);                                          <* 
 *>    return rc;                                                                         <* 
 *> }                                                                                     <*/

/*> char                                                                                        <* 
 *> DATA__hook              (tENTRY *a_entry)                                                   <* 
 *> {                                                                                           <* 
 *>    /+---(local variables)--+-----+-----+-+/                                                 <* 
 *>    char        rce         =  -10;                                                          <* 
 *>    int         rc          =    0;                                                          <* 
 *>    int         c           =    0;                                                          <* 
 *>    char        x_name      [LEN_PATH]  = "";                                                <* 
 *>    tKEEP      *x_keep      =    0;                                                          <* 
 *>    char       *p           = NULL;                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    DEBUG_DATA   yLOG_enter   (__FUNCTION__);                                                <* 
 *>    /+---(create)-------------------------+/                                                 <* 
 *>    x_keep = (tKEEP *) malloc (sizeof (tKEEP));                                              <* 
 *>    DEBUG_DATA   yLOG_point   ("x_keep"    , x_keep);                                        <* 
 *>    --rce;  if (x_keep == NULL) {                                                            <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+---(populate)-----------------------+/                                                 <* 
 *>    ystrlcpy (x_name, a_entry->d_name, LEN_PATH);                                            <* 
 *>    ystrlcpy (x_keep->k_name, x_name, LEN_PATH);                                               <* 
 *>    DEBUG_DATA   yLOG_info    ("x_name"    , x_name);                                        <* 
 *>    if (my.c_lower  == 'y')  {                                                               <* 
 *>       ystrllower (x_name, LEN_PATH);                                                        <* 
 *>       DEBUG_DATA   yLOG_info    ("lower"     , x_name);                                     <* 
 *>    }                                                                                        <* 
 *>    p = x_name;                                                                              <* 
 *>    if (my.c_dottop == '-') {                                                                <* 
 *>       if (a_entry->d_name [0] == '.') ++p;                                                  <* 
 *>       DEBUG_DATA   yLOG_info    ("p"         , p);                                          <* 
 *>    }                                                                                        <* 
 *>    ystrlcpy (x_keep->sort, p, LEN_PATH);                                                    <* 
 *>    /+---(before)-------------------------+/                                                 <* 
 *>    c  = ySORT_count   (B_ENTRY);                                                            <* 
 *>    rc = ySORT_by_name (B_ENTRY, x_keep->sort, NULL, NULL);                                  <* 
 *>    DEBUG_DATA   yLOG_complex ("before"    , "%4dc, %4drc", c, rc);                          <* 
 *>    /+> --rce;  if (rc >= 0) {                                                         <*    <* 
 *>     *>    DEBUG_DATA   yLOG_note    ("already exists, do not duplicate");             <*    <* 
 *>     *>    DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                              <*    <* 
 *>     *>    return rce;                                                                 <*    <* 
 *>     *> }                                                                              <+/   <* 
 *>    /+---(into tsae list)-----------------+/                                                 <* 
 *>    rc = ySORT_hook (B_ENTRY, x_keep, x_keep->sort, NULL);                                   <* 
 *>    DEBUG_DATA   yLOG_value   ("hook"      , rc);                                            <* 
 *>    --rce;  if (rc < 0) {                                                                    <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+---(update)-------------------------+/                                                 <* 
 *>    rc = ySORT_prepare (B_ENTRY);                                                            <* 
 *>    DEBUG_DATA   yLOG_value   ("prepare"   , rc);                                            <* 
 *>    if (rc < 0) {                                                                            <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+---(after)--------------------------+/                                                 <* 
 *>    c  = ySORT_count   (B_ENTRY);                                                            <* 
 *>    rc = ySORT_by_name (B_ENTRY, x_keep->sort, NULL, NULL);                                  <* 
 *>    DEBUG_DATA   yLOG_complex ("after"     , "%4dc, %4drc", c, rc);                          <* 
 *>    /+---(complete)-----------------------------------+/                                     <* 
 *>    DEBUG_DATA   yLOG_exit    (__FUNCTION__);                                                <* 
 *>    return 0;                                                                                <* 
 *> }                                                                                           <*/

/*> char                                                                              <* 
 *> DATA_driver             (char a_path [LEN_PATH])                                  <* 
 *> {                                                                                 <* 
 *>    /+---(local variables)--+-----+-----+-+/                                       <* 
 *>    char        rce         =  -10;                                                <* 
 *>    int         rc          =    0;                                                <* 
 *>    tENTRY     *x_entry     = NULL;                                                <* 
 *>    tSTAT       s;                                                                 <* 
 *>    DIR        *x_dir       = NULL;                                                <* 
 *>    /+---(header)-------------------------+/                                       <* 
 *>    DEBUG_DATA   yLOG_enter   (__FUNCTION__);                                      <* 
 *>    /+---(open)---------------------------+/                                       <* 
 *>    rc = yENV_dir_open ("current", a_path, &x_dir);                                <* 
 *>    DEBUG_DATA   yLOG_value   ("open"      , rc);                                  <* 
 *>    --rce;  if (rc < 0) {                                                          <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                              <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    /+---(walk directory)-----------------+/                                       <* 
 *>    --rce; while (1) {                                                             <* 
 *>       /+---(read)------------------------+/                                       <* 
 *>       x_entry = readdir (s_dir);                                                  <* 
 *>       DEBUG_DATA   yLOG_point   ("x_entry"   , x_entry);                          <* 
 *>       if (x_entry == NULL)                      break;                            <* 
 *>       /+---(filter)----------------------+/                                       <* 
 *>       rc = DATA__filter (x_entry, &s);                                            <* 
 *>       DEBUG_DATA   yLOG_value   ("filter"    , rc);                               <* 
 *>       if (rc < 0) {                                                               <* 
 *>          DEBUG_DATA   yLOG_note    ("trouble with entry, skipping");              <* 
 *>          continue;                                                                <* 
 *>       }                                                                           <* 
 *>       if (rc == 0) {                                                              <* 
 *>          DEBUG_DATA   yLOG_note    ("entry filtered out");                        <* 
 *>          continue;                                                                <* 
 *>       }                                                                           <* 
 *>       /+---(hook)------------------------+/                                       <* 
 *>       rc = DATA__hook (x_entry);                                                  <* 
 *>       if (rc < 0) {                                                               <* 
 *>          DEBUG_DATA   yLOG_note    ("could not add entry");                       <* 
 *>          continue;                                                                <* 
 *>       }                                                                           <* 
 *>       /+---(done)------------------------+/                                       <* 
 *>    }                                                                              <* 
 *>    /+---(close)--------------------------+/                                       <* 
 *>    rc = yENV_dir_close ("current", &x_dir);                                       <* 
 *>    DEBUG_DATA   yLOG_value   ("close"     , rc);                                  <* 
 *>    --rce;  if (rc < 0) {                                                          <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                              <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    DEBUG_DATA   yLOG_exit    (__FUNCTION__);                                      <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

char
DATA_init               (void)
{
   /*---(local variables)--+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(create the list)----------------*/
   rc = ySORT_btree (B_ENTRY, "entry");
   DEBUG_PROG   yLOG_value   ("B_ENTRY"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
DATA__handler           (int a_read, int a_accept, int a_len, char a_name [LEN_HUND])
{
   /*---(local variables)--+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   char        x_name      [LEN_HUND]  = "";
   tKEEP      *x_keep      =    0;
   char       *p           = NULL;
   long        x_bytes     =    0;
   int         x_epoch     =    0;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(create)-------------------------*/
   x_keep = (tKEEP *) malloc (sizeof (tKEEP));
   DEBUG_DATA   yLOG_point   ("x_keep"    , x_keep);
   --rce;  if (x_keep == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(populate)-----------------------*/
   x_keep->k_len = a_len;
   ystrlcpy (x_name, a_name, LEN_HUND);
   ystrlcpy (x_keep->k_name, x_name, LEN_HUND);
   DEBUG_DATA   yLOG_info    ("x_name"    , x_name);
   /*---(set-up sort)--------------------*/
   switch (my.c_sort) {
   case LS_NAME :
      p = x_name;
      if (my.c_lower  == 'y')   ystrllower (x_name, LEN_HUND);
      if (my.c_dottop == '-' && a_name [0] == '.') ++p;
      ystrlcpy (x_keep->k_sort, p, LEN_HUND);
      break;
   case LS_SIZE :
      yENV_detail (a_name, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &x_bytes, NULL, &x_epoch, NULL, NULL, NULL, NULL, NULL, NULL);
      sprintf (x_keep->k_sort, "%20ld", x_bytes);
      break;
   case LS_DATE :
      yENV_detail (a_name, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, &x_bytes, NULL, &x_epoch, NULL, NULL, NULL, NULL, NULL, NULL);
      sprintf (x_keep->k_sort, "%20ld", x_epoch);
      break;
   }
   /*---(into tsae list)-----------------*/
   rc = ySORT_hook (B_ENTRY, x_keep, x_keep->k_sort, NULL);
   DEBUG_DATA   yLOG_value   ("hook"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
DATA_pull               (char a_path [LEN_PATH], char c_self, char c_hide, char c_temp, char c_white [LEN_FULL], char c_black [LEN_FULL])
{
   /*---(local variables)--+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   int         x_read      =    0;
   int         x_accept    =    0;
   int         c           =    0;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(call directory reader)----------*/
   rc = yENV_dir_full ("_ls", a_path, c_self, c_hide, c_temp, c_white, c_black, &x_read, &x_accept, DATA__handler, NULL);
   DEBUG_DATA   yLOG_value   ("pull"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_value   ("x_read"    , x_read);
   DEBUG_DATA   yLOG_value   ("x_accept"  , x_accept);
   /*---(update)-------------------------*/
   rc = ySORT_prepare (B_ENTRY);
   DEBUG_DATA   yLOG_value   ("prepare"   , rc);
   if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check count)--------------------*/
   c = ySORT_count (B_ENTRY);
   DEBUG_DATA   yLOG_value   ("c"         , c);
   --rce;  if (c != x_accept) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}


