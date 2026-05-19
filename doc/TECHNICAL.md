# Technical Document

- [Technical Document](#technical-document)
  - [Target Platform](#target-platform)
  - [Build](#build)
  - [Compile-Time Options](#compile-time-options)
  - [Runtime Layout](#runtime-layout)
  - [Source Layout](#source-layout)
  - [Program Startup](#program-startup)
  - [Main Loop](#main-loop)
  - [Game State Machine](#game-state-machine)
  - [Input](#input)
  - [Video](#video)
  - [Map And Street Rendering](#map-and-street-rendering)
  - [Actor System](#actor-system)
  - [Combat And Collision](#combat-and-collision)
  - [Audio](#audio)
    - [OPL Music](#opl-music)
    - [Sound Blaster SFX](#sound-blaster-sfx)
  - [Assets](#assets)
  - [Testing](#testing)
  - [Known Technical Risks](#known-technical-risks)

## Target Platform

DOS Death Wish 3 is a 32-bit protected-mode MS-DOS game built with Open Watcom 2
and linked with DOS/4G. The normal development target is DOSBox-X.

The game uses:

- VGA mode 13h for 320x200 256-color graphics.
- A RAM framebuffer before copying to video memory.
- OPL2/OPL3 register writes for music playback.
- Sound Blaster DSP and 8-bit DMA for sound effects.
- A custom keyboard interrupt handler.

## Build

Builds must be run from `src`.

Before the first build in a shell session:

```sh
. ../../../set_env.sh
```

Then build:

```sh
./w.sh
```

The build uses:

- `wcc386` for compilation.
- `wcl386` for linking.
- DOS/4G as the protected-mode runtime.

The output executable is:

```text
src/ddw3.exe
```

## Compile-Time Options

Compile-time options live in `src/glmain.h`.

- `CHEAT_PROTA_NO_DAMAGE`: set to `1` to prevent Prota's injury level from
  increasing when he is hit or shot. The default value is `0`, which keeps normal
  damage behavior. Rebuild from `src` after changing it.

## Runtime Layout

The DOS runtime expects the current working directory to be `src`. Runtime assets
are loaded using DOS paths such as `bin\\opening.raw` and `bin\\MAP\\mmap.raw`.

Important runtime directories:

- `src/bin`: raw graphics, music, samples, palettes, and map binaries.
- `src/bin/MAP`: generated map data.
- `src/obj`: build object files.

## Source Layout

- `main.c`: process entry point, interrupt setup, frame loop, file loading.
- `glmain.c/.h`: global game status and high-level state machine.
- `gslgame.c/.h`: game substates, stage setup, actor update flow, HUD/minimap work.
- `actors.c/.h`: actor definitions, sprite tables, actor helpers, sorting.
- `logic/*.c`: actor-specific logic modules.
- `map.c/.h`: map loading, street rendering, minimap, persistent actor placement.
- `video.c/.h`: mode 13h, palette loading, framebuffer and sprite drawing.
- `sound.c/.h`: OPL music and Sound Blaster SFX.
- `collision.c/.h`: collision helpers.
- `text.c/.h`: text rendering and printer/dashboard text.

## Program Startup

Startup is handled in `main.c`.

The program:

1. Saves the previous keyboard interrupt vector.
2. Installs `my_keyboard_handler()` on interrupt `0x09`.
3. Seeds the random number generator.
4. Initializes global game status.
5. Resets the Sound Blaster DSP.
6. Loads SFX samples.
7. Clears the RAM framebuffer.
8. Enters the infinite frame loop.

The current code does not normally return to restore the old keyboard handler
because the game loop is infinite and exit paths call `exit()`. A cleaner
shutdown path should restore the interrupt vector before leaving the program.

## Main Loop

The frame loop in `main.c` performs the high-level frame work:

1. Clears the bottom framebuffer area.
2. Waits for vertical blank.
3. Copies the framebuffer to VGA memory when appropriate.
4. Advances OPL music playback if enabled.
5. Restores the current street background into the framebuffer.
6. Runs `gameLogicMain()`.
7. Increments the global `ticks` counter.

Most game behavior happens below `gameLogicMain()`.

## Game State Machine

The top-level state is `gameStatus`:

- `GAMESTATUS_INTRO`
- `GAMESTATUS_MENU`
- `GAMESTATUS_GAME`
- `GAMESTATUS_CREDIT_SCENE`
- `GAMESTATUS_EXIT`

The in-game state is refined by `gameSubStatus`, with substates such as game
initialization, start screen, main loop, end screen, end stage, and exit.

Important global state includes:

- `controllerStatus`
- `previousControllerStatus`
- `gameOverFlag`
- `gamePausedFlag`
- `protaActorIndex`
- `currentSelectedWeapon`
- `bossesKilledAtTheMoment`
- `innocentsKilled`

## Input

Keyboard input is handled by a custom interrupt `0x09` handler in `main.c`.

The handler reads scancodes from port `0x60`, acknowledges the keyboard
controller and PIC, and updates a keyboard state table. Extended scancode
prefixes (`0xE0`, `0xE1`) are ignored as prefixes so arrow-key movement does not
drop out for one frame.

`getControllerStatus()` in `glmain.c` keeps the old single-byte controller API
used by the gameplay code. It maps the current keyboard state to one active
control value such as:

- `SCAN_LEFT`
- `SCAN_RIGHT`
- `SCAN_UP`
- `SCAN_DOWN`
- `SCAN_SPACE`
- `SCAN_M`
- `SCAN_ENTER`

The gameplay logic currently assumes one main control value per frame. True
multi-button input would require changing actor control code to test independent
button bits instead of comparing `controllerStatus` to a single scancode.

## Video

Graphics use VGA mode 13h. The visible resolution is 320x200 with 256 colors.

The engine uses a RAM framebuffer, `frameBufferOnRam`, with extra horizontal
padding around the visible region. Rendering is composed in RAM and then copied
to VGA memory.

`video.c` owns:

- VGA mode switching.
- Palette loading.
- Buffer copies and rectangular blits.
- Sprite drawing.
- Transparent sprite drawing.

The background street is restored into the framebuffer each frame before actors
and UI elements are drawn.

## Map And Street Rendering

The map is generated from Tiled data. The runtime files are:

- `src/bin/MAP/mmap.raw`
- `src/bin/MAP/itemmap.raw`
- Street section graphics under `src/bin/MAP`

`mmap.raw` packs area type and door bits into a single byte. `itemmap.raw`
stores persistent items, furniture, and semibosses.

`map.c` handles:

- Loading map resources.
- Reading map cells.
- Discovering street length in the current viewing direction.
- Rendering indoor and outdoor street sections.
- Rendering visible doors.
- Placing persistent actors for the current street.
- Updating minimap layers.

The current world position is tracked through map coordinates and world-space
pixel coordinates. Street rendering depends on `lookAtDirection`.

## Actor System

Actors are stored in a fixed actor list. Each actor has:

- Type and sprite identity.
- Position and speed.
- Direction.
- Life.
- Status.
- Counters used by state machines.
- Callback functions for initialization and update.

Actor-specific behavior lives in `src/logic`. Examples:

- `protal.c`: player character.
- `ene0l.c`, `ene1l.c`, `ene2l.c`: enemy types.
- `polil.c`: cops.
- `doctorl.c`: doctors.
- `finalboss.c`: final boss.
- `protabullseye.c`: final boss player-target sequence.
- `iteml.c`, `chairl.c`, `tablel.c`: pickups and props.

Actors are sorted by street X coordinate each frame. The sorted order supports
visibility, collision, and target checks.

Random spawn pacing and police hostility are tracked by global game state:

- `bossesKilledAtTheMoment`: semiboss and final boss progress.
- `innocentsKilled`: innocent-kill pressure used for cop hostility.
- `peacefulSpawnTicks`: temporary peaceful spawn window after a semiboss kill.
- `copsTrustMessagePending` and `copsTrustMessageTicks`: deferred printer
  message after cops stop being hostile.

Spawn tuning constants live in `glmain.h`:

- `SEMIBOSS_PEACEFUL_SPAWN_TICKS`: roughly 30 seconds of peaceful spawning.
- `COPS_TRUST_MESSAGE_TICKS`: fallback delay for the cop trust message.
- `VISIBLE_RANDOM_SPAWN_LIMIT`: maximum visible random-spawn actors, excluding
  Prota.

Additional random spawn pacing constants live in `spawn.c`:

- `EMPTY_SCREEN_FORCE_SPAWN_TICKS`: forces activity after an empty street has
  stayed empty long enough.
- `DEFAULT_SPAWN_ROLL_LIMIT`: normal random spawn threshold, currently `2` out
  of a `rand() % 200` roll.
- `POLICE_RETALIATION_SPAWN_ROLL_LIMIT`: police retaliation threshold,
  currently `7` out of the same `rand() % 200` roll.
- `POLICE_RETALIATION_VISIBLE_SPAWN_LIMIT`: visible actor cap used while cops
  are hunting Prota, currently matching the normal cap.

Police retaliation mode is detected from
`hittableActorsByActor[COPS_KILL_PROTA_LOCATION] == ACTOR_PROTA_ID`. In that
mode `spawn.c` selects only cops, hookers, and old ladies, with cops favored by
the retaliation selector.

## Combat And Collision

Combat logic is mostly actor-specific. The engine distinguishes:

- Close-range hit checks.
- Long-range shooting checks.
- Actor-to-actor hit permissions.
- Armor and injury updates.
- Special boss and final boss rules.

`hittableActorsByActor` defines which actor types can affect others in common
combat paths.

Common line-of-fire target checks require the target actor to be visible through
`StatusFlags`. This prevents actors that have already been created for the
current street, such as persistent furniture or semibosses, from accepting
damage while off-screen.

The player can take damage through armor. Armor hits and injury are separate
concepts, allowing repeated hits to become more dangerous.

## Audio

Audio has two independent paths: OPL music and Sound Blaster SFX.

### OPL Music

Music is loaded from VGM files in `src/bin` and replayed by writing directly to
OPL ports:

- `0x388` for the primary OPL register/data pair.
- `0x38A` for the secondary OPL3 bank.

`playThatFunkyMusic()` advances the VGM stream each frame until enough VGM wait
time has been consumed for the current frame.

The implementation handles the VGM commands used by the current assets:

- OPL2 writes.
- OPL3 bank 0 writes.
- OPL3 bank 1 writes.
- Wait commands.
- End-of-data loop.

### Sound Blaster SFX

Sound effects are loaded as raw unsigned 8-bit PCM samples. Playback uses the
Sound Blaster DSP and 8-bit DMA channel 1.

Important ports and registers:

- DSP reset: `0x226`
- DSP read: `0x22A`
- DSP write: `0x22C`
- DSP status: `0x22E`
- DMA page register channel 1: `0x83`
- DMA address register channel 1: `0x02`
- DMA count register channel 1: `0x03`
- DMA mask register: `0x0A`
- DMA mode register: `0x0B`
- DMA flip-flop clear register: `0x0C`

Because the game is a DOS/4G protected-mode program, normal `malloc()` buffers
are not safe ISA DMA buffers. The SFX path therefore allocates a DOS memory block
through DPMI, copies the selected sample into that low-memory DMA buffer, and
programs DMA with the real physical address.

The SFX path also checks that the DMA transfer does not cross a 64 KiB boundary.
Playback uses single-cycle 8-bit DMA (`0xC0`) rather than auto-init DMA.

Current SFX limitations:

- One active SFX transfer at a time.
- No IRQ-driven completion handling.
- Starting a new SFX halts any previous 8-bit DMA transfer.
- SFX rate is currently fixed at 11025 Hz.

## Assets

Runtime assets are mostly raw binary files:

- `.raw`: sprites, background chunks, UI graphics, and PCM samples.
- `.bin`: palettes and some background data.
- `.vgm`: OPL music streams.

Source art and conversion scripts live mostly under `res` and `tools`.

The asset loader in `main.c` loads entire binary files into heap memory and
stores the last byte count in `bytes_read`.

## Testing

Normal testing should be done in DOSBox-X. From the development DOSBox root:

```sh
cd ~/GAMES/DOSBOX/DEVLINUX
./start_devenv.sh
```

The development emulator mounts this project as `C:` and enters `C:\src`.
Then run:

```bat
ddw3.exe
```

Plain DOSBox can be used for compatibility testing. The project assumes Sound
Blaster settings compatible with:

```ini
sbtype=sb16
sbbase=220
dma=1
hdma=5
```

## Known Technical Risks

- The keyboard handler should be restored on all clean exit paths.
- Gameplay input is still exposed as a single scancode-like value, not a proper
  button bitfield.
- Sound effects are not IRQ-driven.
- The OPL replay path only supports the subset of VGM commands used by current
  assets.
- There is no automated emulator test harness.
- Plain DOSBox and DOSBox-X may differ in timing and hardware emulation
  strictness.
- End-state transitions after final boss victory or player death need more
  robust handling.
