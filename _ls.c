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



/*===[[ HEADERS ]]============================================================*/
#include     <stdio.h>
#include     <stdlib.h>
#include     <string.h>
#include     <time.h>
#include     <dirent.h>
#include     <sys/stat.h>



/*===[[ GLOBALS ]]============================================================*/
/*---(display controllers)----------------------*/
char         show_all    = 'n';
char         show_more   = 'y';
char         show_most   = 'n';
char         sort_type   = 'n';
char         show_file   = 'n';
char         show_titles = 'n';
#define      ALL       (show_all    == 'y') 
#define      MORE      if (show_more   == 'y') 
#define      MOST      if (show_most   == 'y') 
#define      TITLES    (show_titles == 'y') 
/*---(totals)-----------------------------------*/
int          total     = 0;
int          hidden    = 0;
int          directory = 0;
int          dirs      = 0;
int          files     = 0;
/*---(file names)-------------------------------*/
char       **args;
int          start     = 1;
int          max       = 1;
/*---(formatting areas)-------------------------*/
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



/*===[[ FUNCTIONS ]]==========================================================*/

/*---(called for each potential entry)------------------------------*/
/*> static int                                                                                  <* 
 *> file_filter (const struct dirent *a_entry)                                                  <* 
 *> {                                                                                           <* 
 *>    /+---(full statistics)------------------+/                                               <* 
 *>    ++total;                                                                                 <* 
 *>    struct stat     s;                                                                       <* 
 *>    lstat (a_entry->d_name, &s);                                                             <* 
 *>    /+> if (a_entry->d_name[0] == '.')  ++hidden;                                      <+/   <* 
 *>    if (a_entry->d_name[0] == '.' && !S_ISDIR(s.st_mode)) ++hidden;                          <* 
 *>    if (S_ISDIR(s.st_mode))                               ++directory;                       <* 
 *>    /+---(specific files)-------------------+/                                               <* 
 *>    if (show_file == 'y') {                                                                  <* 
 *>       int i;                                                                                <* 
 *>       for (i = start; i < max; ++i) if (strcmp(a_entry->d_name, args[i]) == 0) return 1;    <* 
 *>       return 0;                                                                             <* 
 *>    }                                                                                        <* 
 *>    /+---(all files)------------------------+/                                               <* 
 *>    if (ALL) return 1;                                                                       <* 
 *>    /+---(normal)---------------------------+/                                               <* 
 *>    int len = strlen(a_entry->d_name);                                                       <* 
 *>    if (len > 1 && strcmp(a_entry->d_name + (len - 1), "~") == 0)    return 0;               <* 
 *>    if (len > 4 && strcmp(a_entry->d_name + (len - 4), ".swp") == 0) return 0;               <* 
 *>    if (a_entry->d_name[0] == '.')                                   return 0;               <* 
 *>    /+---(complete)-----------------------------------+/                                     <* 
 *>    return 1;                                                                                <* 
 *> }                                                                                           <*/


