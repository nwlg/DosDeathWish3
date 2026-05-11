# Makefile para Open Watcom
OBJ=obj/main.o obj/video.o obj/actors.o obj/actor_defs.o obj/sprites.o obj/glmain.o obj/gslgame.o obj/spawn.o obj/printer.o obj/hud.o obj/targeting.o obj/logic/actor_logic_utils.o obj/logic/protal.o obj/logic/ene0l.o obj/logic/ene1l.o obj/logic/ene2l.o obj/logic/miladyl.o obj/logic/exploding.o obj/logic/oldladyl.o obj/logic/doctorl.o obj/logic/polil.o obj/logic/telel.o obj/logic/chairl.o obj/logic/tablel.o obj/logic/boss0l.o obj/logic/iteml.o obj/map.o obj/minimap.o obj/persistent_actors.o obj/street_render.o obj/sound.o obj/text.o obj/collision.o obj/logic/finalboss.o obj/logic/protabullseye.o
CC=wcc386
CFLAGS=-od 
LINK=wcl386
#LFLAGS=
DISTDIR=../dist


all: ddw3.exe

ddw3.exe: $(OBJ)
    $(LINK) $(OBJ) -fe=ddw3.exe -l=dos4g
#-d2 -Wl,@options.txt -fm=symbols.txt

dist: ddw3.exe .SYMBOLIC
	mkdir -p $(DISTDIR)
	rm -rf $(DISTDIR)/*
	cp ddw3.exe $(DISTDIR)/
	cp dos4gw.exe $(DISTDIR)/
	cp -R bin $(DISTDIR)/
	cp ../dosbox/START.BAT $(DISTDIR)/
	cp ../dosbox/run-ddw3.sh $(DISTDIR)/
	cp ../dosbox/dosbox-dist.conf $(DISTDIR)/dosbox.conf
	cp ../dosbox/README-DIST.TXT $(DISTDIR)/README.TXT
	chmod +x $(DISTDIR)/run-ddw3.sh
	@echo Distribution ready in $(DISTDIR)

dist-clean: .SYMBOLIC
	rm -rf $(DISTDIR)/*

obj/main.o: main.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/video.o: video.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/actors.o: actors.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/actor_defs.o: actor_defs.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/sprites.o: sprites.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/glmain.o: glmain.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/gslgame.o: gslgame.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/spawn.o: spawn.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/printer.o: printer.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/hud.o: hud.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/targeting.o: targeting.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/actor_logic_utils.o: logic/actor_logic_utils.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/protal.o: logic/protal.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/ene0l.o: logic/ene0l.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/ene1l.o: logic/ene1l.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/ene2l.o: logic/ene2l.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/miladyl.o: logic/miladyl.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/exploding.o: logic/exploding.c
    $(CC) $(CFLAGS) $< -fo=$@
    
obj/logic/oldladyl.o: logic/oldladyl.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/doctorl.o: logic/doctorl.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/polil.o: logic/polil.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/telel.o: logic/telel.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/chairl.o: logic/chairl.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/tablel.o: logic/tablel.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/boss0l.o: logic/boss0l.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/iteml.o: logic/iteml.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/finalboss.o: logic/finalboss.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/logic/protabullseye.o: logic/protabullseye.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/map.o: map.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/minimap.o: minimap.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/persistent_actors.o: persistent_actors.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/street_render.o: street_render.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/sound.o: sound.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/collision.o: collision.c
    $(CC) $(CFLAGS) $< -fo=$@

obj/text.o: text.c
    $(CC) $(CFLAGS) $< -fo=$@

clean: .SYMBOLIC
    rm obj/*.o obj/logic/*.o 
	rm ddw3.exe
	rm *.err logic/*.err
#    rm symbols*.txt
