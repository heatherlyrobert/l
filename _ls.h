/*============================---(source-start)---============================*/

/*===[[ START HDOC ]]---------------------------------------------------------*/
/*===[[ HEADER ]]-------------------------------------------------------------*

 *   niche         : simple unix core
 *   application   : _ls
 *   purpose       : create the simplest, most generally useful version of ls
 *   base_system   : gnu/linux
 *   lang_name     : ansi c (because it's right, just, best, and universal)
 *   created       : 2010-03
 *   author        : the_heatherlys
 *   dependencies  : glibc
 * 
 */
/*===[[ DESCRIPTION ]]--------------------------------------------------------*

 *   _ls is a very, very simple, tight, and clean implementation of ls for use
 *   with the heatherly system that does not try to be more than the original
 *   unix version, or duplicate capabilities of other utilities rather than
 *   integrate with them, or do fancy things to avoid shell programming.
 *
 *   what we suspect is that even this version will be able to be simplified in
 *   the future to make for a tighter version.  on the other hand, i hesitate
 *   before building into a larger application, such as a shell, as busybox and
 *   sash do.  i like the cleanliness of separate applications.
 *
 *   >> what _ls will do is...
 *      - list the files in the current working directory only
 *      - show the files alphabetically, date, or size to make them easy to find
 *      - have a one name only, long, and technical/all characteristics mode
 *      - have standard column widths and whitespace separators
 *      - give output recognizable as a variation on ls
 *      - will use CLI options that line up with those on gnu ls where possible
 *      - that's it
 *
 *   >> what _ls will not do...
 *      - will not do other than the current directory (use _cd to see others)
 *      - will not output any kind of color            (to cute and extra)
 *      - will not adapt to number of columns in term  (fussy)
 *      - will not write columner output               (only visual value)
 *      - will not use tabs                            (EVER, hate them)
 *      - will not show any but the modification time
 *      - will not have any custom time styles
 *      - will not show file type symbols/classifiers
 *      - will not turn columns on and off, like group, inode, etc separately
 *      - will not have a block size mode
 *      - will not fuss with non-standard file names   (it is what it is)
 *      - will not show subdirectory contents vs dirname
 *      - will not have many potential formats         (use awk or other)
 *      - will not worry about human readable sizes    (learn it yourself)
 *      - will not have sorting on much but default    (do it with sort)
 *      - will not have any real error checking        (just not that dangerous)
 *      - will not handle ACL                          (i just don't care)
 *      - will not have a recursive option             (use shell script)
 *      - will not follow symbolic links               (never follows anyway)
 *      - will not handle wide characters              (i just don't care)
 *      - will not adapt to locales                    (only for us)
 *      - will not read environment variables          (one way)
 *      - will not attempt to understand versioning    (using git anyway)
 *      - will not have to react to signals specially
 *
 */
/*===[[ END DOC ]]------------------------------------------------------------*/

#define     P_VERNUM    "2.0b"
#define     P_VERTXT    "fixed linux terminal checking to eliminate extended chars"


/*===[[ HEADERS ]]============================================================*/
#include     <stdio.h>
#include     <stdlib.h>
#include     <string.h>
#include     <unistd.h>
#include     <time.h>
#include     <dirent.h>
#include     <sys/stat.h>

#include     <yLOG.h>
#include     <yURG.h>
#include     <ySTR.h>

#include     <ySORT.h>



typedef struct dirent  tENTRY;
typedef struct stat    tSTAT;


#define      B_ENTRY   'e'


typedef  struct cKEEP  tKEEP;
struct cKEEP {
   char        name           [LEN_PATH];
   char        sort           [LEN_PATH];
};


typedef struct cMY  tMY;
struct cMY {
   /*---(overall)-----------*/
   char        version        [LEN_HUND];
   /*---(configuration)-----*/
   char        c_term;
   char        c_titles;
   char        c_scope;
   char        c_detail;
   char        c_sort;
   char        c_regex        [LEN_HUND];
   char        c_aged;
   char        c_ages         [LEN_TERSE];
   char        c_size;
   char        c_sizes        [LEN_TERSE];
   char        c_lower;
   char        c_dottop;
   char        c_hids;
   char        c_spaced;
   /*---(findings)----------*/
   char        nentry;
   tENTRY    **entries;
   /*---(all reviewed)------*/
   int         a_entry;
   int         a_dirs;
   int         a_hdirs;
   int         a_files;
   int         a_hids;
   /*---(all included)------*/
   int         i_entry;
   int         i_dirs;
   int         i_hdirs;
   int         i_files;
   int         i_hids;
   /*---(done)--------------*/
};
extern tMY  my;


#define     LS_ONE      '-'
#define     LS_SHORT    's'
#define     LS_MEDIUM   'm'
#define     LS_LONG     'l'
#define     LS_FLIP     'f'

#define     LS_NAME     'n'
#define     LS_DATE     'd'
#define     LS_SIZE     's'


/*345678901-12345678901-12345678901-12345678901-12345678901-12345678901-123456*/
char*       PROG_version            (void);
char        PROG__header            (void);
char        PROG_urgents            (int a_argc, char *a_argv []);
char        PROG__init              (int a_argc, char *a_argv[]);
char        PROG__args              (int a_argc, char *a_argv[]);
char        PROG_startup            (int a_argc, char *a_argv[]);
char        PROG__end               (void);
char        PROG_shutdown           (void);


char        DATA_driver             (char a_path [LEN_PATH]);


char        SHOW__titles            (void);
char        SHOW__totals            (void);
char        SHOW__perms             (tSTAT s, char a_detail, char a_perms [10]);

