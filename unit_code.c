#include    "_ls.h"
#include    <yEXEC_solo.h>
#include    <yEXEC_uver.h>



static char   s_unit_home  [LEN_PATH]  = "";



/*====================------------------------------------====================*/
/*===----                    unit-test end-caps                        ----===*/
/*====================------------------------------------====================*/
static void  o___ENDCAPS_________o () { return; }

char
PROG__unit_quiet        (void)
{
   getcwd (s_unit_home, LEN_PATH);
   /*> yTSAE_init ();                                                                 <*/
   return 0;
}

char
PROG__unit_loud         (void)
{
   char        x_argc       =  1;
   char       *x_argv [ 1]  = {"@@kitchen"};
   /*> yTSAE_init ();                                                                 <*/
   getcwd (s_unit_home, LEN_PATH);
   yURG_debugging   (x_argc, x_argv);
   return 0;
}

char
PROG__unit_end          (void)
{
   chdir (s_unit_home);
   PROG_shutdown ();
   return 0;
}



/*====================------------------------------------====================*/
/*===----                      unit-testing                            ----===*/
/*====================------------------------------------====================*/
static void  o___STRING__________o () { return; }

char
PROG_string             (char a_type, char a_string [LEN_FULL])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =   -5;
   char        rc          =    0;
   char        x_argc      =    0;
   char       *x_argv      [LEN_TERSE];
   char        x_disp      [LEN_FULL]  = "";
   /*---(header)-------------------------*/
   DEBUG_PROG  yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_PROG    yLOG_point   ("a_string"     , a_string);
   --rce;  if (a_string == NULL) {
      DEBUG_PROG  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG    yLOG_info    ("a_string"     , a_string);
   /*---(parse)--------------------------*/
   rc = yexec_uparse (a_string, &x_argc, x_argv, x_disp);
   DEBUG_PROG  yLOG_value   ("config"    , rc);
   --rce;  if (rc <  0) {
      DEBUG_PROG  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG    yLOG_info    ("x_disp"       , x_disp);
   /*---(execute)------------------------*/
   DEBUG_PROG  yLOG_char    ("a_type"    , a_type);
   --rce;  switch (a_type) {
   case 'd' :
      /*---(args-only)-------------------*/
      rc = PROG_debugging  (x_argc, x_argv);
      DEBUG_PROG  yLOG_value     ("debugging" , rc);
      break;
   case 'i' :
      /*---(args-only)-------------------*/
      rc = PROG__init      (x_argc, x_argv);
      DEBUG_PROG  yLOG_value     ("init"      , rc);
      break;
   case 'a' :
      /*---(args-only)-------------------*/
      rc = PROG__args      (x_argc, x_argv);
      DEBUG_PROG  yLOG_value     ("args"      , rc);
      break;
   case 's' :
      /*---(startup-only)----------------*/
      rc = PROG_startup    (x_argc, x_argv);
      DEBUG_ARGS  yLOG_value     ("startup"   , rc);
      break;
   case 'm' :
      /*---(main/pseudo)-----------------*/
      rc = PROG_pseudo     (x_argc, x_argv);
      DEBUG_PROG  yLOG_value     ("main"      , rc);
      break;
   default  :
      /*---(unknown)---------------------*/
      DEBUG_PROG  yLOG_note    ("a_type is unknown/illegal");
      DEBUG_PROG  yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check trouble)------------------*/
   if (rc <  0) {
      DEBUG_PROG  yLOG_exitr   (__FUNCTION__, rc);
      return rc;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG  yLOG_exit  (__FUNCTION__);
   return 1;
}


