# Makefile para Open Watcom
OBJ=main.o video.o actors.o glmain.o gslgame.o protal.o ene0l.o map.o sound.o collisio.o
CC=wcc386
CFLAGS=-od 
LINK=wcl386
#LFLAGS=


all: engine.exe

engine.exe: $(OBJ)
    $(LINK) $(OBJ) -fe=ddw3.exe -l=dos4g -fm=symbols.txt -d2
#-Wl,@options.txt

main.o: main.c video.h actors.h
    $(CC) $(CFLAGS) main.c

video.o: video.c video.h
    $(CC) $(CFLAGS) video.c

actors.o: actors.c actors.h
    $(CC) $(CFLAGS) actors.c

glmain.o: glmain.c glmain.h
    $(CC) $(CFLAGS) glmain.c

gslgame.o: gslgame.c gslgame.h
    $(CC) $(CFLAGS) gslgame.c

protal.o: logic/protal.c actors.h
    $(CC) $(CFLAGS) logic/protal.c

ene0l.o: logic/ene0l.c actors.h
    $(CC) $(CFLAGS) logic/ene0l.c

map.o: map.c map.h
    $(CC) $(CFLAGS) map.c

sound.o: sound.c sound.h
    $(CC) $(CFLAGS) sound.c

collisio.o: collisio.c collisio.h
    $(CC) $(CFLAGS) collisio.c

clean:
    rm *.o 
	rm *.exe
	rm *.err
    rm symbols*.txt
