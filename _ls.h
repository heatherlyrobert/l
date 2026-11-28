/*===[[ HEADER GUARD ]]=======================================================*/
/*········´ ´···············guard·´ ´·········································*/
#ifndef     ls_guard   
#define     ls_guard                loaded
/*········´ ´·····················´ ´·········································*/



/*===[[ BEG GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/
/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2026 robert.s.heatherly at balsashrike at gmail dot com"

#define  P_LICENSE     \
   "the only place you could have gotten this code is my github, my website,¦"   \
   "or illegal sharing. given that, you should be aware that this is GPL licensed."

#define  P_COPYLEFT    \
   "the GPL COPYLEFT REQUIREMENT means any modifications or derivative works¦"   \
   "must be released under the same GPL license, i.e, must be free and open."

#define  P_INCLUDE     \
   "the GPL DOCUMENTATION REQUIREMENT means that you must include the original¦" \
   "copyright notice and the full licence text with any resulting anything."

#define  P_AS_IS       \
   "the GPL NO WARRANTY CLAUSE means the software is provided without any¦"      \
   "warranty and the author cannot be held liable for damages."

#define  P_THEFT    \
   "if you knowingly violate the spirit of these ideas, i suspect you might¦"    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
/*===[[ END GNU GENERAL PUBLIC LICENSE (GPL) WARNING ]]=======================*/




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




/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/
/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2020 robert.s.heatherly at balsashrike at gmail dot com"

#define  P_LICENSE     \
   "the only place you could have gotten this code is my github, my website,¦"   \
   "or illegal sharing. given that, you should be aware that this is GPL licensed."

#define  P_COPYLEFT    \
   "the GPL COPYLEFT REQUIREMENT means any modifications or derivative works¦"   \
   "must be released under the same GPL license, i.e, must be free and open."

#define  P_INCLUDE     \
   "the GPL DOCUMENTATION REQUIREMENT means that you must include the original¦" \
   "copyright notice and the full licence text with any resulting anything."

#define  P_AS_IS       \
   "the GPL NO WARRANTY CLAUSE means the software is provided without any¦"      \
   "warranty and the author cannot be held liable for damages."

#define  P_THEFT    \
   "if you knowingly violate the spirit of these ideas, i suspect you might¦"    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/



/*===[[ HEADER ]]=============================================================*/
/*                      ´·········1·········2·········3·········4·········5·········6·········7*/
/*--------- 12345678901 ´123456789-123456789-123456789-123456789-123456789-123456789-123456789-*/
/*········· ··········· ´·····························´········································*/
#define     P_NAME      "_ls"      
/*········· ··········· ´·····························´········································*/
#define     P_FOCUS     ""
#define     P_NICHE     ""
#define     P_SUBJECT   "fullsome directory listing"
#define     P_PURPOSE   "provide simplier, more specialized directory listing"
/*········· ··········· ´·····························´········································*/
#define     P_NAMESAKE  "helios-phaeton (radiant one)"
#define     P_PRONOUNCE "hee·lee·ohs fay·tuhn"
#define     P_HERITAGE  "the all-seeing titan god of the sun and clear sight"
#define     P_BRIEFLY   "all-seeing sun god"
#define     P_IMAGERY   "drives the sun across the sky in a chariot pulled by winged horses"
#define     P_REASON    "helios looks down on earth"
/*········· ··········· ´·····························´········································*/
#define     P_ONELINE   P_NAMESAKE " " P_SUBJECT
/*········· ··········· ´·····························´········································*/
#define     P_HOMEDIR   "/home/system/l.directory_lister"
#define     P_BASENAME  "l"
#define     P_FULLPATH  "/usr/local/bin/_ls"
#define     P_SUFFIX    "···"
#define     P_CONTENT   "···"
/*········· ··········· ´·····························´········································*/
#define     P_SYSTEM    "gnu/linux   (powerful, ubiquitous, technical, and hackable)"
#define     P_LANGUAGE  "ansi-c      (wicked, limitless, universal, and everlasting)"
#define     P_COMPILER  "gcc 5.3.0"
#define     P_CODESIZE  "small       (appoximately 1,000 slocl)"
/*········· ··········· ´·····························´········································*/
#define     P_DEPSTDC   "stdio,stdlib,string"
#define     P_DEPPOSIX  "unistd,time,dirent,sys/stat"
#define     P_DEPCORE   "yLOG,yURG,ySTR,yCONV"
#define     P_DEPVIKEY  "´"
#define     P_DEPGRAPH  "´"
#define     P_DEPOTHER  "ySORT"
#define     P_DEPSOLO   ""
/*········· ··········· ´·····························´········································*/
#define     P_AUTHOR    "heatherlyrobert"
#define     P_CREATED   "2020-04"
/*········· ··········· ´·····························´········································*/
#define     P_VERMAJOR  "2.-- production"
#define     P_VERMINOR  "2.0- leveled-up ;)"                     
#define     P_VERNUM    "2.0d"
#define     P_VERTXT    "updated for ySTR to yCONV function migration"
/*········· ··········· ´·····························´········································*/
#define     P_PRIORITY  "direct, simple, brief, vigorous, and lucid (h.w. fowler)"
#define     P_PRINCIPAL "[grow a set] and build your wings on the way down (r. bradbury)"
#define     P_REMINDER  "there are many better options, but i *own* every byte of this one"
/*········· ··········· ´·····························´········································*/
#define     P_HEADERS   P_FOCUS, P_NICHE, P_SUBJECT, P_PURPOSE, P_NAMESAKE, P_PRONOUNCE, P_HERITAGE, P_BRIEFLY, P_IMAGERY, P_REASON, P_ONELINE, P_HOMEDIR, P_BASENAME, P_FULLPATH, P_SUFFIX, P_CONTENT, P_SYSTEM, P_LANGUAGE, P_COMPILER, P_CODESIZE, P_DEPSTDC, P_DEPPOSIX, P_DEPCORE, P_DEPVIKEY, P_DEPOTHER, P_DEPGRAPH, P_DEPSOLO, P_AUTHOR, P_CREATED, P_VERMAJOR, P_VERMINOR, P_VERNUM, P_VERTXT
/*········· ··········· ´·····························´········································*/
/*--------- 12345678901 ´123456789-123456789-123456789-123456789-123456789-123456789-123456789-*/
/*                      ´·········1·········2·········3·········4·········5·········6·········7*/
/*===[[ HEADER END ]]=========================================================*/