/*---(called by qsort to order the entries)-------------------------*/
/*> static int                                                                        <* 
 *> file_compare (const struct dirent **pa, const struct dirent **pb) {               <* 
 *>    /+---(locals)----------------------------+/                                    <* 
 *>    struct dirent   a, b;                                                          <* 
 *>    char           *as, *bs;                                                       <* 
 *>    struct stat     s, t;                                                          <* 
 *>    /+---(init)------------------------------+/                                    <* 
 *>    a = **pa;                                                                      <* 
 *>    b = **pb;                                                                      <* 
 *>    /+---(get structure)---------------------+/                                    <* 
 *>    lstat(a.d_name, &s);                                                           <* 
 *>    lstat(b.d_name, &t);                                                           <* 
 *>    /+---(sort)------------------------------+/                                    <* 
 *>    switch (sort_type) {                                                           <* 
 *>    case 's' :                                                                     <* 
 *>       if (s.st_size < t.st_size)   return 1;                                      <* 
 *>       break;                                                                      <* 
 *>    case 't' :                                                                     <* 
 *>       if (s.st_mtime < t.st_mtime) return 1;                                      <* 
 *>       break;                                                                      <* 
 *>    case 'n' :                                                                     <* 
 *>    default  :                                                                     <* 
 *>       as = a.d_name;                                                              <* 
 *>       bs = b.d_name;                                                              <* 
 *>       if (as[0] == '_' || as[0] == '.') ++as;                                     <* 
 *>       if (bs[0] == '_' || bs[0] == '.') ++bs;                                     <* 
 *>       return strcmp(as, bs);                                                      <* 
 *>       break;                                                                      <* 
 *>    }                                                                              <* 
 *>    /+---(complete)-----------------------------------+/                           <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

/*---(read cli args)------------------------------------------------*/
/*> char                                                                              <* 
 *> init (int argc, char *argv[])                                                     <* 
 *> {                                                                                 <* 
 *>    /+---(defense)------------------------------------+/                           <* 
 *>    if (argc <= 1) return 0;                                                       <* 
 *>    /+---(check for short args)-----------------------+/                           <* 
 *>    if (argv[1][0] == '-') {                                                       <* 
 *>       ++start;                                                                    <* 
 *>       if (strchr(argv[1], 'a') != NULL)  show_all    = 'y';                       <* 
 *>       if (strchr(argv[1], 'l') != NULL)  show_most   = 'y';                       <* 
 *>       if (strchr(argv[1], 'S') != NULL)  sort_type   = 's';                       <* 
 *>       if (strchr(argv[1], 't') != NULL)  sort_type   = 't';                       <* 
 *>       if (strchr(argv[1], 'V') != NULL)  show_titles = 'y';                       <* 
 *>       if (strchr(argv[1], '1') != NULL)  { show_more = show_most = 'n'; }         <* 
 *>       if (strcmp(argv[1], "-h") == 0)  {                                          <* 
 *>          printf("heatherly directory lister :: _ls [-alSt1]\n");                  <* 
 *>          return 0;                                                                <* 
 *>       }                                                                           <* 
 *>    }                                                                              <* 
 *>    /+---(check for specific files)-------------------+/                           <* 
 *>    args = argv;                                                                   <* 
 *>    max  = argc;                                                                   <* 
 *>    if (max - start > 0) show_file = 'y';                                          <* 
 *>    /+---(complete)-----------------------------------+/                           <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

/*---(formatting)---------------------------------------------------*/
/*> char                                                                                                 <* 
 *> titles (void)                                                                                        <* 
 *> {                                                                                                    <* 
 *>    if (TITLES) {                                                                                     <* 
 *>       MOST      printf("t ---ugo -inode- lnk owns grps ymdht ---meg--- %%  name----------------");   <* 
 *>       else MORE printf("t ugo ymd-hm -meg-  name----------------");                                  <* 
 *>       else      printf("name----------------");                                                      <* 
 *>       if      (sort_type == 'n') printf(" (by name)\n");                                             <* 
 *>       else if (sort_type == 's') printf(" (by size)\n");                                             <* 
 *>       else if (sort_type == 't') printf(" (by time)\n");                                             <* 
 *>    }                                                                                                 <* 
 *>    /+---(complete)-----------------------------------+/                                              <* 
 *>    return 0;                                                                                         <* 
 *> }                                                                                                    <*/

/*> char                                                                                        <* 
 *> totals (int a_num, int a_hids)                                                              <* 
 *> {                                                                                           <* 
 *>    if (TITLES) {                                                                            <* 
 *>       printf("  --- %s : showing %d (%d dirs, %d hids) of %d total (%d dirs, %d hids)\n",   <* 
 *>             (a_num == total) ? "FULL" : "partial",                                          <* 
 *>             a_num, dirs, a_hids, total, directory, hidden);                                 <* 
 *>    }                                                                                        <* 
 *>    /+---(complete)-----------------------------------+/                                     <* 
 *>    return 0;                                                                                <* 
 *> }                                                                                           <*/

