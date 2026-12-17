# OpenJK VR

**Star Wars Jedi Knight: Jedi Academy multiplayer in a PC VR headset**, with a
lightsaber you really swing. Built on [OpenJK](https://github.com/JACoders/OpenJK).

> [!WARNING]
> **An early alpha whose code hasn't been reviewed by a person.** OpenJK VR
> was written with an AI assistant (Claude) and tested as it was built, but
> nobody has checked its code by hand or audited it for security, and it
> changes a game engine that talks to other computers over the internet.
> Be careful with both the game and the server:
>
> - Join servers you trust, and host games only for people you trust.
> - Use a roleplay password you don't use anywhere else.
> - Run a server as an ordinary user (never root or Administrator), on a
>   machine or VPS with nothing sensitive on it, with only its game port open
>   and a long, random rcon password. Back up its roleplay accounts.
>
> It comes with no warranty of any kind (see the [licence](#licence)).

## New since 0.1.9

- **Second sabers on some custom models:** on a player model whose hand
  holds its saber on the hand itself, not on the bone the game hangs held
  things on, your saber in that hand - a second saber in your left - stayed
  where the model put it, a little off your fist, and sliding your hand
  along its hilt did nothing you could see. It now sits in your fist and
  slides like the other one.

## New since 0.1.8

- **Ride a swoop from its seat:** get on a swoop and you sit on it, where its
  rider sits, instead of watching from behind. Take hold of its bars and turn
  them like a bike's to steer - your head only looks around - with the right
  trigger to go, the left to brake and A to boost. The horizon stays level as
  it banks, its bumps reach you as a gentle rise and fall, and you feel its
  hum and its landings in your hands. Servers running this build steer it by
  your hands (`g_vrRide 0` turns it off); players without VR ride as ever.
- **...and a tauntaun from its saddle:** hold its reins, pull one toward you to
  turn, flick them to walk on and again to run, pull both back to slow down
  and hold them to back up. You feel its footfalls in your hands.
- **Fight from the seat:** one hand steers, the other holds your saber or your
  gun - you swing the saber as you will, cutting as on foot, and a gun fires
  where your hand points it. Your body sits there as the game sits its
  rider, its arms on your hands, and players without VR see your saber arm
  where it is too, on servers running this build.
- **Stream cameras:** to record or stream, the game's window on your PC can
  show a camera instead of what you see, while your headset shows what it
  always does. A handheld camera, as in VRChat: take hold of it, put it
  where you like and let go - it stays there, or comes with you, and can
  turn to keep you in its picture, its screen showing what it sees. Or a
  body cam that rides with you for the action: over your shoulder, behind
  you, on your chest or out in front looking back at you, steadied so it
  doesn't shake with your head, swinging round after you as you turn and
  kept out of walls. Both see you as others do - your whole character, with
  none of what's only for your eyes - and you'll find them on the wheel's
  Camera ring. Capture the game's window to record it (OBS: Window Capture).
  On a heavy map it's drawn less often while your headset's frames come
  late, so it doesn't hold them up.
- **Realistic sabers, if a server wants them:** its owner can make blades
  solid to each other, always (the Roleplay menu's Server page, "Saber
  physics: Realistic", or `realisticsabers on`; off as it comes). Then no
  blow breaks a guard, however heavy and fast; your blade never slips past
  another but rests on it, with a hard knock in your hand where it would
  have slipped; and other VR players' blades rest on yours as you see them.
  A blow is blocked if the blades met as either player saw them, so a cut
  between two VR players waits for the other's moves of that moment (a
  quarter of a second at most).
- **Arms that twist about far less:** your character's elbows and forearms
  are now worked out from the way your hand really lies round the
  controller (`cg_vrHandYaw`, 25 degrees), so they don't twist round and
  swing about the way they did to make up for it.

## New since 0.1.7

- **Hits land when you see them, online too:** your saber's cuts and clashes
  show and sound the moment your blade meets them, as the server will have
  them, instead of a fifth of a second later from a distant server. And your
  game now follows the server's rules for what stops a blow - a bot mid
  attack blocks one stronger; a blade resting on another, or bouncing back
  from a clash, cuts nobody - so far fewer of the hits you feel go uncounted.
  NPCs are judged where you saw them too, as bots and players already were
  (lag compensation, on the server: nothing changes for players without VR).

## New since 0.1.6

- **Climb any wall or ledge:** squeeze the grip with an empty hand near a
  wall, a ledge or anything else solid - within about 20 cm, high or low, in
  front of you or out to your side; a light tick in your hand says it's close
  enough - and your hands move you. Pull down to go up, push away to go back,
  move sideways to shimmy, and climb hand over hand. Let go while you're
  moving and you fling yourself on, further with Force Jump. Anyone can, Force
  or not, on the ground or off it (servers can turn it off: `g_vrClimb 0`).
- **Drive an AT-ST from its cockpit:** get into an AT-ST and you sit in its
  head, looking out of its viewport, in a cockpit made for this mod. Take hold
  of the yoke in front of you and push it to walk, pull it back to back up,
  twist it to turn (or drive with the sticks); its guns aim where you look,
  and its stride's sway is smoothed to a gentle rise and fall. Its six
  screens show what's going on: its armour and legs, its guns' heat and
  rockets, the ground going by under its feet, who's before its guns, chat
  and the voices you hear, and its heading and speed. Only in VR:
  players on a monitor drive AT-STs as the game has them (servers can turn
  the cockpit off: `g_vrWalker 0`).
- **Fingers joint by joint:** with Valve Index controllers or the Steam
  Frame's, your character's fingers follow each of yours as it bends - one
  finger lifted off the grip, a loose claw, a slow fist - not only what the
  trigger and the grip say.
- **Grip by Gaze:** with a headset that tracks your eyes (the Steam Frame),
  your Force Grip catches whoever you look at, your hand held out their way.
  Turn it off under VR Force.
- **Fewer knockdowns:** a heavy saber blow knocks someone off their feet only
  well past full speed (about 11 m/s with a red blade, both hands on it a
  little less), and not again until they've been back up for 5 seconds
  (servers can set how fast: `g_vrSaberKnockdown`).
- **The HUD on your wrist** is drawn into what you see now, not handed to the
  headset as a panel of its own, which some headsets' software mixed up with
  the menu screen (a Steam Frame showed the last menu you'd had open on your
  wrist instead). The desktop window shows it too.
- **Logs where you can find them:** `games.log` and `vrdebug.log` are in the
  `logs` folder inside `OpenJK-VR`, next to the launchers (the server's in
  `logs\Server`), so each copy of the game keeps its own.
- **Also new:** a companion dressed as another character speaks with that
  character's voice; a saber taken up in your left hand sits in it as your
  right hand would hold it; and a hilt drawn from its holster comes out
  reversed only when your fist is clearly turned that way.

## New since 0.1.5

- **Throw your saber:** let go of it lit in the middle of a swing and it flies
  off spinning where you're looking (if you swung roughly that way; else the
  way your hand went), as fast as your swing was at its fastest, cutting
  whoever it passes, out as far as your Saber Throw lets it, then curves back
  like a boomerang into the hand it left. Squeeze that hand to call it back
  early. A blade that meets a thrown saber - swung into it or held in its
  way - knocks it out of the air (servers can turn throwing off:
  `g_vrSaberThrow 0`).
- **Drop your saber, pick it up, call it:** holding the grip (Saber Grip:
  Hold), let go of your saber anywhere but at your side and it drops, switched
  off, and lies where it lands for everyone to see. Pick it up with your hand,
  or point an empty hand at it and squeeze to call it: it flies back and
  lands in your hand. Left alone, it's back on your belt after 20 seconds
  (servers can turn it off: `g_vrSaberDrop 0`).
- **The Force with two sabers:** a saber in your Force hand no longer stops
  your Force gestures. With Saber Grip on Toggle, use the Force grip as
  usual; on Hold (the grip holds the saber), hold X and gesture instead.
- **Slide your hand along the hilt:** where blades are real, hold a saber's
  trigger and your grip loosens: move your hand along the blade and it slides
  along the hilt, from the pommel to just short of the emitter, a tick at
  either end; let go of the trigger to grip it there. A quick tap still
  switches the saber on and off. Each hand slides on its own saber, and a
  second hand slides along a two-handed hilt (`cg_vrSaberSlide 0` turns it
  off).
- **Hang on to walls:** in mid-air, squeeze the grip with an empty hand on a
  wall and you hang there until you let go; press jump to push off. Anyone
  can, Force or not (servers can turn it off: `g_vrWallGrip 0`).
- **Rolls and crouch jumps:** in a roll your view goes down with your body,
  so your arms no longer stretch down to reach it; crouched in mid-air, your
  body crouches too, its head where your eyes are.
- **Wars are the NPCs' fight:** each side's NPCs go after the other sides'
  first, and take on a player only up close or once that player has hurt
  them, so you can stand by and watch, or step in.
- **The console in the headset:** Console on the wheel (hold Y, down and to
  the left) opens it in a game, with the headset's keyboard to type in it;
  either stick scrolls it, Close or B shuts it.
- **Also new:** down in roleplay, either trigger gives up, whatever's in your
  hands; and a staff held in both hands no longer slips along its length as
  you swing it.

## New since 0.1.4

- **NPC invasions and faction wars:** admins send waves of NPCs at the
  players from the Admin page - Reborn, Stormtroopers, Rebels, Jedi or any
  NPC type, several kinds at once, mixed in every wave or so many of each -
  or set two or three factions' NPCs on each other where they stand, until
  the last side standing wins.
- **Shots from your gun's barrel:** on a server running this build your shots
  leave the gun's muzzle, so you can shoot round a corner with only your arm
  out.
- **Heavier sabers:** every blade is a fifth heavier, and two hands on it turn
  it 15% faster.
- **Companions and NPC packs:** a companion in a custom look reaches players
  without its model as its NPC type, so it can't crash their game, and the
  server reads every NPC file in the NPC packs it has.
- **Players without VR see your saber where you hold it:** on a server
  running this build, your character holds the saber in its fist where your
  hand holds it, its arm reaching it, instead of in the game's saber stance.
- **Both hands on a gun:** take hold of a rifle's barrel with your other hand
  and both hands aim it; a pistol is steadied by your other hand under it.
- **The HUD on your wrist:** your health, armor, Force and ammo on the back of
  your Force hand's wrist, like a watch, fading in as you turn it to your face
  (Setup > Controls > VR View: HUD, On Wrist).
- **Force motions:** hold your hand still at your chest, face, belly, temple
  or over your head for Heal, Protect, Absorb, Seeing or Team Heal; pull its
  trigger on your chest for Rage or over your head for Team Energize; wave it
  across your face or chest for Mind Trick; swing it back past your hip for
  Speed.
- **Roleplay characters keep their own Force:** each character keeps its own
  Force powers, so switching from your Jedi to your Sith switches them too.
  Servers can allow Grey Jedi, with powers from both sides, and admins can
  make Force Masters, with every power at level 3.
- **Also new:** the Force in your hand (Push, Pull, Lightning and a Grip that
  moves whoever it holds with your hand), blaster bolts deflected by the real
  blade, level 1 Push and Pull that land on whoever's nearest where you aim,
  and comfort settings to play seated, set your height, crouch for real, dim
  the view as you snap turn and darken its edges as you move.

## Features

- **Real lightsaber combat:** your blade cuts, blocks and clashes where you
  actually swing it, harder the faster you swing, and deflects blaster bolts
  where it meets them - its angle aims them, and Saber Defense 3 bends them
  back onto the shooter. Blades are solid: yours rests on another blade and
  slides along it instead of passing through, and a server can make them
  wholly solid, so that no blow breaks a guard (realistic sabers). Saber
  styles become the blade's weight (light, medium, heavy), and a heavy blade
  lags behind a fast swing.
  Hold a saber in either hand, anywhere along the hilt (slide your hand along
  it), the usual way or reversed; pass it from hand to hand or grip it with
  both. Let go of it mid-swing to throw it - it boomerangs back to your hand,
  unless a blade knocks it out of the air - or drop it, and pick it up or
  call it back to your hand. The controllers rumble with every hit.
- **The Force in your hand:** hold the Force grip and your empty hand reaches
  out with the Force (a hand holding a second saber too: hold X if its grip
  holds the saber) - thrust it out to Push, reach and yank it back to Pull,
  point and hold it still to Grip, pull its trigger for Lightning (palm up:
  Drain), wave it for Mind Trick, swing it back past your hip for Speed, or
  hold it still on your body for Heal, Protect, Absorb, Seeing, Rage and the
  team powers - and squeeze quickly for any other power, picked on the
  wheel's new Force ring. On a server running this build each power comes from your hand
  and goes where it points - or where your hand is as you see it: put it over
  them - (or the way you thrust), snapping onto someone within 10 degrees
  (Grip: 15, and reaching a quarter further), whoever your Grip's aimed at
  glowing, and the controller thumps, tugs, strains and crackles with it.
  Whoever your Grip holds moves with your hand - swing them round, lift them,
  draw them in or push them away (level 3; level 2 lifts and lowers), and
  fling them as you let go to throw them. With a headset that tracks your eyes,
  your Grip catches whoever you look at. Or push and pull with an open hand,
  or turn the gestures off, under VR Force in Setup > Controls.
- **Saber colours:** any RGB colour for each of your sabers, and a black core
  inside the coloured glow, picked on the RGB Colors page (Profile >
  Lightsaber, or Setup > VR) with sliders or a hex code while a preview shows
  the blade. Everyone on a server running this build sees them; elsewhere
  others see the stock colour nearest yours.
- **Holsters:** your weapons hang on your body, at your hips and over your
  shoulders, and you take them out and put them away with your hands. As it
  comes, a saber stays in your hand only while you hold the grip, and holding
  the trigger as you draw lights it as it comes out. Carry two sabers, and see
  everyone's hilts on their belts.
- **Your body in VR:** you see your character's body under you. Its arms,
  elbows and shoulders follow your controllers naturally, and its fingers
  follow yours on the controllers (joint by joint on Valve Index and Steam
  Frame controllers), so you can point, give a thumbs up or make a fist.
  Standing still, it leans, bows, turns and crouches the way you do, its feet
  planted. It works with any player model on the standard skeleton, custom
  models included.
- **Climbing:** grab any wall or ledge with an empty hand and climb it hand
  over hand, your hands moving you; let go on the move to fling yourself on,
  or press jump to push off.
- **Multiplayer that shows it:** other players see you as you really move
  (head, body, arms, fingers and saber), and lag compensation judges blades as
  each player saw them. On a server running this build, players without VR
  see your saber in your fist where you hold it, your arm reaching it.
- **Roleplay:** servers can switch on a roleplay mode at any time. Players log
  in to an account and play characters of their own (a name, a faction, a
  description and a bio) that everyone sees, with talk that reaches only those
  nearby, speech bubbles, `/me` and out-of-character chat, and character cards
  you see by looking at someone. Passwords never leave the player's PC. In a
  fight, running out of health puts a character down instead of killing them,
  until someone of their faction helps them up or they give up, and NPCs take
  sides by the players' factions. Characters keep companions of their own (up
  to six, two out at a time, as it comes) that follow them, fight for them,
  get them back up and take orders from the wheel. Each character keeps its
  own Force powers, and servers can allow Grey Jedi (powers from both sides)
  and Force Masters (every power at level 3, made by admins). Server owners can make
  trusted accounts admins, who get every cheat (and a menu page to spawn any
  NPC or vehicle on the side they pick, send waves of NPCs at the players or
  start a war between factions' NPCs) without cheats being turned on for
  everyone. Only the
  server's console or rcon can make an admin, and logging in works with
  roleplay switched off.
- **A wheel and a keyboard in the headset:** hold Y for a wheel to talk, take
  a pose (sit, sit cross-legged, kneel or lie down, with your view at your
  character's eyes and your head and arms still tracked), reach roleplay or
  open the console in the headset; a keyboard comes up whenever something
  takes typing.
  Players without VR get the wheel on a key.
- **Menus in the headset:** point at them with a controller and pull the
  trigger to click (the other trigger right-clicks). Setup has a VR page for
  playing left-handed, finger tracking, Body Bends, how heavy sabers feel,
  controller rumble and the holsters.
- **Comfort settings:** Setup > Controls has VR Movement and VR View (and VR
  Force). Turn in snaps (15 to 90 degrees, 45 as it comes) or smoothly at your own speed,
  dip the view to dark as you snap turn, darken the edges of your view while
  the game moves you (a comfort vignette, Low to High: the stick, smooth
  turning, jumps and falls), move where you look or where your hand points,
  swap the sticks, set the sticks' deadzone, play seated with your character
  standing, set your height and crouch for real, and recentre. Choose whether
  your view follows your head, the world's scale, how far away and how big
  the HUD and the menu screen are (or wear the HUD's status on your wrist,
  like a watch), how guns aim and tilt in your hand, and the headset's
  resolution.
- **Duels with a salute:** challenge someone to a private duel by saluting
  them with your lit saber; they accept by saluting back. Any number of duels
  can go on at once, each pair on its own, and bots accept challenges too.
- **Proximity voice chat:** talk to the players near you and hear them from
  where they stand.
- **Guns in your hand:** aim with your hand (the left one if you play
  left-handed), with a 3D aim dot, or take hold of a rifle's barrel with your
  other hand and aim it with both. On a server running this build your shots
  leave the barrel, so you can shoot round a corner.
- **An AT-ST's cockpit:** drive an AT-ST from inside its head, with a yoke you
  hold in both hands, its guns aiming where you look and its screens live.
- **Swoops and tauntauns from the seat:** steer a swoop by its bars and a
  tauntaun by its reins while you look around, and fight from the seat with
  your saber or your gun in your other hand.
- **Stream cameras:** a handheld camera you place, as in VRChat, or a body
  cam that rides with you, shown in the game's window on your PC for
  recording or streaming while your headset shows your own view.
- **Dedicated server** for Windows and Linux, so you can run your own.
- **Plays on a monitor too:** without a headset you get a borderless window,
  every resolution your monitor has (widescreen and ultrawide included) or a
  custom one, and a HUD, menus and field of view made for widescreen. With
  more than one monitor it opens where it was last time, and it fits the
  monitor you move it to, whatever its Windows scaling.

VR players and players without VR can share a server. On ordinary servers the
VR client still works, with the game's usual animated saber combat.

## Requirements

- Jedi Academy (for example from [Steam](https://store.steampowered.com/app/6020/)
  or [GOG](https://www.gog.com/game/star_wars_jedi_knight_jedi_academy)). The
  game's own files are not included here.
- Windows 10 or 11 (64-bit) and a PC VR headset with an OpenXR runtime:
  SteamVR, Meta Quest Link / Air Link, or Virtual Desktop. Windows Mixed
  Reality headsets need SteamVR.

## Install

1. Download `OpenJK-VR.zip` from [Releases](../../releases).
2. Extract it into Jedi Academy's `GameData` folder, so you end up with
   `GameData/OpenJK-VR/`. The original game files are not touched; to
   uninstall, delete that folder.
3. Start your headset's PC software, then run **`Launch OpenJK VR.bat`**.

Controls, settings and everything else are in
[`vr/README-VR.txt`](vr/README-VR.txt), which is also in the download.

## Update

1. Close the game, and the server if you run one.
2. If you've changed `OpenJK-VR/base/server.cfg` or one of the `.bat`
   launchers, copy them somewhere safe: the download has its own.
3. Download the new `OpenJK-VR.zip` from [Releases](../../releases) and
   extract it into `GameData` as before, replacing the files already there.
4. Put back the `server.cfg` and launchers you saved.

Your settings and downloads (`Documents\My Games\OpenJK-VR`), the server's
roleplay accounts (`Documents\My Games\OpenJK-VR-Server\base\rp`) and the
logs (the `logs` folder in `OpenJK-VR`) aren't in the download, so updating
leaves them as they are. Players need the same version as the server, so
update both; the version shows in the bottom corner of the console (Console
on the wheel). On Linux, extract the new `OpenJK-VR-Server-linux.tar.gz` over
the old one the same way, keeping your `server.cfg`.

## Run a server

- **Windows:** run `Launch OpenJK VR Server.bat` from the same folder.
- **Linux (x86_64, glibc 2.34+, e.g. Ubuntu 22.04 or newer):** download
  `OpenJK-VR-Server-linux.tar.gz` from [Releases](../../releases) and add your
  own `assets0.pk3` to `assets3.pk3`.

See [`vr/server/README-SERVER.txt`](vr/server/README-SERVER.txt) for ports,
settings and commands. Players need the same OpenJK VR version as the server.

## Build

- **Windows client and server**, cross-compiled from Linux with
  [llvm-mingw](https://github.com/mstorsjo/llvm-mingw):
  `LLVM_MINGW=/opt/llvm-mingw vr/build-win64.sh`
- **Linux server:** `vr/build-linux-server.sh`

The VR code lives in the engine (`codemp/client/cl_vr.cpp`, voice chat in
`cl_voice.cpp`), the renderer (`codemp/rd-vanilla`), the client game
(`codemp/cgame/cg_vrbody.c`: body, arms, fingers, bending, solid blades and haptics;
`cg_vrholster.c`: holsters) and the server game (`codemp/game/g_vrsaber.c`: saber
combat; `g_vrrp.c`: roleplay; `g_vrdown.c`: down, not dead; `g_vrcomp.c`:
companions). The "HOW IT WORKS" section of
`vr/README-VR.txt` has the details.

## Credits

OpenJK VR was made by Haloexe, developed with Claude (Anthropic). It stands
on the work of many others:

- **[OpenJK](https://github.com/JACoders/OpenJK)** by the JACoders and every
  OpenJK contributor: the engine and game code this is built on (GPLv2).
  OpenJK's own readme is in [`README-OpenJK.md`](README-OpenJK.md).
- **Raven Software**, who made Jedi Academy and released its source code under
  the GPLv2, and **id Software**, whose id Tech 3 (Quake III Arena) engine it
  grew from.
- **[Team Beef](https://www.patreon.com/teambeef)** (DrBeef, Baggyg and
  Bummser) for **[JKXR](https://github.com/Team-Beef-Studios/JKXR)**, their VR
  port of Jedi Outcast and Jedi Academy (GPLv2; lead programmer DrBeef,
  additional development by MuadDib and BaggyG). OpenJK VR's OpenXR session,
  swapchain and frame handling started from JKXR's `TBXR_Common.cpp`, and its
  floating screen for menus, the console and loading follows JKXR's
  `VR_UseScreenLayer`. JKXR showed what Jedi Knight can be in VR, with a
  motion-controlled lightsaber, guns in your hands and the game's menus in a
  headset, and this multiplayer version follows its lead. Please support their
  work.
- **The Khronos Group** for the OpenXR SDK: its headers and loader are
  "Apache-2.0 OR MIT", used here under MIT
  ([`lib/openxr/LICENSE-MIT`](lib/openxr/LICENSE-MIT)). The loader includes
  **JsonCpp** by Baptiste Lepilleur and the JsonCpp Authors.
- **[Opus](https://opus-codec.org)** by Xiph.Org, Skype, Jean-Marc Valin,
  Timothy B. Terriberry, Koen Vos and the other Opus authors, for voice chat
  (BSD, [`lib/opus/COPYING`](lib/opus/COPYING)).
- The libraries that come with OpenJK: **SDL2** (Sam Lantinga and the SDL
  contributors), **zlib** (Jean-loup Gailly and Mark Adler), **minizip**
  (Gilles Vollant), **libpng** (Cosmin Truta and the libpng authors),
  **libjpeg** (the Independent JPEG Group) and **gsl-lite** (Martin Moene).
  This software is based in part on the work of the Independent JPEG Group.
- **[llvm-mingw](https://github.com/mstorsjo/llvm-mingw)** by Martin Storsjö,
  with LLVM and mingw-w64, which builds the Windows version.

## Licence

OpenJK VR is licensed under the GPLv2 ([`LICENSE.txt`](LICENSE.txt)), like
OpenJK and JKXR. The libraries above keep their own licences, in their folders
under [`lib/`](lib/). Jedi Academy's own game files are not included: you need
your own copy of the game.

This is a fan project. It is not made, distributed or supported by Activision,
Raven Software, Lucasfilm or Disney. Star Wars, Jedi and Jedi Knight are
trademarks of Lucasfilm Ltd. and Disney.
