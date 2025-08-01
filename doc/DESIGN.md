# Design document

- [Design document](#design-document)
  - [Foreword](#foreword)
  - [General description](#general-description)
  - [Map \& location explanation](#map--location-explanation)
    - [MainMap \& Doors layers](#mainmap--doors-layers)
      - [Street rendering](#street-rendering)
      - [Doors](#doors)
    - [ItemsAndBosses layer](#itemsandbosses-layer)
  - [Characters(Actors)](#charactersactors)
    - [Doctors pick up logic](#doctors-pick-up-logic)
  - [Game objectives. Ways to finish.](#game-objectives-ways-to-finish)
  - [Action and collisions](#action-and-collisions)
  - [Street structure](#street-structure)
    - [Outdoors](#outdoors)
    - [Indoors](#indoors)
  - [Street pasive actors](#street-pasive-actors)
  - [Key concepts](#key-concepts)
  - [Actor statuses](#actor-statuses)
  - [Tools.](#tools)


## Foreword
This design document outlines the MSDOS remake of the 1987 Gremlin Graphics game "Death Wish 3".
The project aims to provide experience in developing for the obsolete MSDOS operating system, using C and Assembly (ASM) with Open Watcom V2.

<img src="PICS/loadscr.png" alt="Death Wish 3" width="300">

## General description
There is no need to follow every detail of the original game, but it's good to keep the original idea. A proper run-and-gun with great adult-oriented elements such as killing people, prostitution, exploding people and so on.
The game follows the same pseudo 3d map effect, where the main character, the player, is facing N, W, S or E. So every single place on the map has 4 different views.
There are doors to enter the buildings.
Weapons & bosses are always inside buildings.
TBE (we need to explain how street map, buildings map, doors & street furniture are stored)
Windows. TBD
Dashboard. TBD

## Map & location explanation
Game map is created with [Tiled](https://www.mapeditor.org/) and should look like this

<img src="PICS/map_tiled_all_layers.png" alt="Map all layers" width="500">

Map is located at tools/mapeditor/map.tmx and it's made of 3 layers
- MainMap
- Doors
- ItemsAndBosses

### MainMap & Doors layers
MainMap and Doors layers are combined to generate the output binary file src/bin/MAP/mmap.raw with tools/mapeditor/processMapCsvs.py script.
MainMap has 16 tiles, color indicates if the area is street (outdoors) or 3 other indoors areas (red, green & blue). Each color has 4 tiles, so there are 4 different street portions for each street color.

<img src="PICS/map_tiled_mainmap_layer.png" alt="Map mmap layer" width="500">

Doors layer also contains 16 door connections, intended for connecting streets (indoors and oudoors) areas one another. 

<img src="PICS/map_tiled_doors_layer.png" alt="Map doors layer" width="500">

Since we've got two 4 bits numbers we combine them on a single byte. Most significative nibble contains the 4 upper bits for street portion color and number, lower nibble contains doors set N/E/S/W.

<img src="PICS/mmap_explanation.png" alt="mmap byte explanation" width="300">

#### Street rendering
Street rendering code is at map.c file. getReadyStreet() function must be called everytime engine needs to rebuild a street. Based on lookAtDirection value renders N,E,W or S, discovering how many street sections and rendering one by one, and drawing the right area for every single section. 
Doors and spawing permanent actors are taken into account.

#### Doors
Doors are taken from the map dependending on the LookingAt prota status (N/E/S/W). Are always painted on the center of the street section (indoors/outdoors). When Prota goes thru a door, it advances 320 pixels R, L, U or D depending on the point of view and turns 180 degrees its LookingAt value.

### ItemsAndBosses layer
Data generation for this layer is stored at src/bin/MAP/itemmap.raw . All these actors are persistent actors, so when they are not visible they are still taken into account by the game engine. Be aware their life cycle starts begins when a new street is generated (map.c getReadyStreet() function). 

We've got 3 different types of persistent actors:
- Collectable items. They disappear from game once they are collected: 
  - bazooka, gun, machinegun, shotgun: increases ammuniton
  - aidkit: restores health
  - purse: increases score
  - bullet-proof vest: restores armor
  - plunger: inmunity??? TODO
- Furniture (chair, tv and table). They are breakable when prota shoots at them. They are keeping their status during all the game (if prota breaks them, they keep broken forever)
- Semibosses: There are 5 and they keep their state. Once one of those is killed, a broken table will always come up instead of a semiboss. If all semibosses are killed, the final boss will be available on the map.

<img src="PICS/map_tiled_itemsandbosses_layer.png" alt="Map explanation" width="500">


Old map explanation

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

### Doctors pick up logic
Every engine loop randomly calculates which of the current dead bodies could be taken for a potential doctor to be picked up (potentiallyCatchable). If this variable is 255 means no actor was selected yet. Pickup logic is at potentiallyCatchableActorLogic() function.
Be aware every actor has a CaughtByDoctor field which indicates if it's selected or taken by a doctor, so it cannot be taken again.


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

Engine uses quickshort library code at << stdlib.h >>


## Street structure
### Outdoors
Every street is max 320x9 wide, 128 height. Each 320x128 is a street section.
Every street section is composed by 4 blocks (4 street areas)
Street outdoors areas:
- Left 96x128 , open or close
- Center 104x128, open or close
- Right 96x128 , open or close
- Down  24x128 , open or close
  

<img src="PICS/street_outdoors_sections.png" alt="Outdoors street sections" width="500">
    
### Indoors
These areas are simplier and there are 3 styles (see map explanation). Each area is built of 3 sections, left center and right. There is now Down section because it's always visually closed (but it could be open and accessible a indoors section below according the main map)
- Left
- Center. It's always visually closed, even if an above area is accessible according main map.
- Right



## Street pasive actors
There are extra furniture, just decoration on streets such as fire hydrants, drunk people, garbage bins, etc . They may be animated.
Locations could be included on a list and rendered when a whole street is rendered.
We've got at the moment chairs, desks and TVs.

## Key concepts
- World: The map, viewed from above, stored as a 2D array of bytes.
- Street: Contains several **street sections** .Max street size is 9 street sections.
- Street section: It's a screen area: 320x128. Every section it's a World byte.
- Street area: Every single street sections contains 4 areas L, R, C & D oudoors and L, R, C indoor.


## Actor statuses
- First status (value 0) must alway be BAU status. (so the usual).
- If status hurting is N, status N+1 is obliterated by bazooka status.


## Tools.
- [Doxbox-x](https://github.com/joncampbell123/dosbox-x)
- [GIMP](https://www.gimp.org/)
- [Visual Studio Code](https://code.visualstudio.com/)
- [Open Watcom V2](https://github.com/open-watcom/open-watcom-v2)
- [Furnace](https://github.com/tildearrow/furnace)