/*> char                                                                                           <* 
 *> collect (struct stat s)                                                                        <* 
 *> {                                                                                              <* 
 *>    /+---(permissions)-----------------------------+/                                           <* 
 *>    char  x[10];                                                                                <* 
 *>    snprintf(x, 10, "%06o", s.st_mode);                                                         <* 
 *>    MOST snprintf(perms, 10, "%s", x);                                                          <* 
 *>    else snprintf(perms, 10, "%c%c%c", x[3], x[4], x[5]);                                       <* 
 *>    /+---(file type)-------------------------------+/                                           <* 
 *>    if      (S_ISREG(s.st_mode)) {                                                              <* 
 *>       if (x[2] > '0') type = 's';                                                              <* 
 *>       else            type = '-';                                                              <* 
 *>       ++files;                                                                                 <* 
 *>    }                                                                                           <* 
 *>    else if (S_ISDIR(s.st_mode))  {  type = 'd'; ++dirs; }                                      <* 
 *>    else if (S_ISLNK(s.st_mode))  {  type = '>'; }                                              <* 
 *>    else if (S_ISCHR(s.st_mode))  {  type = 'c'; }                                              <* 
 *>    else if (S_ISBLK(s.st_mode))  {  type = 'b'; }                                              <* 
 *>    else if (S_ISFIFO(s.st_mode)) {  type = 'p'; }                                              <* 
 *>    else                          {  type = 'x'; }                                              <* 
 *>    /+---(extended attributes)---------------------+/                                           <* 
 *>    int links = s.st_nlink;                                                                     <* 
 *>    if (links > 999) links = 999;                                                               <* 
 *>    snprintf(hlink, 10, "%03d", links);                                                         <* 
 *>    snprintf(inode, 10, "%07x", (int) s.st_ino);                                                <* 
 *>    snprintf(owner, 10, "%04d", s.st_uid);                                                      <* 
 *>    snprintf(group, 10, "%04d", s.st_gid);                                                      <* 
 *>    if (type == '-' && links > 1) type = '+';                                                   <* 
 *>    /+---(time)------------------------------------+/                                           <* 
 *>    struct tm *t = localtime(&s.st_mtime);                                                      <* 
 *>    /+---(year)-------+/                                                                        <* 
 *>    char year  = t->tm_year - 101 + '0';                                                        <* 
 *>    if (year < '0') year  = '<';                                                                <* 
 *>    if (year > '9') year  = year - '9' + 'a';                                                   <* 
 *>    if (year > 'z') year = '>';                                                                 <* 
 *>    /+---(month)------+/                                                                        <* 
 *>    char month = t->tm_mon  + 'a';                                                              <* 
 *>    char day   = t->tm_mday + '0';                                                              <* 
 *>    /+---(day)--------+/                                                                        <* 
 *>    if (day > '9') day = day - '9' - 1 + 'a';                                                   <* 
 *>    /+---(consol)-----+/                                                                        <* 
 *>    snprintf(mtime, 10, "%c%c%c%c%d", year , month, day, t->tm_hour + 'a'  , t->tm_min / 10);   <* 
 *>    /+---(size)------------------------------------+/                                           <* 
 *>    float megs = ((float) s.st_size) / (1024 * 1024);                                           <* 
 *>    MOST {                                                                                      <* 
 *>       if (megs >   99.999999) megs = 99.999999;                                                <* 
 *>       snprintf(msize, 10, "%9.6f", megs);                                                      <* 
 *>       int  pct  = (int) (((float) s.st_size / (s.st_blocks * 512)) * 10);                      <* 
 *>       char rate = pct + '0';                                                                   <* 
 *>       if (pct > 9) rate = '-';                                                                 <* 
 *>       snprintf(dense, 10, "%c", rate);                                                         <* 
 *>    }                                                                                           <* 
 *>    else {                                                                                      <* 
 *>       if (megs >= 10.000) megs = 9.999;                                                        <* 
 *>       snprintf(msize, 10, "%5.3f", megs);                                                      <* 
 *>    }                                                                                           <* 
 *>    /+---(complete)-----------------------------------+/                                        <* 
 *>    return 0;                                                                                   <* 
 *> }                                                                                              <*/

/*> char                                                                                                                                        <* 
 *> show ()                                                                                                                                     <* 
 *> {                                                                                                                                           <* 
 *>    /+---(print name)------------------------------+/                                                                                        <* 
 *>    MOST      snprintf(fline, 110, "%c %s %s %s %s %s %s %s %s  %s", type, perms, inode, hlink, owner, group, mtime, msize, dense, fname);   <* 
 *>    else MORE snprintf(fline, 110, "%c %s %s %s  %s", type, perms, mtime, msize, fname);                                                     <* 
 *>    else      snprintf(fline, 110, "%s", fname);                                                                                             <* 
 *>    printf("%s\n", fline);                                                                                                                   <* 
 *>    /+---(complete)-----------------------------------+/                                                                                     <* 
 *>    return 0;                                                                                                                                <* 
 *> }                                                                                                                                           <*/

/*---(main program)-------------------------------------------------*/
/*> int                                                                               <* 
 *> main (int argc, char *argv[])                                                     <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-------------------------------------+/                           <* 
 *>    struct dirent **eps;                                                           <* 
 *>    int             n;                                                             <* 
 *>    struct stat     s;                                                             <* 
 *>    /+---(read cli args)------------------------------+/                           <* 
 *>    init(argc, argv);                                                              <* 
 *>    /+---(open current directory)---------------------+/                           <* 
 *>    n = scandir("./", &eps, file_filter, file_compare);                            <* 
 *>    if (n < 0) {                                                                   <* 
 *>       printf("could not open directory\n");                                       <* 
 *>       return -1;                                                                  <* 
 *>    }                                                                              <* 
 *>    /+---(holding variables)--------------------------+/                           <* 
 *>    int  hids  = 0;                                                                <* 
 *>    int  count = 0;                                                                <* 
 *>    titles();                                                                      <* 
 *>    for (count = 0; count < n; ++count) {                                          <* 
 *>       lstat(eps[count]->d_name, &s);                                              <* 
 *>       collect(s);                                                                 <* 
 *>       snprintf(fname, 100, "%s", eps[count]->d_name);                             <* 
 *>       if (eps[count]->d_name[0] == '.' && !S_ISDIR(s.st_mode)) ++hids;            <* 
 *>       show();                                                                     <* 
 *>    }                                                                              <* 
 *>    /+---(footer)-------------------------------------+/                           <* 
 *>    totals(n, hids);                                                               <* 
 *>    /+---(complete)-----------------------------------+/                           <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/



/*============================----(source-end)----============================*/
