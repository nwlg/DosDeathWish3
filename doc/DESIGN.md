# Design document

- [Design document](#design-document)
  - [Foreword](#foreword)
  - [General description](#general-description)
  - [Map \& location explanation](#map--location-explanation)
  - [Characters(Actors)](#charactersactors)
  - [Game objectives. Ways to finish.](#game-objectives-ways-to-finish)
  - [Action and collisions](#action-and-collisions)
  - [Street structure](#street-structure)
  - [Street pasive actors](#street-pasive-actors)
  - [Key concepts](#key-concepts)
  - [Actor statuses](#actor-statuses)
  - [Tools.](#tools)


## Foreword
This design document is about the MSDOS remake for the 1987  Gremling Graphics "Death Wish 3".
The aim of the project is to gain some experience on developing on obsolete MSDOS operating system, writing code on C/ASM with Open Watcom V2.

![Deatch Wish 3](PICS/loadscr.png)

## General description
There is no need to follow every detail of the original game, but it's good to keep the original idea. A proper run-and-gun with great adult-oriented elements such as killing people, prostitution, exploding people and so.
The game follows the same pseudo 3d map effect, where the main character, the player, is facing N, W, S or E. So every single place on the map has 4 different views.
There are doors to enter the buildings.
Weapons & bosses are always inside buildings.
TBE (we need to explain how street map, buildings map, doors & street furniture are stored)
Windows. TBD
Dashboard. TBD

## Map & location explanation

![Map explanation](PICS/mapexpl.jpg)



## Characters(Actors)
 There are several actor types:
- Prota. Player character
    Could use several weapons. 4 Initially.
    Wears a bulletproof vest and has an injury bar. When the injury bar reaches its maximum value (100), the game ends.
    Regular punches increases injury. Shots makes a whole on vest. If hole is made on a previous hit area, a large injury increase happens.
- Punk enemy holding gun. Shoots at prota, old lady & cop.
- Punk enemy without gun. Hits prota, old lady, cop and club enemy.
- Club enemy. Hits prota, old lady, cop and any punk enemy.
- Cop. Shoots at enemies and prota if he kills many cops (10?).
- Doctor. Removes dead bodies from streets.
- Hooker. Untouchable.
- Old lady. Can be hurt by any shot. May kill enemy.
- Boss. It's sitting down front a table. The table is another actor. Killing bosses is the main game target.
- Furniture. Table, TV, etc. can be shot.
- Weapon or bullet proof vest. Item to be collected to increase Prota arsenal or protection.
  
  ![All sprites](PICS/allspr.png)


## Game objectives. Ways to finish.
The original game targets are killing bosses. They are respawned, so game never finishes. It's imposible to finish the game and having a happy end. It's quite frustraiting.

This remake has a few bosses, and once they are all defeated, a final, more challenging boss appears with enhanced protection or similar features. TBD (details on the final boss’s increased difficulty).

On the other hand, Prota can die if their injury level reaches its maximum (e.g., 100).


## Action and collisions
- Attack. There two types of attack algorithms:
  - Short distance, basically an actor hitting another actor. This is performed by 
    - Punk enemy without gun (hitting another actor including prota)
    - Club enemy (hitting another actor including prota)
    - Old lady (hitting an enemy).
  - Long distance, basically shots from weapons performed by 
    - Prota (hitting cop, old lady, punk enemy without gun, punk enemy with gun, club enemy , prostitute? TODO)
    - Punk enemy holding gun (hitting prota, cop, old lady, prostitute? TODO)
    - Cop (hitting punk enemy without gun, punk enemy with gun, club enemy, prota if prota killed several cops)
    - Final game boss (hitting prota)

The guy to deal with this is per frame, calculating an integer array were first position contains actor index having the smallest X coordinate on the current street, next position contains next actor index with the next smallest coordinate on the current screen.
Let's call it CurrentSortedActorLocationX. 
Each actor must have the index on this CurrentSortedActorLocationX where to find itself, so it will be easy to find out what other actors are closer to you (left & right).
<< TODO: Expand this info>>
    
Collision per character will be simple to calculate just checking actors around itself whether it's short distance or long distance.

We may use library quickshort code at << stdlib.h >>


## Street structure
Every street is max 320x9 wide, 128 height. Each 320x128 is a street section.
Every street section is composed by 4 blocks (4 steet areas)
Street areas:
- Left 96x128 , open or close
- Center 104x128, open or close
- Right 96x128 , open or close
- Down  24x128 , open or close
  
  This will be upgraded to contain different styles. TODO


## Street pasive actors
There will be extra furniture, just decoration on streets such as fire hydrants, drunk people, garbage bins, etc . They may be animated.
Locations could be included on a list and rendered when a whole street is rendered.


## Key concepts
- World: The map, viewed from above, stored as a 2D array of bytes.
- Street: Contains several **street sections** .Max street size is 9 street sections.
- Street section: It's a screen area: 320x128. Every section it's a World byte.
- Street area: Every single street sections contains 4 areas L, R, C & D. TBE


## Actor statuses
- First status (value 0) must alway be BAU status. (so the usual).
- If status hurting is N, status N+1 is obliterated by bazooka status.


## Tools.
- [Doxbox-x](https://github.com/joncampbell123/dosbox-x)
- [GIMP](https://www.gimp.org/)
- [Visual Studio Code](https://code.visualstudio.com/)
- [Open Watcom V2](https://github.com/open-watcom/open-watcom-v2)
- [Furnace](https://github.com/tildearrow/furnace)

