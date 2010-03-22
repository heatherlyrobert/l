#*============================---(source-start)---============================*#

#*---(specific variables)-------------*#
PROG    = _ls

#*---(standard variables)-------------*#
COMP    = gcc -c -ansi -Wall -Wextra
INC     = 
LINK    = gcc 
LIBS    = 
LIBS_S  = 
COPY    = cp -f
CLEAN   = rm -f
ECHO    = @echo

#*---(make programs)------------------*#
${PROG}            : ${PROG}.o
	${LINK}  -o ${PROG}  ${PROG}.o ${LIBS}

#*---(make components)----------------*#
${PROG}.o      : ${PROG}.c
	${COMP}  ${PROG}.c

#*---(housecleaning)------------------*#
clean              :
	${ECHO}  cleaning out object, backup, and temp files
	${CLEAN} *.o
	${CLEAN} *~
	${CLEAN} temp*

bigclean           :
	${CLEAN} .*.swp

install            : ${PROG}
	${ECHO}  installing in b_nvdo
	${COPY}  ${PROG}  /home/dotsuu/b_nvdo/


#*============================----(source-end)----============================*#
