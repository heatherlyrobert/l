#include    "_ls.h"



tMY  my;




/*====================------------------------------------====================*/
/*===----                   standard program functions                 ----===*/
/*====================------------------------------------====================*/
static void      o___PROGRAM_________________o (void) {;}

char*        /*--: return versioning information ---------[ leaf-- [ ------ ]-*/
PROG_version       (void)
{
   char    t [20] = "";
#if    __TINYC__ > 0
   ystrlcpy (t, "[tcc built  ]", 15);
#elif  __GNUC__  > 0
   ystrlcpy (t, "[gnu gcc    ]", 15);
#elif  __CBANG__  > 0
   ystrlcpy (t, "[cbang      ]", 15);
#elif  __HEPH__  > 0
   strncpy (t, "[hephaestus ]", 18);
#else
   ystrlcpy (t, "[unknown    ]", 15);
#endif
   snprintf (my.version, LEN_HUND, "%s   %s : %s", t, P_VERNUM, P_VERTXT);
   return my.version;
}




/*====================------------------------------------====================*/
/*===----                        debugging setup                       ----===*/
/*====================------------------------------------====================*/
static void      o___DEBUGGING__________o (void) {;}

char       /*----: very first setup ------------------s-----------------------*/
PROG__header            (void)
{
   /*---(header)----------------------*/
   DEBUG_PROG   yLOG_enter (__FUNCTION__);
   /*---(versioning)------------------*/
   DEBUG_PROG   yLOG_info     ("_ls"     , PROG_version    ());
   DEBUG_PROG   yLOG_info     ("purpose" , P_PURPOSE);
   DEBUG_PROG   yLOG_info     ("namesake", P_NAMESAKE);
   DEBUG_PROG   yLOG_info     ("heritage", P_HERITAGE);
   DEBUG_PROG   yLOG_info     ("imagery" , P_IMAGERY);
   DEBUG_PROG   yLOG_note     ("custom core");
   DEBUG_PROG   yLOG_info     ("yURG"    , yURG_version      ());
   DEBUG_PROG   yLOG_info     ("yLOG"    , yLOGS_version     ());
   DEBUG_PROG   yLOG_info     ("ySTR"    , ySTR_version      ());
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit  (__FUNCTION__);
   return 0;
}

