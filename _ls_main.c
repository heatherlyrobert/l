#include    "_ls.h"


char
main                    (int a_argc, char *a_argv[])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =  -10;
   /*> int         c           =    0;                                                <*/
   /*> tSTAT       s           = NULL;                                                <*/
   /*> int         x_hidden    =    0;                                                <*/
   /*> int         i           =    0;                                                <*/
   /*---(read cli args)------------------*/
   rc = PROG_urgents  (a_argc, a_argv);
   --rce;  if (rc < 0) {
      return rce;
   }
   rc = PROG_startup  (a_argc, a_argv);
   --rce;  if (rc < 0) {
      return rce;
   }
   DATA_driver (".");
   SHOW_driver ();
   rc = PROG_shutdown ();
   --rce;  if (rc < 0) {
      return rce;
   }
   /*---(complete)-----------------------*/
   return 0;
}