/*===[[ HEADERS ]]============================================================*/
#include     <stdio.h>
#include     <stdlib.h>
#include     <string.h>
#include     <unistd.h>
#include     <time.h>
#include     <dirent.h>
#include     <sys/stat.h>
#include     <limits.h>

#include     <yLOG.h>
#include     <yURG.h>
#include     <ySTR.h>
#include     <yENV.h>
#include     <yCONV.h>

#include     <ySORT.h>



typedef struct dirent  tENTRY;
typedef struct stat    tSTAT;


#define      B_ENTRY   'e'


typedef  struct cKEEP  tKEEP;
struct cKEEP {
   int         k_len;
   char        k_name         [LEN_HUND];
   char        k_sort         [LEN_HUND];
};


typedef struct cMY  tMY;
struct cMY {
   /*---(overall)-----------*/
   char        version        [LEN_HUND];
   char        c_path         [LEN_PATH];
   /*---(data config)-------*/
   char        c_self;
   char        c_hide;
   char        c_temp;
   char        c_white       [LEN_FULL];
   char        c_black       [LEN_FULL];
   /*---(show config)-------*/
   char        c_term;
   char        m_exim;
   char        m_titles;
   char        m_detail;
   char        c_scope;
   char        c_sort;
   char        c_regex        [LEN_HUND];
   char        c_aged;
   char        c_ages         [LEN_TERSE];
   char        c_size;
   char        c_sizes        [LEN_TERSE];
   char        c_lower;
   char        c_dottop;
   char        c_hids;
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
#define     LS_FULL     'f'

#define     LS_NAME     'n'
#define     LS_DATE     'd'
#define     LS_SIZE     's'


/*===[[ _ls_prog.c ]]=========================================================*/
/*········´ ´·············support·´ ´·········································*/
char*       PROG_version            (void);
/*········´ ´···········debugging·´ ´·········································*/
char        PROG__header            (void);
char        PROG_debugging          (int a_argc, char *a_argv []);
/*········´ ´·············startup·´ ´·········································*/
char        PROG__init              (int a_argc, char *a_argv[]);
char        PROG__args              (int a_argc, char *a_argv[]);
char        PROG_startup            (int a_argc, char *a_argv[]);
/*········´ ´··············driver·´ ´·········································*/
char        PROG_pseudo             (int a_argc, char *a_argv []);
/*········´ ´············shutdown·´ ´·········································*/
char        PROG__end               (void);
char        PROG_shutdown           (void);
/*········´ ´················DONE·´ ´·········································*/


/*===[[ _ls_prog.c ]]=========================================================*/
/*········´ ´·············program·´ ´·········································*/
char        DATA_init               (void);
/*········´ ´················pull·´ ´·········································*/
char        DATA__handler           (int a_read, int a_accept, int a_len, char a_name [LEN_HUND]);
char        DATA_pull               (char a_path [LEN_PATH], char c_self, char c_hide, char c_temp, char c_white [LEN_FULL], char c_black [LEN_FULL]);
/*········´ ´················DONE·´ ´·········································*/


char        SHOW__entry             (int c, char a_path [LEN_PATH], int a_len, char a_name [LEN_HUND]);
char        SHOW_driver             (char a_path [LEN_PATH]);

/*> char        SHOW__titles            (void);                                       <*/
/*> char        SHOW__totals            (void);                                       <*/
/*> char        SHOW__perms             (tSTAT s, char a_detail, char a_perms [10]);   <*/


#endif
