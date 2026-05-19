# Design Document

- [Design Document](#design-document)
  - [Purpose](#purpose)
  - [Game Overview](#game-overview)
  - [World And Navigation](#world-and-navigation)
  - [Map Data](#map-data)
    - [MainMap And Doors](#mainmap-and-doors)
    - [ItemsAndBosses](#itemsandbosses)
  - [Street Presentation](#street-presentation)
    - [Outdoors](#outdoors)
    - [Indoors](#indoors)
  - [Actors](#actors)
  - [Actor Spawn And Police Hostility](#actor-spawn-and-police-hostility)
  - [Core Game Flow](#core-game-flow)
  - [Combat And Collisions](#combat-and-collisions)
  - [Persistent World State](#persistent-world-state)
  - [Doctor Cleanup Logic](#doctor-cleanup-logic)
  - [Key Concepts](#key-concepts)
  - [Open Design Items](#open-design-items)
  - [Tools](#tools)

## Purpose

DOS Death Wish 3 is an MS-DOS remake inspired by Gremlin Graphics' 1987 game
*Death Wish 3*. The project is primarily a low-level DOS game development
exercise using C, Open Watcom 2, VGA mode 13h, Sound Blaster audio, and OPL
music playback.

The remake does not try to reproduce every detail of the original game. It keeps
the core idea: a violent pseudo-3D run-and-gun game with streets, interiors,
weapons, enemies, civilians, cops, and bosses.

<img src="PICS/loadscr.png" alt="Death Wish 3 loading screen" width="300">

## Game Overview

The player controls the protagonist, referred to in the code as `Prota`. The
world is presented as a pseudo-3D street view. The player can face north, east,
south, or west, and each map location can therefore be rendered from four
directions.

The main loop is built around:

- Exploring streets and interiors.
- Entering doors to move between connected map cells.
- Collecting weapons, ammunition, armor, health, and score items.
- Fighting enemies and cops.
- Killing semibosses.
- Unlocking and defeating the final boss.

Weapons and bosses are intended to be found inside buildings. Streets contain a
mix of active enemies, passive decoration, breakable furniture, civilians, and
cleanup actors such as doctors.

<img src="PICS/gameplay.png" alt="Street gameplay screenshot" width="500">

<img src="PICS/gameplay2.png" alt="Indoor gameplay screenshot" width="500">

## World And Navigation

The world is a top-down grid, but gameplay is shown as a side-on pseudo-3D
street. The protagonist has:

- A map location: `masterMapLocationX`, `masterMapLocationY`.
- A viewing direction: `lookAtDirection`.
- A world-space position: `protaWorldX`, `protaWorldY`.

When the player enters a door, the world position advances to the connected map
cell and the viewing direction turns around so the player faces back toward the
door they used.

Streets are rebuilt when the engine enters a new location or changes viewing
direction. The renderer discovers how many street sections are visible in the
current direction and composes the street from map and asset data.

## Map Data

The source map is edited with [Tiled](https://www.mapeditor.org/) and is stored
under `tools/mapeditor/map.tmx`. It uses three main layers:

- `MainMap`
- `Doors`
- `ItemsAndBosses`

<img src="PICS/map_tiled_all_layers.png" alt="All Tiled map layers" width="500">

### MainMap And Doors

`MainMap` and `Doors` are combined by the map conversion script into
`src/bin/MAP/mmap.raw`.

`MainMap` stores the visual/world type for each map cell. The current design has
outdoor streets plus three indoor area styles. Each style has four variants.

<img src="PICS/map_tiled_mainmap_layer.png" alt="MainMap layer" width="500">

`Doors` stores directional connections between cells. Each door byte represents
whether the cell has exits in the north, east, south, and west directions.

<img src="PICS/map_tiled_doors_layer.png" alt="Doors layer" width="500">

The generated `mmap.raw` byte packs two values:

- High nibble: area type and street/interior variant.
- Low nibble: door bits for north/east/south/west.

<img src="PICS/mmap_explanation.png" alt="Packed mmap byte layout" width="300">

### ItemsAndBosses

The `ItemsAndBosses` layer is converted into `src/bin/MAP/itemmap.raw`.
It describes persistent actors. These actors are not just temporary spawns:
their state is kept across the game.

Persistent actor categories:

- Collectable items:
  - Weapons and ammunition: bazooka, gun, machine gun, shotgun.
  - Health and protection: aid kit, bullet-proof vest.
  - Score and special items: purse and planned special pickups.
- Breakable furniture:
  - Chairs, TVs, tables, and similar props.
  - Once broken, they stay broken.
- Semibosses:
  - There are five semibosses.
  - Once a semiboss is killed, it remains dead.
  - When all semibosses are dead, the final boss becomes available.

<img src="PICS/map_tiled_itemsandbosses_layer.png" alt="Items and bosses layer" width="500">

Older reference image:

![Old map explanation](PICS/mapexpl.jpg)

## Street Presentation

Street rendering is handled mostly by `map.c`. The central function is
`getReadyStreet()`, which rebuilds the current street according to:

- Current map location.
- Current viewing direction.
- Street/interior type from `mmap.raw`.
- Doors visible from the current direction.
- Persistent actors visible on the current street.

### Outdoors

An outdoor street can span up to nine 320x128 street sections. Each section is
composed from smaller visual areas:

- Left: 96x128, open or closed.
- Center: 104x128, open or closed.
- Right: 96x128, open or closed.
- Down: 24x128, open or closed.

<img src="PICS/street_outdoors_sections.png" alt="Outdoor street sections" width="500">

### Indoors

Indoor areas are simpler. They currently have three visual styles and are built
from left, center, and right sections. The center is visually closed even when a
logical map connection exists above or below the current cell.

## Actors

The actor system drives every character, item, shot target, and interactive prop.
Important actor types:

- Prota: player character. Has weapons, armor, injury level, direction, movement,
  and shooting states.
- Gun enemy: shoots at Prota and other actors.
- Unarmed enemy: attacks at close range.
- Club enemy: attacks at close range.
- Cop: shoots enemies, and may shoot Prota if enough innocents/cops are killed.
- Doctor: removes dead bodies from streets.
- Hooker: non-combat actor.
- Old lady: civilian actor that can be hurt and may fight enemies.
- Semiboss: major target found indoors.
- Final boss: appears after the semiboss objective is complete.
- Furniture: breakable props such as tables and chairs.
- Items: pickups for weapons, ammunition, armor, health, and score.

![All sprites](PICS/allspr.png)

## Actor Spawn And Police Hostility

Random actor spawning is separate from persistent actors such as items,
furniture, semibosses, and the final boss. Persistent actors are still created
when their map or gameplay rules require them.

Normal random spawning can create one of these six actor types:

- Gun enemy.
- Unarmed enemy.
- Hooker.
- Old lady.
- Club enemy.
- Cop.

Before the first semiboss is killed, normal random spawning chooses uniformly
between those six types. Each type therefore has about a `1/6` chance whenever a
random actor spawn is allowed. After that, normal spawning becomes more hostile
as semiboss progress increases: enemies become more likely, while cops, hookers,
and old ladies share the remaining peaceful actor chance.

Random spawning has a visible actor cap. If 10 actors are already visible
without counting Prota, no new random actor is spawned. In demo mode, where the
main visible demo actor is not `ACTOR_PROTA_ID`, the practical cap is still 10
visible non-Prota actors. This cap does not block persistent actors, items,
semibosses, the final boss, or doctors.

When a semiboss is killed, the game enters a peaceful spawn window for roughly
30 seconds. During this window, random spawning is limited to:

- Cop.
- Hooker.
- Old lady.

These three peaceful-window types are selected uniformly, so each has about a
`1/3` chance during the window.

Killing any semiboss also resets the innocent-kill pressure:

- The innocent kill counter is reset.
- Cops stop being able to hurt Prota, even if they had become hostile.
- If cops were hostile before the semiboss died, the printer later reports:
  `COPS TRUST ON   YOU    AGAIN`.

The trust message is delayed until the first cop spawns after the reset. If no
cop appears soon enough, the message is shown after roughly 10 seconds.

If the player kills too many innocents, cops become able to hurt Prota. In this
state the random spawner enters police retaliation mode:

- Spawn attempts become more frequent: the random roll threshold rises from
  `2/200` to `7/200`.
- The same visible actor cap of 10 non-Prota actors still applies.
- Random spawning is limited to cops, hookers, and old ladies.
- Cops are favored: the direct cop chance is 40%, and the fallback peaceful
  selector can also choose a cop, making cops about 60% of retaliation spawns.

Doctors are not part of normal random spawn balancing. Their creation is driven
by dead-body cleanup logic and continues independently of semiboss peaceful
windows, cop hostility, and the visible actor cap for random spawns.

## Core Game Flow

The intended progression is:

1. Start from the presentation/start screen.
2. Explore the world through streets and interiors.
3. Collect weapons, ammunition, and protection.
4. Kill the five semibosses.
5. Unlock the final boss location.
6. Defeat the final boss to win.

The player loses when Prota's injury level reaches its maximum. Armor can absorb
some damage, but repeated hits through damaged armor areas cause higher injury.

## Combat And Collisions

Combat is split into two broad categories:

- Short-range attacks:
  - Unarmed enemies hitting actors.
  - Club enemies hitting actors.
  - Old lady attacks.
- Long-range attacks:
  - Prota shooting enemies, cops, civilians, furniture, and bosses.
  - Gun enemies shooting Prota and other actors.
  - Cops shooting enemies or Prota.
  - Final boss attacks.

The engine sorts visible actors by their street X coordinate. This gives each
actor a local ordering and makes it cheaper to find nearby targets to the left
or right. The same ordering supports close-range hit checks and line-of-fire
style checks.

Line-of-fire target selection ignores actors that are not currently visible.
This applies even when the actor already exists in the actor table. Persistent
objects such as furniture and semibosses therefore cannot be shot, broken, or
advanced through damage states while they are off-screen.

## Persistent World State

Some world data persists after leaving a street:

- Collected items disappear permanently.
- Broken furniture stays broken.
- Killed semibosses stay dead.
- Final boss availability depends on semiboss progress.

This gives the world a memory of player actions instead of regenerating every
room from scratch.

Persistence tracks existence and state, not vulnerability. A persistent item,
piece of furniture, or semiboss may already exist in the actor table for the
current street, but it can only be affected by line-of-fire combat once it is
visible.

## Doctor Cleanup Logic

Dead bodies can be selected for removal by doctors. The engine uses
`potentiallyCatchable` to point to a dead actor that may be collected. A value of
`255` means no actor is currently selected.

Each actor also has a `CaughtByDoctor` field. This prevents several doctors from
choosing the same dead body and lets the cleanup logic know whether a body is
already reserved or being carried away.

## Key Concepts

- World: the top-down map stored as a 2D array of bytes.
- Street: the currently visible run of connected street sections.
- Street section: a 320x128 screen-sized map segment.
- Street area: a subregion used to compose a street section.
- Actor: any active or persistent game entity.
- Prota: the player character.
- Semiboss: one of the five required bosses.
- Final boss: the last objective unlocked after semiboss completion.

## Open Design Items

These are design topics that still need a final decision or fuller documentation:

- Exact window behavior and whether windows are interactive.
- Complete dashboard/HUD specification.
- Final boss rules and victory presentation.
- Full list and effects of special items.
- Further cop hostility and spawn-rate balancing.
- Finished civilian rules and score penalties.
- More precise collision rules for every weapon and actor type.
- End-state handling after Prota dies or wins.

## Tools

- [DOSBox-X](https://github.com/joncampbell123/dosbox-x)
- [GIMP](https://www.gimp.org/)
- [Visual Studio Code](https://code.visualstudio.com/)
- [Open Watcom V2](https://github.com/open-watcom/open-watcom-v2)
- [Furnace](https://github.com/tildearrow/furnace)