char
PROG_debugging          (int a_argc, char *a_argv [])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(set mute)-----------------------*/
   yURG_all_mute ();
   /*---(start logger)-------------------*/
   rc = yURG_logger  (a_argc, a_argv);
   DEBUG_PROG   yLOG_value    ("logger"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(process urgents)----------------*/
   rc = yURG_urgs    (a_argc, a_argv);
   DEBUG_PROG   yLOG_value    ("logger"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(process urgents)----------------*/
   rc = PROG__header ();
   DEBUG_PROG   yLOG_value    ("header"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   return rc;
}



/*====================------------------------------------====================*/
/*===----                      program startup                         ----===*/
/*====================------------------------------------====================*/
static void      o___STARTUP____________o (void) {;}

char
PROG__init              (int a_argc, char *a_argv[])
{
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(configuration)-----*/
   getcwd (my.c_path, LEN_PATH);
   my.c_term     = 'y';
   my.m_exim     = '-';
   my.m_titles   = '-';
   my.m_detail   = LS_ONE;
   my.c_scope    = '-';
   my.c_sort     = LS_NAME;
   strcpy (my.c_regex, "");
   my.c_aged     = '-';
   my.c_size     = '-';
   strcpy (my.c_ages , "-smhdmy");
   strcpy (my.c_sizes, "-bkmgt");
   my.c_lower    = 'y';
   my.c_dottop   = 'y';
   my.c_hids     = '-';
   /*---(all reviewed)------*/
   my.a_entry    = 0;
   my.a_dirs     = 0;
   my.a_hdirs    = 0;
   my.a_files    = 0;
   my.a_hids     = 0;
   /*---(all included)------*/
   my.i_entry    = 0;
   my.i_dirs     = 0;
   my.i_hdirs    = 0;
   my.i_files    = 0;
   my.i_hids     = 0;
   /*---(complete)-----------------------*/
   DEBUG_PROG  yLOG_exit  (__FUNCTION__);
   return 0;
}

char
PROG__args              (int a_argc, char *a_argv[])
{
   /*---(locals)-----------+-----+-----+-*/
   char        i           =    0;
   char       *a           = NULL;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(check for short args)-----------*/
   /*> printf ("a_argc    = %d\n", a_argc);                                           <*/
   for (i = 1; i < a_argc; ++i) {
      a = a_argv [i];
      if (a [0] == '@')  continue;
      /*---(environment)-----------------*/
      if      (strcmp (a, "--term"    ) == 0)     my.c_term     = 'y';
      else if (strcmp (a, "--console" ) == 0)     my.c_term     = '-';
      /*---(columns)---------------------*/
      else if (strcmp (a, "--one"     ) == 0)     my.m_detail   = LS_ONE;
      else if (strcmp (a, "--short"   ) == 0)     my.m_detail   = LS_SHORT;
      else if (strcmp (a, "--medium"  ) == 0)     my.m_detail   = LS_MEDIUM;
      else if (strcmp (a, "--long"    ) == 0)     my.m_detail   = LS_LONG;
      else if (strcmp (a, "--full"    ) == 0)     my.m_detail   = LS_FULL;
      /*---(sorting)---------------------*/
      else if (strcmp (a, "--by-name" ) == 0)     my.c_sort     = LS_NAME;
      else if (strcmp (a, "--by-size" ) == 0)     my.c_sort     = LS_SIZE;
      else if (strcmp (a, "--by-date" ) == 0)     my.c_sort     = LS_DATE;
      /*---(formatting)------------------*/
      else if (strcmp (a, "--exim"    ) == 0)  {  my.m_exim     = 'y';  my.m_titles   = 'y'; }
      else if (strcmp (a, "--titles"  ) == 0)     my.m_titles   = 'y';
      /*---(tbd)-------------------------*/
      else if (strcmp (a, "--all"     ) == 0)     my.c_scope    = 'a';
      else if (strcmp (a, "--hidonly" ) == 0)     my.c_scope    = 'o';
      else if (strcmp (a, "--proper"  ) == 0)     my.c_lower    = '-';
      else if (strcmp (a, "--lower"   ) == 0)     my.c_lower    = 'y';
      else if (strcmp (a, "--dottop"  ) == 0)     my.c_dottop   = 'y';
      else if (strcmp (a, "--dotmix"  ) == 0)     my.c_dottop   = '-';
      /*---(filtering)-------------------*/
      else if (strcmp (a, "--today"   ) == 0)     strcpy (my.c_ages , "smh···");
      else if (strcmp (a, "--after"   ) == 0)     strcpy (my.c_ages , "···doy");
      else if (strcmp (a, "--recent"  ) == 0)     strcpy (my.c_ages , "smhd··");
      else if (strcmp (a, "--older"   ) == 0)     strcpy (my.c_ages , "····oy");
      else if (strcmp (a, "--tiny"    ) == 0)     strcpy (my.c_sizes, "b····");
      else if (strcmp (a, "--smaller" ) == 0)     strcpy (my.c_sizes, "bk···");
      else if (strcmp (a, "--larger"  ) == 0)     strcpy (my.c_sizes, "·kmgt");
      else if (strcmp (a, "--large"   ) == 0)     strcpy (my.c_sizes, "··mgt");
      else if (strcmp (a, "--huge"    ) == 0)     strcpy (my.c_sizes, "···gt");
      /*---(done)------------------------*/
      else  {
         strncpy (my.c_regex, a, 100);
         printf ("my.c_regex  = %s\n", my.c_regex);
      }
   }
   /*> printf ("my.c_scope  = %c\n", my.c_scope);                                         <* 
    *> printf ("my.m_detail = %c\n", my.m_detail);                                        <* 
    *> printf ("my.m_titles = %c\n", my.m_titles);                                      <* 
    *> printf ("my.c_sort   = %c\n", my.c_sort);                                          <*/
   /*---(complete)-----------------------*/
   DEBUG_PROG  yLOG_exit  (__FUNCTION__);
   return 0;
}

char         /*--> prepare program to run ----------------[ ------ [ ------ ]-*/
PROG__begin         (void)
{
   /*---(locals)-----------+-----------+-*/
   char        rc          = 0;
   char        rce         = -10;
   char        t           [LEN_LABEL] = "";
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(create the list)----------------*/
   rc = ySORT_btree (B_ENTRY, "entry");
   DEBUG_PROG   yLOG_value   ("B_ENTRY"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check terminal type)------------*/
   ystrlcpy (t, getenv ("TERM"), LEN_LABEL);
   if (strcmp (t, "linux") == 0) my.c_term = '-';
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
PROG_startup            (int a_argc, char *a_argv [])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)----------------------*/
   yURG_stage_check (YURG_BEG);
   DEBUG_PROG  yLOG_enter   (__FUNCTION__);
   /*---(initialize)---------------------*/
   rc = PROG__init   (a_argc, a_argv);
   DEBUG_PROG   yLOG_value    ("init"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(arguments)----------------------*/
   rc = PROG__args   (a_argc, a_argv);
   DEBUG_PROG   yLOG_value    ("args"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(begin)--------------------------*/
   rc = PROG__begin  ();
   DEBUG_PROG   yLOG_value    ("begin"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr    (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG  yLOG_exit  (__FUNCTION__);
   yURG_stage_check (YURG_MID);
   return rc;
}



/*====================------------------------------------====================*/
/*===----                     program pseudo-main                      ----===*/
/*====================------------------------------------====================*/
static void      o___PSEUDO_____________o (void) {;}

char
PROG_pseudo             (int a_argc, char *a_argv [])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_HFIX  yLOG_enter   (__FUNCTION__);
   /*---(startup)------------------------*/
   rc = PROG_debugging (a_argc, a_argv);
   DEBUG_HFIX  yLOG_value     ("debugging" , rc);
   --rce;  if (rc < 0) {
      DEBUG_HFIX    yLOG_exitr   (__FUNCTION__, rce);
      return 'E';
   }
   rc = PROG_startup   (a_argc, a_argv);
   DEBUG_HFIX  yLOG_value     ("startup"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_HFIX    yLOG_exitr   (__FUNCTION__, rce);
      return 'E';
   }
   /*---(set mute)-----------------------*/
   yURG_all_mute ();
   /*---(gather data)--------------------*/
   rc = DATA_pull (".", '-', '-', '-', "", "");
   DEBUG_HFIX    yLOG_value   ("data"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_HFIX    yLOG_exitr   (__FUNCTION__, rce);
      return 'E';
   }
   /*---(show data)----------------------*/
   rc = SHOW_driver (my.c_path);
   DEBUG_HFIX    yLOG_value   ("show"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_HFIX    yLOG_exitr   (__FUNCTION__, rce);
      return 'E';
   }
   /*---(shutdown)-----------------------*/
   rc = PROG_shutdown  ();
   DEBUG_HFIX    yLOG_value   ("shutdown"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_HFIX    yLOG_exitr   (__FUNCTION__, rce);
      return 'E';
   }
   DEBUG_HFIX  yLOG_char      ("rc"        , rc);
   /*---(complete)-----------------------*/
   DEBUG_HFIX  yLOG_exit    (__FUNCTION__);
   return rc;
}



/*====================------------------------------------====================*/
/*===----                        program shutdown                      ----===*/
/*====================------------------------------------====================*/
static void      o___SHUTDOWN________________o (void) {;}

char         /*--> shutdown program ----------------------[ ------ [ ------ ]-*/
PROG__end               (void)
{
   /*---(locals)-----------+-----------+-*/
   char        rc          = 0;
   char        rce         = -10;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(purge entries)------------------*/
   rc = ySORT_purge (B_ENTRY);
   DEBUG_PROG   yLOG_value   ("purge"     , rc);
   /*---(terminate logging)--------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   /*---(complete)-----------------------*/
   return 0;
}

char             /* [------] drive the program closure activities ------------*/
PROG_shutdown           (void)
{
   /*---(stage-check)--------------------*/
   yURG_stage_check (YURG_END);
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter    (__FUNCTION__);
   PROG__end ();
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit     (__FUNCTION__);
   DEBUG_PROG   yLOGS_end    ();
   return 0;
}




