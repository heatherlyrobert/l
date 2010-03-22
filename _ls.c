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
 *   unix version, duplicate capabilities of other utilities rather than
 *   integrate with them, or do fancy things to avoid shell programming.
 *
 *   >> what _ls will do is...
 *      - list the files in the current working directory only
 *      - show the files alphabetically, date, or size to make them easy to find
 *      - have a one name only, normal, and all characteristics mode
 *      - have standard column widths and whitespace separators
 *      - give output recognizable as a variation on ls
 *      - will use CLI options that line up with those on gnu ls where possible
 *
 *   >> what _ls will not do...
 *      - will not have any real error checking        (just not dangerous)
 *      - will not handle ACL                          (i just don't care)
 *      - will not have a recursive option             (use shell script)
 *      - will not follow symbolic links
 *      - will not handle wide characters
 *      - will not adapt to locales
 *      - will not read environment variables for options
 *      - will not attempt to understand versioning of files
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
 *      - will not have to react to signals specially
 *
 */
/*===[[ END DOC ]]------------------------------------------------------------*/


/*===[[ HEADERS ]]============================================================*/
#include     <stdio.h>
#include     <stdlib.h>
#include     <string.h>
#include     <time.h>
#include     <dirent.h>
#include     <sys/stat.h>


/*===[[ GLOBALS ]]============================================================*/
char         show_all    = 'n';
char         show_more   = 'y';
char         show_most   = 'n';
char         sort_type   = 'n';
char         show_file   = 'n';
#define      ALL       (show_all    == 'y') 
#define      MORE      if (show_more   == 'y') 
#define      MOST      if (show_most   == 'y') 

int          total   = 0;
int          hidden  = 0;
int          start   = 1;
int          max     = 1;
char       **args;


/*===[[ FUNCTIONS ]]==========================================================*/


/*---(called for each potential entry)------------------------------*/
static int
file_filter (const struct dirent *a_entry)
{
   ++total;
   if (a_entry->d_name[0] == '.')  ++hidden;
   /*---(matching)-------------------------*/
   if (show_file == 'y') {
      int i;
      for (i = start; i < max; ++i) {
         if (strcmp(a_entry->d_name, args[i]) == 0) return 1;
      }
      return 0;
   }
   if (ALL) return 1;
   int len = strlen(a_entry->d_name);
   /*---(cut backups)----------------------*/
   if (len > 1 && strcmp(a_entry->d_name + (len - 1), "~") == 0)    return 0;
   /*---(cut swap files)-------------------*/
   if (len > 4 && strcmp(a_entry->d_name + (len - 4), ".swp") == 0) return 0;
   /*---(cut hidden files)-----------------*/
   if (a_entry->d_name[0] == '.')                                   return 0;
   /*---(complete)-----------------------------------*/
   return 1;
}


/*---(called by qsort to order the entries)-------------------------*/
static int
file_compare (const struct dirent **pa, const struct dirent **pb) {
   struct dirent   a, b;
   char           *as, *bs;
   struct stat     s, t;
   a = **pa;
   b = **pb;
   int v;
   lstat(a.d_name, &s);
   lstat(b.d_name, &t);
   switch (sort_type) {
   case 's':
      v = (s.st_size < t.st_size);
      break;
   case 't':
      v = (s.st_mtime < t.st_mtime);
      break;
   case 'n':
   default :
      as = a.d_name;
      bs = b.d_name;
      if (as[0] == '_' || as[0] == '.') ++as;
      if (bs[0] == '_' || bs[0] == '.') ++bs;
      v = strcmp(as, bs);
      /*> break;                                                                      <*/
   }
   return v;
}


/*---(main program)-------------------------------------------------*/
int
main (int argc, char *argv[])
{
   struct dirent **eps;
   int             n;
   struct stat     s;
   /*---(look at arguments)--------------------------*/
   if (argc > 1) {
      if (argv[1][0] == '-') {
         ++start;
         if (strchr(argv[1], 'a') != NULL)  show_all    = 'y';
         if (strchr(argv[1], 'l') != NULL)  show_most   = 'y';
         if (strchr(argv[1], 'S') != NULL)  sort_type   = 's';
         if (strchr(argv[1], 't') != NULL)  sort_type   = 't';
         if (strchr(argv[1], '1') != NULL)  { show_more = show_most = 'n'; }
         if (strcmp(argv[1], "-h") == 0)  {
            printf("heatherly directory lister :: _ls [-alSt1]\n");
            return 0;
         }
      }
      args = argv;
      max  = argc;
      if (max - start > 0) show_file = 'y';
   }
   /*---(open current directory)---------------------*/
   n = scandir("./", &eps, file_filter, file_compare);
   if (n < 0) {
      printf("could not open directory\n");
      return -1;
   }
   /*---(complete)-----------------------------------*/
   int  hids  = 0;
   char type;
   char perms [10];
   char inode [10];
   char hlink [10];
   char owner [10];
   char group [10];
   char mtime [10];
   char msize [10];
   char dense [10];
   char fname [100];
   char fline [150];

   char  x[10];
   int   y;
   float z;
   struct tm *t;
   char w;
   int count = 0;
   MOST      printf("t ---ugo inodes lnk owns grps ymd-hm ---meg--- %%  name--------------------------");
   else MORE printf("t ugo ymd-hm -meg-  name--------------------------");
   else      printf("name--------------------------");
   if      (sort_type == 'n') printf(" (by name)\n");
   else if (sort_type == 's') printf(" (by size)\n");
   else if (sort_type == 't') printf(" (by time)\n");
   for (count = 0; count < n; ++count) {
      lstat(eps[count]->d_name, &s);
      /*---(file type)-------------------------------*/
      if      (S_ISREG(s.st_mode)) {
         if (x[2] > '0') type = 's';
         else            type = '-';
      }
      else if (S_ISDIR(s.st_mode))    type = 'd';
      else if (S_ISLNK(s.st_mode))    type = '>';
      else if (S_ISCHR(s.st_mode))    type = 'c';
      else if (S_ISBLK(s.st_mode))    type = 'b';
      else if (S_ISFIFO(s.st_mode))   type = 'p';
      else                            type = 'x';
      /*---(permissions)-----------------------------*/
      snprintf(x, 10, "%06o", s.st_mode);
      MOST snprintf(perms, 10, "%s", x);
      else snprintf(perms, 10, "%c%c%c", x[3], x[4], x[5]);
      /*---(extended attributes)---------------------*/
      y = s.st_nlink;
      if (y > 999) y = 999;
      snprintf(inode, 10, "%06x", (int) s.st_ino);
      snprintf(hlink, 10, "%03d", y);
      snprintf(owner, 10, "%04d", s.st_uid);
      snprintf(group, 10, "%04d", s.st_gid);
      /*---(time)------------------------------------*/
      t = localtime(&s.st_mtime);
      char year = t->tm_year - 101 + 'a';
      if (year < 'a') year = '<';
      if (year > 'z') {
         year = year - 'z' - 1 + 'A';
         if (year > 'Z') year = '>';
      }
      char day  = t->tm_mday - 1 + 'a';
      if (day > 'z') day = day - 'z' -1 + 'A';
      snprintf(mtime, 10, "%c%c%c-%c%d", year , t->tm_mon + 'a', day, t->tm_hour + 'a'  , t->tm_min / 6);
      /*---(size)------------------------------------*/
      z = ((float) s.st_size) / (1024 * 1024);
      MOST {
         if (z >   99.999999) z = 99.999999;
         snprintf(msize, 10, "%9.6f", z);
         y = (int) (((float) s.st_size / (s.st_blocks * 512)) * 10);
         w = y + '0';
         if (y > 9) w = '-';
         snprintf(dense, 10, "%c", w);
      }
      else {
         if (z >= 10.000) z = 9.999;
         snprintf(msize, 10, "%5.3f", z);
      }
      /*---(print name)------------------------------*/
      snprintf(fname, 100, "%s", eps[count]->d_name);
      if (eps[count]->d_name[0] == '.') ++hids;
      MOST      snprintf(fline, 110, "%c %s %s %s %s %s %s %s %s  %s", type, perms, inode, hlink, owner, group, mtime, msize, dense, fname);
      else MORE snprintf(fline, 110, "%c %s %s %s  %s", type, perms, mtime, msize, fname);
      else      snprintf(fline, 110, "%s", fname);
      printf("%s\n", fline);
   }
   /*---(complete)-----------------------------------*/
   printf("  --- showing %d (%d hids) of %d total (%d hids)\n",
         n, hids, total, hidden);
   return 0;
}



/*============================----(source-end)----============================*/
