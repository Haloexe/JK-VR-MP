OpenJK VR - Jedi Academy multiplayer in a VR headset
=====================================================

CAUTION: this is an early alpha whose code hasn't been reviewed by a
person. It was written with an AI assistant (Claude) and tested as it
was built, but nobody has checked its code by hand or audited it for
security, and it changes a game that talks to other computers over the
internet. Join servers you trust, host games only for people you trust,
and use a roleplay password you don't use anywhere else. Running a
server: see the caution in README-SERVER.txt. It comes with no warranty
of any kind (see LICENSE-OpenJK-GPLv2.txt).

An OpenJK-based multiplayer client that renders Jedi Academy in stereo 3D
on a PC VR headset (OpenXR). Current state (milestone 2):

  * Stereo 3D with the headset's own field of view and lens geometry
  * Head tracking (rotation + limited positional movement)
  * VR controllers: thumbstick movement, snap/smooth turning, buttons;
    the comfort settings in Setup > Controls (VR MOVEMENT, VR VIEW AND
    VR FORCE)
  * The Force in your hand: thrust to Push, yank to Pull, point to Grip
    and move whoever you hold with your hand (fling them to throw them),
    the trigger for Lightning and Drain, your hand held still on your
    chest, before your face, at your belly, at your temple or over your
    head for Heal, Protect, Absorb, Seeing and Team Heal - the trigger on
    your chest for Rage, over your head for Team Energize - a wave across
    your face or chest for Mind Trick, a swing back past your hip for
    Speed (see THE FORCE) - and with a headset that tracks your eyes (the
    Steam Frame), your Grip catches whoever you look at (Grip by Gaze)
  * Guns are held in and aimed with your right hand - your left, playing
    left-handed (Setup > VR) - with a 3D aim dot; take hold of a rifle's
    barrel with your other hand and both hands aim it (see BOTH HANDS ON
    YOUR GUN). On servers running this build your shots leave the gun's
    barrel, so you can shoot round a corner with only your arm out (see
    SHOTS FROM YOUR GUN'S BARREL)
  * Your own body in first person: it stands under you, turns with you,
    and its arms and hands follow your controllers, gripping what they
    hold (works with any player model on the standard skeleton, custom
    models included)
  * Your fingers: your character's hands follow your fingers on the
    controllers - point, thumbs up, a fist, an open hand; with the Valve
    Index's or the Steam Frame's controllers through SteamVR, each finger
    as far as it bends - and everyone running this build sees them (see
    YOUR FINGERS)
  * First-person lightsaber: the hilt in your hand, the blade where your
    controller points - in either hand, held anywhere along the hilt, the
    usual way or reversed, passed from hand to hand
  * Physical saber combat in games you host (and on servers running this
    build): your real blade cuts, blocks, clashes and deflects blaster
    bolts, harder the faster you swing; blades are solid - yours rests on
    another blade and slides along it rather than passing through; saber
    styles are the blade's weight
  * Saber, fists and scopes aim where you look
  * HUD on a floating plane in front of you - or its status on your wrist,
    shown as you turn it to your face (see THE HUD ON YOUR WRIST)
  * Menus, console and loading screens on a floating screen; point at the
    menus with a controller and pull the trigger to click (the other
    trigger right-clicks)
  * The desktop window mirrors the left eye
  * Multiplayer: other players see you as you really move, and you see
    other VR players as they do - arms, hands, head and saber (in games
    hosted with this build, for everyone running it, in a headset or not;
    see PLAYING WITH OTHERS)
  * Proximity voice chat: talk to the players near you and hear them from
    where they are; pick your microphone in Setup > Sound (see VOICE CHAT)
  * Roleplay on servers that switch it on: an account, characters of your
    own (a name, a faction, a description and a bio, and each its own look
    and Force powers), talk that reaches only those near you with speech
    bubbles over their heads, /me and out-of-character chat, and character
    cards; down instead of dead, until someone of your faction gets you
    up; NPCs that take sides by faction; companions of your own - up to 6
    a character, 2 out with you - that follow you, fight for you, get you
    up and take orders from the wheel (see ROLEPLAY)
  * An AT-ST you drive from its cockpit: you sit in its head, look out of
    its viewport, and drive it with the yoke in front of you - push it to
    walk, pull it to back up, twist it to turn - its guns aiming where you
    look, its screens showing its armour, guns, the ground under it, who's
    before its guns, chat and its heading as you go (see AN AT-ST'S
    COCKPIT)
  * A swoop or a tauntaun you ride from its seat: you sit on it and steer
    with your hands - a swoop's bars, a trigger to go and one to brake; a
    tauntaun's reins, flicked to go and pulled to slow - your head only
    looking round; and fight from it, swinging your saber as you will or
    firing your gun with your other hand (see A SWOOP'S SEAT, A
    TAUNTAUN'S SADDLE)
  * A keyboard in the headset for typing in menus, chat and the console
    (the wheel opens the console in a game - hold Y)
  * A dedicated server to run your own servers with all of the above, on
    Windows ("Launch OpenJK VR Server.bat") or Linux (see README-SERVER.txt)


INSTALL / RUN
-------------
The OpenJK-VR folder goes inside Jedi Academy's GameData folder:

  ...\Jedi Academy\GameData\OpenJK-VR\

It is self-contained: the original game files (jamp.exe, base\*.pk3, your
saves and configs) are not touched. To uninstall, delete the folder.

1. Connect your headset and start its PC software:
     - Valve Index / HTC Vive / WMR:  SteamVR
     - Meta Quest (Link, Air Link):   Meta Quest Link app, or SteamVR
     - Virtual Desktop:               works through its OpenXR runtime
   The headset software must be the "active OpenXR runtime"
   (SteamVR: Settings > OpenXR > Set SteamVR as OpenXR Runtime).
   Windows Mixed Reality's own runtime has no OpenGL support: use SteamVR.
2. Double-click "Launch OpenJK VR.bat".
3. To use the keyboard as well, click the game window once so it has
   focus (the controllers work without it).

If no headset is found the game starts in normal desktop mode.


CONTROLS (Quest / Touch layout; other controllers are similar)
--------
  Left stick           move (where you look, or where your hand points:
                       see VR MOVEMENT, VR VIEW AND VR FORCE)
  Left stick click     walk (hold)
  Right stick L/R      turn (snap 45 degrees, or smooth)
  Right stick up/down  next / previous weapon (straight to your hand)
  Right stick click    change saber style
  Right trigger        attack (saber in your hand, where blades are real:
                       tap it to switch it on and off, hold it to slide
                       your hand along the hilt - HILT SLIDE) - the trigger
                       of the hand that holds your weapon: your saber in
                       your left hand, the left one
  Left trigger         alternate attack (the other trigger) - but while
                       you hold the Force grip, Lightning (on your chest,
                       Rage; over your head, Team Energize: THE FORCE,
                       below)
  Right grip           use (doors, switches, pick-ups), squeezed most of
                       the way (Setup > VR: Grip Press, 85%) - a lighter
                       squeeze only closes your character's fingers; at a
                       holster, take out or put away (see HOLSTERS);
                       holding your saber (Saber Grip: Hold), it holds it
                       - no use meanwhile; let go at your side and it's
                       back in its holster, anywhere else it drops - let
                       go of mid-swing, lit, it's thrown (see HOLSTERS);
                       at your dropped saber's hilt, pick it up; pointed
                       at it, call it; your saber thrown from that hand,
                       call it back
  Left grip            the Force grip: hold it and your empty hand reaches
                       out with the Force - thrust, yank, point, the
                       trigger, held still by your body, waved, swung (THE
                       FORCE, below); a quick squeeze uses the selected
                       Force power - squeezed as far as Use (or, at your
                       saber's hilt, take hold of it with both hands; at a
                       holster, take out or put away; holding a saber
                       (Saber Grip: Hold), it holds it - hold X to reach
                       out with the Force instead (THE FORCE); at your
                       dropped saber, pick it up or call it)
                       Taking hold of something - a hilt, a holster - takes
                       only the usual squeeze (past 60%), squeezed afresh
                       where your hand can take hold
  A / B                jump / crouch (or crouch for real: Real Crouch,
                       below)
  X / Y                previous / next Force power (or pick one on the
                       wheel's Force ring) - a saber in your Force hand
                       (Saber Grip: Hold), X held reaches out with the
                       Force (THE FORCE); a quick tap still steps back
  Left menu button     game menu (press again to close it)
LEFT-HANDED (Setup > VR, or vr_leftHanded 1): your guns go in your left hand
and you aim with it, your saber goes in your left fist, and the grips swap:
the Force on the right grip, use on the left. A trigger or grip goes on
doing what it did when you pressed it until you let go.
Swap Sticks (below) moves you with the right stick and turns you - and
switches weapon - with the left; the sticks' clicks go with them.

VR MOVEMENT, VR VIEW AND VR FORCE: Setup > Controls - in the main menu, and
Controls in the game's menu - has three buttons under Other, with the
settings for moving about, seeing and using the Force in the headset. Point
at one and click it (the other trigger steps a choice back), or pick it with
the arrow keys (or Tab) and change it with left, right or Enter; push the
stick up or down on a slider to move it a step.
  VR Movement
    Turning          Snap (a step at a time) or Smooth
    Snap Angle       15, 30, 45 (as it comes), 60 or 90 degrees
    Turn Speed       smooth turning: 60 to 360 degrees a second
    Snap Fade        On: your view dips to dark for about a tenth of a
                     second as you snap turn, and turns while it's dark,
                     so you never see the world jump (Off as it comes)
    Comfort Vignette Off (as it comes), Low, Medium or High: the edges of
                     your view darken while the game moves you - the
                     stick, smooth turning, a jump, a fall or a knock -
                     more the faster you go, and clear as you stop.
                     Nothing while you stand still or move in real life
                     (following someone, it goes by how fast they go).
                     Low only shades the far edges, High closes in to a
                     window straight ahead - over the HUD too. Try it if
                     moving with the stick makes you queasy
    Move Direction   where you look, or where the hand holding the moving
                     stick points
    Always Run       the game's own: Yes, the moving stick runs, and walks
                     while you hold it in; No, the other way round
    Climbing         Yes: grip any wall or ledge with an empty hand and
                     your hands move you (CLIMBING, below); No: you only
                     hang on to walls in mid-air
    Swap Sticks      move with the right stick, turn and switch weapon with
                     the left - their clicks swap too (the pose wheel still
                     picks with the right stick: moving with it, you stop
                     while the wheel is open, and move again once the stick
                     has come back to the middle)
    Stick Deadzone   how far a stick must move before it does anything
                     (0.05 to 0.5: more if you drift standing still)
    Play Seated      Yes: you sit, your character stands - your head as
                     you sit up straight is its standing height (taken as
                     you switch it on, and at Recenter)
    Set Height       stand up straight and click it: the game learns how
                     high your eyes are (your controllers buzz, short and
                     firm; long and soft, it couldn't: no floor set up,
                     or not standing up straight - the console says)
    Eye Height (m)   what Set Height measured - or click along it to set
                     it yourself (1 to 2.5 m; Not Set until then: the
                     stick and the arrow keys leave it so, and take it
                     back there going down past 1)
    Real Crouch      Yes (as it comes): once the game knows your height,
                     crouch for real - your head below 70% of your height
                     - and your character crouches; stand up past 75%
                     and it stands. B crouches too
    Recenter         where you stand now becomes the middle, and the menu
                     screen comes in front of you (playing seated, sit up
                     straight: your height comes from there; in a pose,
                     your view goes back to your character's eyes)
  VR View
    Head Movement    your view moves as your head does - leaning, ducking
    Head Reach       how far your view follows your head from your body
                     (ducking, further, once the game knows your height)
                     (0.1 to 0.5 m)
    World Scale      the game's units in a metre (28 to 40: more makes the
                     world around you feel smaller)
    HUD              In View (as it comes): in front of you; On Wrist: its
                     status on the back of your Force hand's wrist, shown
                     as you turn it to your face (see THE HUD ON YOUR
                     WRIST)
    HUD Distance     1 to 6 m in front of you
    HUD Size         30 to 90 degrees of your view
    Menu Distance    1.5 to 6 m in front of you
    Menu Size        1 to 4 m tall (these two move the screen a moment
                     after you stop changing them and let go)
    Gun Aim          where the hand holding the gun points, or where you
                     look
    Gun Angle        tilt guns in your hand (-30 to 30 degrees; their aim
                     tilts with them)
    Two-Handed Guns  your other hand takes hold of a gun as you squeeze its
                     grip there (see BOTH HANDS ON YOUR GUN); No: that grip
                     does what it would anyway (the Force, a holster)
    Resolution       70% to 140% of what the headset asks for (more is
                     sharper, and slower) - from when the game next starts
                     (or after vid_restart)
    Desktop View     what you see in the headset, in the game's window
                     (a stream camera's picture there instead while it's
                     on: STREAM CAMERA, below)
  VR Force
    Force Gestures   Force grip held (as it comes): your Force hand's
                     gestures (THE FORCE, below), while you hold the Force
                     grip; Open hand: Push and Pull with your hand open
                     too, no grip held - more magical, and easier to set
                     off by accident in a fight; Off: no gestures - the
                     Force grip uses the power picked as long as you hold
                     it, as in the normal game
    Body Gestures    your Force hand held still by your body casts Heal,
                     Protect, Absorb, Seeing and Team Heal, and its trigger
                     there Rage and Team Energize; waved across before your
                     face or chest, Mind Trick; swung down and back past
                     your hip, Speed (Yes, as it comes; THE FORCE, below);
                     No: only Push, Pull, Grip, Lightning and Drain come
                     from your hand, as before
    Hold Time        how long your hand must stay still in a place for its
                     power: 0.3 to 0.8 seconds (0.4 as it comes) - longer
                     if they come by accident, shorter to be quicker
    Thrust Speed     how fast a thrust or a yank must be for Push and Pull,
                     and a swing for Speed: 0.8 to 3 metres a second (1.6
                     as it comes) - lower if they don't come, higher if
                     they come by accident
    Aim Glow         whoever your Grip is aimed at glows while you hold
                     the Force grip out (Yes, as it comes)
    Grip Moves       whoever your Grip holds moves with your hand, and a
                     fling throws them (Yes, as it comes; THE FORCE,
                     below); No: lifted at level 2 and floated in front of
                     you at level 3, as before
    Grip by Gaze     with a headset that tracks your eyes (the Steam
                     Frame), your Grip catches whoever you look at, your
                     hand held out their way (Yes, as it comes; THE FORCE,
                     below); No: whoever your hand points at, as before
Each is a console setting as well (SETTINGS, below).

YOUR HEIGHT. Until the game knows your height, your view goes up and down
with your head from where it was when the game started (or you last pressed
Recenter): recentre in the way you'll play. Once you've used Set Height
(stand up straight, click it - your headset needs its floor set up), the
game goes by how high your head is above the floor: your eyes at your
height are your character's eyes, and ducking, your view follows you down
past Head Reach. Real Crouch crouches your character as you crouch down,
your view staying at your head (running, crouching rolls you, as B does; in
water deep enough to swim in it waits - crouching would take you down). B
still crouches it - standing up, your view goes down with it. No floor? Set
Eye Height yourself, and press Recenter standing up straight. Playing
seated, switch Play Seated on, sit up straight and press Recenter: your
character stands, and (your height known) leaning well down crouches it. In
a pose from the wheel your view starts at your character's eyes, and Real
Crouch waits (crouching would get you up): sit or kneel for real if you
like, and press Recenter to bring your view back to your character's eyes
(as the pose ends, it eases back to your head). Take a pose standing up -
the game won't sit or kneel you from a crouch. Your view never goes lower
than a character lying down has its eyes, so never under the floor; seen
from behind (a saber lock, knocked down, dead) it moves with your head only
as far as Head Reach. Real Crouch needs this build's game files: on a
server with a mod's own, only B crouches.

THE HUD ON YOUR WRIST (Setup > Controls > VR View: HUD, On Wrist - In View
as it comes): the HUD's status - your health and armor, the Force, ammo or
saber style, the score - goes on the back of your Force hand's wrist (the
left; the right, left-handed) instead of in front of you, like a watch.
Turn your wrist to your face and it fades in; turn it away and it fades
out. Everything else stays in front of you: the chat, kill messages, the
game's messages, the scoreboard, picking a weapon or a Force power, a
scope. In a vehicle (at its controls), following someone or watching a
demo (theirs, not yours) the status is in front of you as ever, and with
your Force hand's controller gone a while (switched off, its batteries
flat) it comes back in front of you. The Force meter's warning sound (a
move you hadn't the Force for) sounds whether you're looking or not. Any
HUD goes on your wrist - the game's, a mod's, the simple one (cg_hudFiles
1): its left part and its right part side by side. The game draws it into
what each eye sees, not as a panel of its own for the headset to lay over
the view (one some headsets' software mixed up with the menu screen,
showing the last menu you'd had open on your wrist instead), so the desktop
window shows it too, as your left eye does.

IN THE MENUS point a controller at the menu screen: the mouse cursor goes
where it points. Your main hand points (the right; the left, left-handed);
lower it - aim it away from the screen - and the other hand points instead,
until you raise it again.
  Trigger              click (the pointing hand's)
  Other trigger        right-click where you point: take a point off a
                       Force power, step a setting back (on a button it
                       clicks, as a right click does)
  Trigger held         drag sliders and scroll bars
  Either stick up/down scroll the list under the cursor, or step through
                       the setting under it (hold to keep going)
  B                    back (like Escape)
  Left menu button     close the menu / back
Each click gives a small buzz in your hand. The keyboard and mouse keep
working alongside. To type - click a text field (your name, a server
address), open the chat line, or the console (in a game: Console on the
wheel) - a keyboard comes up on the menu screen: point at a key and pull
the trigger. Shift once makes the next key a capital (or the symbol over a
number); Backspace held repeats; Enter is Enter; Close (or B) is done.
In Controls, the triggers, B and pushing a stick up or down are busy
clicking, going back and scrolling, so to put a command on one of those use
the console (see the AUX key names below); the other buttons (grips, A, X,
Y, stick clicks) can be bound right there.

With a gun out you aim with your right hand (your left, left-handed): the
gun is in your hand (the complete third-person model, so it looks right
from every angle) and a small crosshair floats where your shots will land.
With the saber, fists or a scope you aim where you look. Keyboard and mouse
still work; the mouse turns your body.

YOUR BODY: look down and you see your character. Its hands are on your
controllers, its elbows bend on their own, its wrists bend, and its torso
turns with your head (it follows once you look more than 45 degrees to the
side, and straightens out while you walk). The head is hidden so it never
gets in your eyes. Your character's model is measured every frame, so a
small or a tall model, the stock characters or a custom one all get arms
that fit. A gun sits in your hand exactly the way the game holds it in
third person, fingers around the grip. When you reach further than your
character's arm, the body leans in a little so the hand still gets there.
Standing still, your character stands up straight, as you do (the game's
saber stances crouch, which put your hands up at its chest), so its head
is where yours is and your hands sit on its body where they are on yours
- and it bends as you do (BODY BENDS, below); running, crouching, getting
hurt and the Force still play the game's own animations. Everyone running
this build sees you that way, and in games hosted with it blades hit that
body.

BODY BENDS: standing still, your character stands the way you do (Setup >
VR: Body Bends). Its feet stay where they are and it bends from them to put
its head where yours is: lean or bow and it leans and bows - half of a bow
at the hips, the rest along its back - lean to a side and it does; reach
past arm's length and it leans in from the waist. Crouch for real and its
knees bend, its hips going back over its feet, as low as the view follows
you down (about 25 cm, vr_positionalMax - further once the game knows your
height): to the game you're still standing, until Real Crouch crouches you
(your height set: YOUR HEIGHT, above) or you press B.
Each foot stands on the ground under it, on a step or a slope. Look to a
side and its neck turns first, its chest next (once you look more than 45
degrees away), its hips last; swing a saber out and its chest turns with
your arms, up to 30 degrees off its hips. It never takes a step: turning
round, its feet pivot. Running, jumping, a flip, a pose: the game's own
animation, the bend easing out, and back in as you stand still again.
With it on you see other VR players bend the same way, their heads turned
the way they look; they see yours bend if they have it on too (each player's
own Body Bends decides how they see everyone). Blades still meet the upright
body the server has, as before, not the bent one you see. Turned off, your
character - and other VR players', as you see them - stays upright and
moves whole under the head, as it did before.

Your arms move like real ones. Each elbow goes where holding your hand
the way you hold it is easiest: it hangs when it can, a raised arm goes
up out to the side, it keeps out of your body, and it moves only as far
as your wrist and forearm can't bend or turn. It follows your real hand
on the controller, so a heavy blade lagging behind your swing turns the
hand and wrist, not the elbow. The elbow only bends; a hand turned palm
up or down twists the forearm along its length, so the elbow never wrings
like a towel. Your shoulders lift as you raise a hand overhead and come
forward as you reach out or across. Holding the saber with both hands, a
hand further out than your character's arm reaches - the one on the hilt
or the one it's in - has its shoulder come forward round the chest, and if
that isn't enough down a little (15 degrees below level at most) or up for
a hold overhead, to bring it there - so it stays on the hilt as you run,
however the steps move your character's shoulders. Taking hold, letting
go, passing the saber over or taking the lead, the shoulders ease in and
out over a moment. Held lower or further out than even that reaches, the
hand falls short of the hilt as before. Your other hand on your gun's
barrel is brought there the same way. Other players running this build see
your arms the same way (your hand on a gun's barrel as an empty hand at
your controller).

YOUR FINGERS: your character's fingers follow yours (Setup > VR: Finger
Tracking). An empty hand, and a gun hand's trigger finger, do what your
fingers do on the controller:
  the thumb        on a button, the stick or the thumb rest: down; lifted:
                   up (Quest 3 Touch Plus: half way near them)
  the index finger on the trigger: resting on it, closing as you pull it;
                   off it: straight (Touch Plus also feels how far it's
                   curled, and when it's near)
  the other three  the grip: a light squeeze closes them; loose, they rest
                   round the controller - open once your thumb and index
                   finger are lifted too
So: a fist (a light squeeze, finger on the trigger, thumb down), point
(finger off the trigger), thumbs up (finger on, thumb lifted), a finger gun
(finger and thumb lifted), an open hand (let go, lift both). They do nothing
else: Use and the Force take a grip squeezed most of the way (Setup > VR:
Grip Press, 85%; 60% is how it was before). A gun hand holds the gun as
ever, its index finger along the guard until it touches the trigger, then
on it; a saber hand stays closed round its hilt.
What your controllers feel depends on them and on the OpenXR runtime:
  Valve Index, Steam Frame, through SteamVR: each finger's joints (below),
  the finger on the trigger, the thumb on the controller
  Quest 3 (Touch Plus), with the Meta Quest Link app (Link or Air Link)
  as the runtime: all of the above
  Quest 3 through SteamVR, Quest 2 and Rift Touch: the finger on the
  trigger, the thumb on the controller
  Vive wands: the thumb on the trackpad
  Windows Mixed Reality: nothing (the fingers rest round the grip)
Each finger's joints: where the runtime tracks the joints of your hands -
SteamVR does, from the finger sensors of the Index's controllers and the
Steam Frame's - your fingers follow them instead: the index finger and the
other three bend as far as yours do, anywhere from open to a fist, not
just where the trigger and the grip put them (one finger lifted off the
grip, a loose claw, a slow close). Two things still go by the controller's
own sensors: your thumb is down while it's on a button or the stick
(lifted, it goes where its joints say), and a finger resting on the
trigger joins the fist as the other three close (pulled, it curls at least
as far). Through SteamVR other controllers may have joints too, worked out
by SteamVR from the sensors they have. vr_fingerJoints: 1 (the default)
uses the joints with SteamVR, 2 with any runtime that tracks hands, 0
never (0 as the game starts, the runtime isn't asked for them at all:
turning it back on then takes a restart). The game's skeleton moves three
fingers a hand, so the middle, ring and little fingers close together, as
far as yours are closed on average.
vr_status says what each controller feels, and how far the joints close
each finger now; vrdebug.log notes them too (how far they went, once a
minute).
Everyone running this build sees your fingers, in games hosted with it.
The stock characters' fingers all move; a custom model whose hands have no
finger bones, or whose fingers don't follow them, keeps its hands as made.

LIGHTSABER: with the saber out you stay in first person. The hilt is
locked in your right fist - your left, left-handed (a second saber in the
other) - the fingers closed round it whatever your body is doing, and the
blade points along your fist the way you would hold a real hilt, so it
follows every turn of your wrist; in your left fist it sits as it does in
your right, mirrored. Its trigger lights it and puts it out
(where blades are real: a tap - held, your hand slides along the hilt, see
HILT SLIDE); the other trigger is the alternate attack. (Some custom models
hang a hand's saber on the hand itself, not on the bone the game moves a
saber with: there the saber is hung on that bone instead, so it still sits
in your fist and slides along - the VR log notes it as "the left hand's tag
doesn't hang on its tag bone".)
Through flips, force jumps, cartwheels and rolls your body stays upright
(in an in-air pose, or a crouch for a roll) with the saber in your hands,
so you can keep fighting mid-air. In a roll your view goes down with your
body to a crouch's height, your hands with it, and back up as you come out
of it, as quickly as a crouch; crouched in mid-air (a crouch jump) your
body crouches too, its head where your eyes are. Fists, saber locks,
knockdowns and vehicles still use the third-person camera.

BOTH HANDS ON THE HILT: bring your other hand to the saber's hilt -
anywhere from the pommel to just short of the emitter (the blade can't be
taken hold of), above or below your first hand, anywhere along a staff -
and squeeze its grip. That hand closes round the hilt with a short buzz,
and while you hold the grip the saber is in both hands:
  * The hand you use leads - the right, or the left if you play
    left-handed (Setup > VR) - whichever hand took the saber first: its
    wrist points the blade, your other hand helping as far as it agrees,
    and its trigger is the saber's. If your other hand had it, the hand you
    use takes it over the moment both are settled on the hilt (a few
    frames), and nothing jumps as it does: the blade, the hilt and both
    hands go on from just where they are, your other hand holding the hilt
    where it held it - only the fist of the hand you use settles onto its
    controller over a moment, the hilt with it.
  * The blade follows both wrists, and the further apart your hands are,
    the more it follows the line between them, so pushing with one hand
    and pulling with the other levers it round like a real two-handed hilt.
  * Your second hand grips the hilt where it took hold. It turns round it
    as your hand turns (the hilt is round) - not as the wrist of the hand
    you use turns the hilt - so its arm stays where your own arm is. To
    hold it somewhere else, hold its trigger and slide it there (HILT
    SLIDE), or let go and take hold again.
  * Let go of the grip to let go. Moving your hands about doesn't make it
    slip off: only pulling that hand a long way (about 70 cm) from where it
    holds, for more than a moment (0.15 s - a controller's tracking
    flickering off in a fast swing doesn't), breaks the hold. Taking hold
    and letting go settle smoothly over a few frames.
  * Passing it over: holding it with both hands, squeeze the grip of the
    hand that has it (the hand you use). That hand lets go, and the saber
    stays in the other one - where it holds it on the hilt, and the way
    round it holds it - even once you let go of its grip. Nothing turns as
    it changes hands: the blade points where it pointed, the hilt doesn't
    roll over, and the hand stays round it as it held it. From then on hand
    and saber move together, as they lay as you passed it (until you put
    it away, throw it or pass it on again; cg_vrSaberPitch doesn't tilt
    it). It's then your weapon hand: its trigger lights the saber and puts
    it out. (That squeeze isn't use or the Force.) With Saber Grip on Hold
    (as it comes: see HOLSTERS) you're holding that grip all along, so let
    go of it instead: the saber passes over, and the other hand keeps it
    while you hold its grip.
  * Your other hand's saber - on Toggle, or one that came to it without
    its grip (see HOLSTERS) - is still that hand's while the hand you use
    leads it, and that hand holds the hilt without its grip. Let go with
    the hand you use (a moment's slack doesn't count) and the saber's back
    in your other hand as it held it. Squeeze your other hand's grip: on
    Toggle it lets go, the saber the hand you use's now; on Hold its grip
    holds the hilt from then on.
  * The reverse grip: take hold with your second hand the other way round
    (its thumb toward the pommel), then pass it over - or, with the hand
    you use, just take hold so: it leads that way round - and the blade
    comes out of the little finger's side of your fist, below it. To turn
    it back, take hold with the other hand the usual way round and pass it
    back. There's no flipping it in one hand.
  * Held at the pommel, the blade reaches a hand's width further; a staff
    held at both ends is held with both hands however far apart they are.
  * Both hands hold the hilt in the hole of the fist, the way a real hand
    holds a handle, and wrap their fingers round it whatever the body is
    doing (running, jumping, flipping). (Models whose gloves are one solid
    piece, with no finger bones, can't close their fingers.)
  * Near the hilt the second hand's grip takes hold instead of using the
    Force (or Use); anywhere else it does that as usual. cg_vrTwoHand 0
    turns taking hold (and passing) off.
  * On servers with VR saber combat a two-handed saber swings one weight
    heavier (light becomes medium, medium becomes heavy, and a heavy saber
    in both hands wins clashes against a one-handed heavy), and either hand
    drives the swing (sliding your second hand along the hilt doesn't count
    as a swing). Hits and clashes buzz both hands.

HILT SLIDE: where blades are real (SABER COMBAT, below), a hand's trigger on
a saber's hilt does two things. A quick tap switches the saber on or off, as
you let go of it. Held a moment (a quarter of a second) it loosens that
hand's grip instead - a soft tick - and your hand slides along the hilt as
you move it, the saber staying where it is along its length:
  * Move your hand along the blade's line to slide; moving it any other
    way, or turning your wrist, carries the saber with it as ever. Walking,
    turning or the stick moving you doesn't slide it - only your hand
    moving in your room.
  * It slides from the pommel up to a hand's width short of the emitter (a
    staff: from one emitter to the other). At either end you feel a firmer
    tick and your hand takes the saber along. A light buzz says your grip
    is loose; it buzzes more as it slides.
  * Let go of the trigger and your hand grips the hilt where it is now -
    the blade reaching as far beyond your hand as that puts it - and
    everyone else sees your hand there too.
  * A saber in each hand: each hand slides on its own hilt. Both hands on
    one hilt: your second hand slides along its side of the first, from a
    hand's width from it to that end of the hilt (slide it on off the end
    and it lets go); your first hand slides as far as a hand's width from
    the second, which keeps its place on the hilt.
  * A trigger pressed before your hand took hold of the hilt goes on doing
    what it did until you let go of it (the quick draw: HOLSTERS).
  * In the console: cg_vrSaberSlide 0 turns it off - the trigger then
    switches the saber the moment you press it, as before. On normal
    servers the trigger swings, as it always has.

BOTH HANDS ON YOUR GUN: bring your other hand (the one without the gun -
your Force hand) to the gun in your gun hand and squeeze its grip. That
hand takes hold of it with a firm tick (a soft one in your gun hand), and
while you hold the grip the gun's in both hands:
  * Rifles - the E-11, the disruptor, the bowcaster, the repeater, the
    DEMP2, the flechette, the rocket launcher, the concussion rifle: take
    hold anywhere along the barrel, from a hand's width ahead of your gun
    hand to just past the muzzle (on it, or up to 10 cm off it). Taking
    hold doesn't move the gun; from then on both your hands aim it: it
    turns about your gun hand as your other hand goes round it (sliding
    your other hand along the barrel doesn't turn it), and your gun hand's
    wrist only rolls it - your gun hand needn't point where the gun does,
    up to 120 degrees round from it (Gun Angle tilts a gun in one hand
    only). Your fist closes where you took hold, along the barrel, its
    thumb toward the muzzle.
  * Pistols - the Bryar pistols: take hold under your gun hand, round it.
    The pistol's steadied and aims as your gun hand points it.
  * The stun baton, thermal detonators, trip mines and det packs stay in
    one hand.
  * Your shots go where both hands aim, on any server (it's your aim that
    changes, not the game: the same spread and damage).
  * Let go of the grip to let go. A rifle slips out of your other hand if
    your hands come together (about 5 cm apart along the barrel - 10 with
    the gun turned more than 60 degrees from where your gun hand points),
    your other hand's pulled well past the muzzle (25 cm), or the gun's
    turned right round from where your gun hand points (past 120 degrees -
    or nearer, round behind your gun hand close to it, or held far off the
    barrel, where the gun can't follow your hand); a pistol, if your other
    hand's pulled away from under your gun hand (about 18 cm). It slips
    with a buzz, and takes hold again only once you let go of the grip and
    squeeze it again there. Putting the gun away or switching guns, a
    scope, a menu and dying let go too.
  * Your hand settles onto a rifle and off it over a tenth of a second;
    letting go, the rifle eases back as quickly to where your gun hand
    alone points it.
  * Your other hand's trigger still alt-fires while it holds the gun; it
    isn't your Force hand meanwhile - let go to use the Force. Near the gun
    its grip takes hold instead of using the Force (or a holster); anywhere
    else it does that as usual. A squeeze that took hold of the gun takes
    hold of nothing else till you let go: switch to your saber with it
    still squeezed and your other hand takes the hilt only as you squeeze
    again.
  * It works with Gun Aim on the hand holding the gun (as it is unless
    you've changed it): looking to aim, your gun's in one hand.
  * Everyone sees your gun aimed as you aim it and your other hand where
    you hold it.
  * Two-Handed Guns (Setup > Controls > VR View, cg_vrTwoHandGuns) turns
    it off.

HANGING ON TO A WALL: in mid-air, reach out to a wall with an empty hand
and squeeze its grip. Your hand takes hold with a buzz and you hang there,
as long as you hold the grip - anyone, Force or not:
  * You hang still where you took hold. Turn and look round as you like
    (your view is never turned for you), and fight with your other hand;
    the stick doesn't move you and crouching doesn't crouch you meanwhile.
  * Let go of the grip and you drop.
  * Press jump to push off the wall: away from it and up, as the game's own
    wall jump with Force Jump at level 3 (its Force spent), else as high as
    a plain jump.
  * The wall has to be within about half a metre of your side (your hand
    can reach further than you can hang on), steep, and not water. Your
    hand has to be empty - a hand on your saber's hilt or your gun's barrel
    takes hold of that instead - and your VR body drawn (the server sees
    your hand at the wall).
  * Getting hurt or Force pushed or pulled knocks you off (as the game's
    debug melee wall hold), and so do a Force grip, a knockdown, or the
    wall moving away (a door, a lift). After pushing off or being knocked
    off, let go of the grip and squeeze it again to take hold again.
  * Everyone sees you hanging on: the game's own wall hold, or, running
    this build, your VR body with its hand on the wall.
  * Only on servers running this build ("vrWallGrip 1" in the server info:
    g_vrWallGrip 0 turns it off - README-SERVER.txt). Near a wall on the
    ground, the grip does what it always does (your Force grip).
  * On a server that lets you climb ("vrWallGrip 2", as this build's are
    unless they turn it off) you climb instead (below) - unless you've
    turned Climbing off.

CLIMBING: reach out to any wall, ledge or other solid surface with an
empty hand and squeeze its grip. Your hand only has to be close to it -
within about 20 cm, high or low, in front of you or out to your side, and
you don't have to look at it. A light tick in your hand says it's close
enough. It takes hold with a buzz, and as long as you hold the grip your
hands move you - anyone, Force or not:
  * Pull your hand down and you go up; push it away and you go back; move
    it sideways and you shimmy along. Your hand stays where it took hold,
    as though it gripped the surface. Climb hand over hand: take hold with
    one hand, let go with the other. The hand that took hold last is the
    one that moves you; the other comes along with it, so they never tug
    against each other.
  * Off the ground, or holding on with your other hand, a hand squeezed
    already takes hold as it gets there - no need to let go and squeeze
    again. (On the ground, holding on to nothing, squeeze at the surface:
    a grip held there keeps doing its own job - your Force, say.)
  * On the ground too (grab the top of a crate or a ledge in front of you
    and pull yourself up), in mid-air, and in water (climb out of a pool).
  * You don't fall while you hold on, and the stick doesn't move you.
    Turning still turns you - you swing round your hand.
  * Ledges: once a ledge's top is no higher than about your chest (up to
    about 1.4 m above your feet), pull yourself toward it and you're
    lifted up on to it.
  * Let go of everything and you drop - but let go mid-pull and you keep
    going the way your hands were moving you: a fling. Your Force Jump adds
    to it, half as fast again for each level (everyone has level 1, but in
    Siege), for 5 Force a level.
  * Press jump to push off: away from a wall as when hanging on, or
    straight up off anything else.
  * No stamina - but getting hurt, Force pushed or pulled, gripped or
    knocked down knocks you off: let go of the grip and squeeze it again
    to take hold again. A hand pulled away from where it holds (your body
    stopped by something) slips along with you. A hand keeps its hold as
    long as it's within about half a metre of something; one that's
    further than that from anything for about a second loses its hold.
  * Not the sky, nor invisible walls. Your hand has to be empty (a hand on
    your saber's hilt or your gun takes hold of that instead) and your VR
    body drawn - the server checks your hand's near something.
  * Everyone sees you climbing: the game's wall hold in mid-air, or,
    running this build, your VR body with its hands where they hold on.
  * Climbing (Setup > Controls > VR Movement, cg_vrClimb) turns it off for
    you; a server turns it off for everyone with g_vrClimb 0
    (README-SERVER.txt).

AN AT-ST'S COCKPIT: get into an AT-ST (Use, as ever) and you sit in its
head, in the cockpit - the left seat, looking out of the left viewport -
instead of watching it from behind. It's a cockpit made for this mod (the
AT-ST Cockpit Test: simple shapes, nothing from the films or other games),
built into the game, so it's there on any server running this build:
  * Your view turns as the AT-ST turns, and else only as your head does -
    the way you faced as you got in is its front (Recenter: the way you
    face now). Lean in toward the viewport to see more (as far as Head
    Reach); the visor over it cuts off the view upward. With Play Seated,
    your real chair is where the seat is. The AT-ST itself isn't drawn in
    your view - you're in it - and as it strides its head's sway from side
    to side and back and forth isn't yours: only a gentle rise and fall,
    and the thump of its steps as its feet come down (walking, backing up,
    turning on the spot).
  * The yoke in front of you drives it. Reach for its grips and squeeze
    your grips to take hold (a buzz): push it forward to walk - as fast as
    it's pushed - pull it back to back up, twist it to turn (your right
    hand forward and your left back turns left; it turns on the spot too,
    slower). Let go and it springs back. Holding neither grip, the sticks
    drive it instead: the moving stick walks it and backs it up, the
    turning stick turns it (no snap turning in it). Your hands are drawn
    as gloves - on the grips while they hold them.
  * The right trigger fires the main guns (left-handed: the left), the
    other trigger - or A - the second weapon. They aim where you look, as
    far round as the AT-ST lets its driver look, a floating dot showing
    where they'll hit. Others see its head tip up and down as you look.
  * Its six screens show how it's doing and what's round it as you go:
      HULL     its armour left (the legs' bars green, then amber below
               half, red below a quarter) and STEP WALK or HOLD
      WEAPONS  the main guns READY, or COOLING once they've spent their
               charge; HEAT, how much of it they've spent (it comes back
               as they cool); the second weapon's shots left
      GROUND   the camera under it looking down: the ground going by, a
               metre to a square, and its feet - one planted while the
               other swings - in step with its legs
      TARGET   who's before its guns - the one nearest where they aim
               (within about 40 degrees, some 175 m), in sight and not on
               your side (nor your companions) - their name, how far off,
               and a box where they are (left or right of where you aim:
               in the middle, you're on them); with no one there, the box
               sweeps, searching
      COMMS    the last two things said in chat, and a wave that rises
               with the voices you hear
      HEADING  which way it faces (000 north, 090 east), its compass tape,
               and how fast it's going (km/h)
    They're drawn afresh as they change, a few times a second at most, so
    they cost the game next to nothing.
  * To get out, squeeze either grip away from the yoke and hold it a
    moment - a slip of the grip doesn't throw you out, and holding on
    once you're out doesn't put you back in. (No Force gestures in it: the
    game has no Force riding anything.)
  * Only on servers running this build ("vrWalker 1" in the server info:
    g_vrWalker 0 turns it off - README-SERVER.txt), and only an AT-ST.
    Anywhere else, and in other vehicles, you watch from behind and it
    turns toward where you look, as ever. cg_vrCockpit 0: the same, by
    your choice.
  * Only in VR: on a monitor (this build's desktop launcher too) you drive
    an AT-ST from behind as the game has it, as everyone not in VR does.
    And the cockpit's only in your own view: everyone else sees an AT-ST
    as ever, whoever drives it.

A SWOOP'S SEAT: get on a swoop (Use, as ever) and you sit on it, where its
rider sits, instead of watching from behind:
  * Your view's from your rider's eyes as the game's riding pose has them -
    measured on your own character as it sits there, so a swoop from a mod
    and a character of any size sit you right too (until it's measured, a
    moment after you sit down, your view glides there from a guess). Your
    body sits there as the game sits its rider - its riding pose, facing
    the swoop's way, its arms on your hands - and your view is just ahead
    of its eyes, as far as your body stands behind them on foot
    (cg_vrBodyBack, up to 12). It moves with your head, as on foot, so its
    head never gets in your view, and in your view it sits still: no
    leaning into turns or hunching for a boost (everyone else sees the
    game's riding animation). The swoop's under you. Your view turns as the
    swoop turns, and else only as your head does - the way you faced as
    you got on is its front (Recenter: the way you face now). It doesn't
    tip as the swoop banks into a turn or tilts over the ground, and its
    bobbing, bumps and landings reach your view only as a gentle, smoothed
    rise and fall. With Play Seated, your real chair is the seat. (No body
    - cg_vrBody 0, or a gun aimed with your head - you aren't drawn in your
    view, and your hands are gloves.)
  * Its bars are where a bike's would be: a little ahead of your rider's
    eyes and well below them, one grip each side - about where your hands
    go sitting up. (If your character's riding pose holds bars in front of
    it, one hand each side, they're where its hands are instead; the
    game's own doesn't - its hands are together at the middle.) Reach for
    them with an empty hand and squeeze your grip to take hold (a buzz) -
    it holds on till you open your hand well, not as your squeeze eases -
    then turn them like a bike's: your right hand forward and your left
    back turns left. With one hand on them, push its grip forward or pull
    it back. The log's "ride:" lines say where they are and why.
    Turned all the way (about 25 degrees) it turns as sharply as the game
    turns a swoop at all at that speed; standing, it doesn't turn, as in
    the game.
  * The right trigger goes, the left one brakes and then backs you up
    (both: it brakes) - while that hand holds no weapon: a hand holding
    one, its trigger is the weapon's (below), and the moving stick does its
    part instead (pushed: go; pulled back: brake). A boosts - with your
    saber off or no weapon out, as the game has it. Holding neither grip,
    the sticks ride it: the moving stick goes and brakes, the turning
    stick steers (no snap turning on it).
  * Fight from the seat: one hand on the bars, the other holding your
    saber or your gun. A hand holding one doesn't hold the bars (holding
    them as it takes one, it lets go); with holsters, a hand off the bars
    takes your saber from your hip as on foot. Its trigger is the
    weapon's: a gun fires where your hand points it, as on foot, wherever
    the swoop's heading; it lights your saber and puts it out, as on
    foot, and you swing it as you will. It cuts as on foot, by how fast
    your hand swings it - not by how fast the swoop goes. The game's own
    mounted swings and side shots aren't yours: your sideways move is the
    bars' turn. Players on this build see your body as it is; players of
    the normal game, on servers running this build, see your saber arm
    where it is too, your body sat in the game's riding pose (with a gun,
    the game's riding animation).
  * You feel it: a hum in the hands on the bars that rises with its speed,
    a jolt as it lands, a kick as it boosts.
  * To get off, squeeze either grip away from the bars and hold it a
    moment, as in the AT-ST (not a grip holding your saber).
  * Only on servers running this build ("vrRide 1" in the server info:
    g_vrRide 0 turns it off - README-SERVER.txt). Anywhere else you ride
    it from behind and it turns toward where you look, as ever. cg_vrSeat
    0: the same, by your choice. On a monitor, and for everyone watching
    you, a swoop's ridden as ever.

A TAUNTAUN'S SADDLE: get on a tauntaun and you sit in its saddle the same
way - your view from your rider's eyes, level, its stride reaching you only
as a smoothed rise and fall, never its sway:
  * Its reins are held where a swoop's bars are (the game's riding pose
    holds them in one hand): reach for them with an empty hand and squeeze
    your grip to take hold (a buzz; it holds on till you open your hand
    well). They're drawn as two straps from your hands to its head.
  * Pull one rein toward you to turn that way - the further, the sharper,
    as sharply as the game turns a tauntaun at all at that speed. Standing,
    it turns slowly on the spot, stepping round. Holding the reins in one
    hand (the other free), move that hand left or right instead.
  * Flick the reins - a quick snap of your hands down - to walk on; flick
    again to run. Pull both toward your chest for a step slower each time
    (running, walking, stopped), and hold them there once it's stopped to
    back up - let them back to stop. A tick in your hands says each one
    took. A is its sprint, then its rest, as the game has it.
  * Holding neither rein, the sticks ride it: the moving stick part way
    walks it, all the way runs, back backs it up; the turning stick
    steers. The moving stick pushed rides it even holding them.
  * Fight from the saddle as from a swoop's seat: the reins in one hand
    (move it left or right to turn), your saber or your gun in the other,
    its trigger the weapon's - everyone sees it the same way.
  * You feel its footfalls in your hands, harder at a run; and a jolt as it
    lands from a drop. To get off, squeeze a grip away from the reins and
    hold it a moment (not a grip holding your saber).

SHOTS FROM YOUR GUN'S BARREL: on servers running this build (and games you
host with it) your shots leave your gun at its muzzle - where its flash is
drawn - the way the gun points, not at your eye. Your aim dot is traced
from there too, so it still shows where they land. Hold your gun out past
a corner, a doorframe or a crate and you shoot round it, only your arm
showing:
  * A shot leaves the muzzle when there's room for it all the way out:
    nothing within about 12 cm of the line from your character's eyes
    to your hand, nor of the gun from your hand to its muzzle, and your
    hand no more than about 1.4 m from those eyes. They're your body's
    eyes, not your headset's: leaning out round a corner moves your view
    (as far as Head Reach) but not them, so it doesn't make room.
    Anything closer - a wall, the edge of a doorframe, someone - or your
    gun pushed into or through a wall, and that shot leaves from your
    eye toward where you aim, as before (the aim dot is traced from
    there then too).
  * It needs your body in first person and the gun drawn in your hand
    (cg_vrBody and cg_vrWorldGun, on unless you've turned them off):
    your gun's hand as everyone sees it is where the shot comes from.
  * Every gun: bolts, the disruptor's beam, the flechette's and the
    concussion rifle's shots. Thermal detonators, trip mines and det packs
    are thrown from your hand - round a corner too. The stun baton and
    fists hit as ever. The rocket launcher's lock-on still looks from
    your eye: round a corner it can't lock on to what only your barrel
    sees.
  * Zoomed in with the disruptor's scope, in a vehicle and on an emplaced
    gun you aim with your head, as before, and shoot from your eye.
  * Everywhere else - other servers, and servers running an earlier build
    of this mod - your shots leave from your eye toward where you aim, and
    your aim dot is traced from your eye too, as before. Players on an
    earlier build shoot from their eye on servers running this one.
  * The server can turn it off (g_vrGunBarrel 0: README-SERVER.txt).

HOLSTERS: your weapons hang on your body, and you take them out and put
them away with your hands - in VR, seeing your own body and the saber in
your hands in first person (cg_vrBody and cg_vrSaber, on unless you've
turned them off), in games you host and on servers running this build.
There are four, each holding one weapon, any weapon:
  right hip                 your saber (a staff too)
  left hip                  a second saber
  over your right shoulder  empty (what you put there hangs on your back)
  over your left shoulder   empty
They're on your character's own hips and shoulders, so they fit any size
of model: a hilt hangs at your belt, emitter up (or down: Hilts Hang,
below), a pistol along your thigh, a rifle across your back from the
shoulder.
  * Reach for one: your hand feels a light tick where a squeeze would do
    something there - a firmer one if there's something to take. An empty
    hand reaches what hangs at a hip from about 16 cm away, anywhere up or
    down along it (your own hip needn't be just where your character's
    is), and what's on your back reached over your shoulder from about
    28 cm (no more than about 10 cm in front of the shoulder, nor below
    it); a squeeze a quarter of a second after it's left a holster still
    counts there, so pulling away as you squeeze isn't a miss. A hand
    holding something has to be nearer to put it in or swap - about 15 cm
    from a hip's, 22 cm over a shoulder and hardly in front of it - so a
    hand resting at your side, squeezed for use, doesn't put your gun
    away. Holster Reach (below) makes all of these further or nearer.
    Squeeze that hand's grip:
      - an empty hand takes out what's there. A hilt is in your fist where
        it closed on it, the way round you took it: the blade out of your
        thumb's side of the fist - or, taken with your thumb clearly toward
        its pommel, the little finger's (reversed; a hand that just reaches
        down to it, its fist across the hilt, takes it the usual way
        round) - unlit; a gun goes to your gun hand (the right; the left,
        left-handed) - only that hand takes guns out
      - a hand holding something puts it in an empty holster, and the hand
        is empty; a saber has to be switched off first, so it's never put
        away lit (nor is a gun taken out while a saber in your hands is lit)
      - a hand holding something at a full holster swaps them: what it held
        goes in, what was there comes out
    A bump in that hand as something comes out or goes in. A squeeze at
    your other hand's hilt still takes hold of it with both hands, even
    beside a holster; anywhere else the grips are use and the Force, as
    ever.
  * Hold the grip (Saber Grip: Hold, as it comes): your saber stays in your
    hand only while you hold that hand's grip, as in Blade & Sorcery. Let go
    (a tenth of a second: a moment's slack doesn't count, and a grip that's
    holding something only lets go once your hand has mostly opened) and it
    goes straight back to its holster - at your side, that is, on a server
    that drops sabers: anywhere else it drops (below). Let go of a lit saber
    and it switches off first, with its sound, then goes back (its triggers
    do nothing meanwhile; mid-swing, or with a Force power's hand out, it
    goes out as soon as the game lets it); in a saber lock or a duel's
    countdown it stays in your hand, lit, till you squeeze and let go again.
    Unlit, let go of over an empty holster, it goes in there instead (from
    then on it goes back there): a light tick, and that holster's ring
    bright, say where - over a full one, or lit, it goes back where it's
    kept. With every holster full (a gun swapped into its own) there's
    nowhere to put it: it stays in your hand, with a firm buzz. Your
    headset's own menu doesn't make you let go. While a hand holds a saber
    its grip only holds it: no use and no Force from that grip, so to use
    something with that hand let go of the saber first (at your side, it's
    back on your belt at once) - the other hand's grip is as ever. (A saber
    in your Force hand: hold X to reach out with the Force - THE FORCE.)
      - both hands on the hilt: the hand you use has it (taking it over
        from your other hand once both are on it, unless that one's letting
        go); let go with either and the other goes on holding it
      - two sabers: each hand's grip holds its own. Let go of the second
        and the first stays lit (with the first thrown, the second waits
        for it to come back); let go of the first and both switch off,
        and the one still in your hand becomes your first (light it again)
        - a siege class's both go back. Let go of both and both go back.
      - a saber that comes to your hand any other way (the stick, caught
        after a throw with that grip let go, or a menu was up when you let
        go) stays there until you squeeze that grip and let go
    Saber Grip: Toggle is the other way: a squeeze takes it out, it stays
    in your hand when you let go, and a squeeze at a holster puts it back.
    Guns are always that way.
  * Drop it (Saber Grip: Hold, on a server running this build that drops
    sabers - most do): let go of your saber anywhere but at your side and
    it drops. At your side - about a hip, a little further from it than
    you'd reach to take something out - or at a holster it would go in
    (the one it's kept in, or an empty one: its light tick), it goes back
    to a holster as above. Anywhere else it switches off (with its sound)
    and falls from your hand the way you held it, going the way your hand
    was going, bounces with a clink and comes to rest lying flat - for
    everyone to see. Then:
      - pick it up: your empty hand at its hilt (a firm tick there),
        squeeze - it's in your fist where it closed on it, the way round it
        closed on it
      - call it: point an empty hand at it - along the controller, or so
        you see it through your hand (a light tick, and it lights up a
        little) - and squeeze. It flies to that hand, faster as it comes,
        and lands in it: held by its grip if you're still squeezing, else
        in your hand till you squeeze and let go. A wall in the way stops
        it, and it drops there: call it again from where you can see it
      - leave it: 20 seconds on, it's back on your belt
    Either way it comes back unlit: its trigger lights it. A saber knocked
    out of your hand the game's own way (a saber lock lost, say) lies there
    the same - the trigger doesn't call it back; pick it up or call it.
    Meanwhile your hip's empty, and the stick doesn't bring it to your hand.
    Down (roleplay), letting go puts it back in its holster, and one lying
    there waits for you to be up again (or comes back to your belt by
    itself). With two sabers both in your hands, letting go of either still
    puts it back in its holster (as above); one of them alone in your hand
    drops. A siege class's saber never drops, nor does yours in a saber lock
    or a duel's countdown. If the server doesn't drop it after all, it's
    back in its holster a moment later.
  * Throw it (the same servers): let go of it lit in the middle of a swing -
    your hand going faster than 2.5 m/s in your room at its fastest in the
    moment before you let go (walking, jumping or turning doesn't count:
    only your arm; and a hand opens a little late in a throw, so it's the
    swing you made, not the slowing as you let go, that counts) - and, if
    Saber Throw is yours with the Force for it (20, as the game's throw), it
    flies off spinning and lit, three times as fast as your hand went (13 to
    26 m/s): where you're looking, if you swung roughly that way (within 45
    degrees, some of each out to 90), else the way your hand was going - and
    never down into the floor at your feet (15 degrees below level at most,
    unless you look further down). It cuts whoever it passes, as the game's
    thrown saber does, and goes on straight - as far as your Saber Throw
    lets it (11 m at level 1, 17 m at 2, 23 m at 3; not as far if you threw
    it softly: a second's flight at most) - then swings round like a
    boomerang, slowing as it turns and speeding up as it heads home, and
    lands back in the hand it left: lit, with a firm bump (held by its grip
    if you're squeezing). Squeeze that hand while it's out and it comes back
    now (a light pull; any squeeze of it meanwhile is a grab - not Use, not
    the Force - so hold it squeezed to catch it held). Meeting a wall or
    someone on the way out, it comes back from there; on the way back
    nothing stops it (as the game's). A blade it meets knocks it out of the
    air - a VR player's swung into it or held in its way, or anyone's guard:
    it switches off and drops, to pick up or call as above. Let go slowly,
    or unlit, or without Saber Throw (or its Force), it drops instead - and
    so it does straight after a catch (the game's 0.3 s), in a duel (the
    game has no throws there), or as a saber the game says can't be thrown
    (a staff with both blades lit, say). Your left trigger still throws it
    the game's own way, as ever.
  * The quick draw: hold the trigger as you take a hilt out and it lights
    as it comes out. Otherwise it comes out unlit, and its trigger lights
    it.
  * One weapon at a time, as the game has it: taking out a gun puts the
    saber in your hand back in its holster, and taking out a saber puts
    the gun back. The game takes a moment (about half a second) to bring a
    gun up before its trigger fires.
  * The stick still switches weapons: right stick up or down brings the
    next weapon straight to your hand, and what you held goes back to its
    holster (one with no holster is put away, as ever). A weapon you pick
    up and switch to comes to your hand the same way.
  * Your hands can be empty: put away what you hold. Your saber stays the
    game's weapon, unlit on your belt, and the triggers do nothing until
    you take something out; with no saber, your hands are the game's fists
    (the trigger punches). Either way you stay in first person, your hands
    free.
  * Two sabers: take either hilt out first and it fights on its own, in
    any single style your saber offense and that saber allow (the right
    stick click picks the style, as with one saber) - the game makes it
    your first saber, which takes it a moment (a squeeze at a holster
    meanwhile, as when you draw both at once, is done when it has). Take
    the other out too and you fight with two; put one back and you're down
    to one. Either trigger lights or puts out both together. A siege
    class's two sabers stay as the class has them: its first comes out
    first and goes back last.
  * A staff is one long hilt: any holster, held anywhere along it.
  * What's where is kept: a weapon stays in the holster you put it in -
    after dying, each weapon you get back hangs where it hung, and the next
    time you play. You spawn with your hands empty and your saber on your
    belt (a gun you spawn with is in your hand).
  * Everyone running this build sees what hangs on you, where you put it.
    And everyone's hilts hang on their belts while their saber isn't in
    their hand - desktop players' and bots' too: the first on the right
    hip, a second on the left. Nothing hangs on a cloaked player.
  * Setup's VR page has:
      Holsters          Yes (No: weapons switch as they always have, and
                        only your hilt hangs on you - on your belt while
                        it's not in your hand, as everyone's does)
      Saber Grip        Hold (above) or Toggle
      Holster Reach     how far from a holster your hand can be: 1 as it
                        comes, up to 2 (twice as far), down to 0.5
      Hilts Hang        Emitter Up or Emitter Down (taken out, a hilt is
                        held the way you took it)
      Holster Markers   a faint ring at each holster: Off, Near a Hand (as
                        a hand comes near it), or Always - brighter where a
                        squeeze would do something, or a saber you let go
                        of would go
      Quick Draw        Yes (above) or No
      Reset Holsters    your saber back on your right hip, a second on your
                        left, the shoulders empty
    In the console: cg_vrHolsters, cg_vrGripHold (1 hold, 0 toggle),
    cg_vrHolsterReach, cg_vrHiltsDown, cg_vrHolsterMarkers (0,
    1 or 2), cg_vrQuickDraw, cg_vrHolsterLayout (what each holster holds -
    right hip, left hip, right shoulder, left shoulder; "1,2,0,0"), and
    cg_vrHolsterDraw 0 (nothing drawn hanging on anyone - your holsters
    still there to reach).
Servers with holsters show "vrHolsters 1" in their server info; the server
setting g_vrHolsters 0 turns them off. On normal servers, and without the
headset, weapons switch as they always have.

SABER COLORS: any color for each of your sabers, and a black core - a dark
core inside the colored glow. Profile > Lightsaber (in game or in the main
menu) has an RGB Colors button under the blade colors, and Setup > VR has
Saber Colors; both open the RGB Colors page:
  First Saber / Second Saber  the saber you're coloring (Second Saber shows
                       with two; a staff is one saber, both blades alike)
  Red, Green, Blue     sliders, 0 to 255 (the arrow keys, or the stick
                       pointing at one, move it 5 at a time)
  Hex                  type a color's six hex digits, such as 00FFC0 (in
                       the headset the VR keyboard comes up); the sliders
                       follow once all six are there
  Core                 White, or Black
  Stock colors         the game's six colors (a color of its own gone)
  Back / Apply         leave it as it was / use these colors
The sabers along the page show how they'll look as you change them. On
the Lightsaber page a blade color swatch still picks a stock color, and
its Apply Changes keeps the colors you set here.
  * Everyone on a server running this build sees your colors and core
    ("vrSaberRGB 1" in its server info); the server setting g_vrSaberRGB 0
    turns them off - everyone sees stock colors. On other servers you see
    your own colors and everyone else sees the stock color nearest yours,
    which is also what players of the normal game see.
  * No blade glows dimmer than a quarter of full brightness, for anyone:
    a very dark color is lifted so a blade can't all but vanish in a fight.
  * In team games blades take their team's red or blue as ever (a black
    core still shows), and Siege's classes keep their set colors. NPCs,
    companions included, keep their stock colors.
  * A roleplay character keeps its own colors and cores with its look:
    switching characters switches them.
  * In the console: saberRGB1, saberRGB2 (six hex digits; empty for the
    stock color), saberCore1, saberCore2 (1 for a black core).

SABER COMBAT in games you host (Create Game, bots included) and on any
server running this build: your real blade is the weapon.
  * Swing it. A hit's damage comes from how fast the blade moves where it
    lands: a big arm swing or a stab cuts deep, a slow push or a blade just
    resting on someone only singes, and flicking your wrist with your arm
    still only grazes (running, turning, crouching or taking stairs with the
    blade out doesn't cut either). You cut the same opponent at most every
    0.3 s, whichever blade it is: two sabers, or a staff's two ends, don't
    double up. Walls stop your blade, even where your real hand goes
    through them. A tap of the trigger switches the saber on and off (held,
    it slides your hand along the hilt: HILT SLIDE); it no longer starts
    the game's canned swings - your arm swings.
  * Block with it. Only what your blade physically stops is blocked, thrown
    sabers included (no automatic blocks, saber locks or disarms while you
    hold it) - and a thrown saber your blade meets anywhere in its flight,
    swung into it or held in its way, is knocked out of the air: it
    switches off and drops where it is (yours, see Throw it). Blades meet
    only where their cores really touch, at the same moment - not their
    glow, and not the box round the saber - whether you swing into a bot's
    blade or its swing comes at yours, and one blade never passes through
    another (except a heavy blow breaking a guard - never with realistic
    sabers, below).
    When they meet they spark, your hand buzzes hard, and the swinging
    blade can't cut for a moment while it recovers. The stronger blow wins:
    weight, plus one if the swing was at full speed. Your swing into a
    bot's guard is parried; into its swing, both bounce and the weaker
    blade reels twice as long (a weaker bot swing is knocked away). Only a
    heavy blade swung at full speed breaks a guard - and only one it
    out-weighs by two (a heavy guard holds against a one-handed blow, not
    a two-handed one) - and carries on through, cutting for half damage.
    Anything slower is parried, however heavy. A bot's
    swing that meets your blade held still bounces off it (a much stronger
    guard knocks it away; a much stronger swing jars your guard for a
    moment); one that misses your blade lands.
  * Deflect blaster bolts with it. A bolt your blade meets - where you
    saw it coming - goes off it as off a mirror held along the blade:
    square across its way (upright, or lying across), it goes straight
    back; lean the blade's point towards the shooter and it goes off at
    twice the lean - down off an upright blade, away from the point off
    one lying across (lean it towards you: the other way); swing into it
    and it's batted the way you swing. Your Saber Defense counts: none
    or 1 stops it dead on the blade, 2 sends it where the blade does,
    and 3 sends it onto whoever fired it too, when that's within 30
    degrees of where the blade sends it. Your hand feels a sharp tap as
    it goes. A bolt your blade misses hits you: no automatic block, and
    the box round the saber stops nothing - nor does a bolt coming along
    the blade at you (pointed at whoever fired) turn: it glances on into
    you, so hold the blade across its way. With lag, a bolt that hits
    something near you - you, a wall, someone beside you - or bounces off
    it waits there for your moves of that moment (a quarter of a second
    at most), in case your blade met it first: it can hang in the air for
    a moment, for everyone, before it lands or goes off your blade. As in
    the normal game, rockets, thermals, mines, det packs, the DEMP2's
    bolts, the concussion rifle's shots and the repeater's and
    flechette's alternate fire aren't deflected, and in a duel other
    people's bolts just stop on the blade; the disruptor's beam is still
    blocked automatically.
  * Blades are solid. Yours can't go through another blade as you see it:
    swung or pushed into one, it stops there and rests on it - the cores
    touching, sparking where they meet - and slides along it as you move
    your hand along it; take your hand back, or round its end, and it comes
    away. Your real hand can go on past (nothing pushes it back), so your
    character's hand turns to keep hold of the blade where it rests, and
    you feel it pressed on harder the further your hand goes. Push on far
    enough - 60 degrees through (up to 75 if a heavy blade was trailing a
    fast swing as it met the other one) - and it slips by. A heavy blow
    that breaks a guard (above) goes on through. Only your own blade is
    stopped: a blade swung into yours doesn't shove it (in its owner's
    game it stops on yours). Teammates' blades and other people's duels
    aren't in the way, and walls and floors never are - the blade sinks
    into them, sparking, as it always has. cg_vrSaberSolid 0 lets blades
    pass through each other again (the game still stops them where they
    met) - not on a server with realistic sabers.
  * Realistic sabers: a server can make blades solid to each other, always
    (its owner turns it on: the Roleplay menu's Server page, "Saber
    physics: Realistic", or  realisticsabers on  at its console or by
    rcon; it's off unless they do). Then no blow breaks a guard - a bot's,
    a VR player's or the automatic block of someone without VR - however
    heavy and fast it is. Your blade never slips by: push on as far as you
    like and it stays resting on the other blade, pressed on as hard as it
    gets, with a hard knock in your hand as your hand gets past where it
    would have slipped; take your hand back, or round its end, and it
    comes away. Another VR player's blade can't go through yours on your
    screen either: it rests on yours where they met. And a blow is blocked
    if the blades met as either player saw them: a cut on a VR player
    lands only once their moves of that moment are in (see PLAYING WITH
    OTHERS) - a moment later, so its blood shows then, not at once - and
    never if their blade met yours first as they saw it.
  * Bots fight back with their guard: they see your swing coming and raise
    their saber into its path - how often and how quickly goes with their
    saber defence. It still has to meet your blade to stop it: change the
    angle or feint and it gets through. Players without VR guard the same
    way (their automatic block). g_vrSaberBotGuard 0 turns it off, 0.5
    makes it half as likely, 2 makes them guard every swing, faster.
  * Saber styles are the blade's weight (right stick click cycles them):
      light  (fast style)    small quick swings cut, up to 25 damage,
                             recovers quickly after a clash
      medium (medium style)  up to 40 damage
      heavy  (strong style)  needs big swings, up to 55 damage, breaks
                             through guards at full speed, recovers slowly
    Slower swings cut for less (a quarter at the slowest). A player starts
    with 100 health (125, and 25 armour, outside duels), so it takes two or
    three full-speed heavy blows to bring someone down, or more lighter cuts.
    Dual sabers are two medium blades, and the staff is medium too. With
    dual sabers the right stick click switches the left one off instead;
    the right one is then a light saber, as in the normal game. With the
    staff it switches the second blade off (click again for both). Held
    with both hands (above), a saber or staff swings one weight heavier.
    The heavier a blade feels in your hand (below), the slower it can
    move - so the swing speeds a cut needs come down by the same share,
    and a full swing still hits as hard: the blue style's are 77% of the
    light weight's, yellow's 79% of medium's, red's 85% of heavy's, and
    the staff's 72% of medium's (it hits and clashes as medium does - it's
    heavier in feel only); two sabers need the speeds they always have.
    Held with both hands, the same share of the heavier weight's speeds.
    (Every blade got a fifth heavier on 8 November 2026, below, and those
    stayed as they were: swung hard, the heavier blades still reach
    the same speeds - your hand drags a blade that's fallen far behind it
    on faster - so needing less would have made them hit harder.)
  * The weight is something you feel, not just numbers:
      - a blade can't be whipped about faster than its weight lets it: it
        has a top speed and takes a moment to get going and to turn back.
        It turns at most 1600 degrees a second with the blue style, 470
        with yellow, 375 with red; the staff 430, between yellow and red;
        two sabers 600 each (all a fifth heavier than before 8 November
        2026: 2000, 590, 470, 540 and 750). Swing faster than that and the
        blade - and your character's hand, which keeps hold of it - falls
        behind your real hand (blue 25 degrees at most, yellow 57, red 65,
        the staff 60, two sabers 50), catching up as you slow. Slow,
        careful moves stay exact, and it never carries on past where your
        hand stops; only swung back hard, its weight carries it on a
        little first. Two hands on it turn it 15% faster (a fifth before).
        cg_vrSaberInertia sets how much (1; 0 = the blade exactly where
        the controller points it; 2 or 3 = heavier still)
      - swinging it, your hands feel the blade's weight: the faster it
        goes, the harder it pulls - red a deep, rough rumble, the staff a
        little less, yellow less again, blue a light buzz (held with both
        hands, one heavier); swung faster than it can go, it strains as it
        falls behind your hand; and a fast swing stopped short, or turned
        back, lands in your hand with a thud. cg_vrSaberWeight sets how
        heavy it feels (0 weightless, 1 normal, up to 2)
      - swings whoosh, deeper and heavier the heavier the style (other
        players hear your swings too)
      - another blade stops yours dead for a moment; cutting through
        someone drags it
      - a medium blow nudges whoever it hits and a heavy one shoves them
        back; a heavy blow swung well past full speed (half as fast
        again; with both hands on a red blade, a quarter faster) knocks
        someone without VR off their feet if it leaves them standing -
        but not again until they've been back up 5 seconds. Players in
        VR are never knocked down by a blow
      - your hands feel it, the moment it happens as you see it:
          your blade going into someone: a solid blow, as hard as your
          swing (a light touch when it's slow), then the drag of cutting
          through them for as long as the blade is in them;
          the game saying it cut: a deeper rumble right after, longer the
          heavier the blade; a kill: a long, heavy one;
          blades meeting: a knock, harder the faster your swing (longer
          the heavier the blade), then a grind while they rest together,
          harder the harder you push, and a sharp give if it slips by
          (realistic sabers: a hard knock where it would have); a
          grind when it scrapes a wall;
          a bolt going off your blade: a sharp tap;
          getting cut: a jolt in both hands.
        Holding the saber with both hands, both feel all of it, the second
        as strongly as the first. cg_vrHaptics sets how strong it all is
        (0 off, 1 normal, up to 2).
      - your cuts and clashes also show and sound the moment they happen
        as you see them (the blood, the sparks, the clash's flash), the
        way the server will have them - online too, where its word on them
        comes a moment later (a fifth of a second from a distant server)
        and is then only felt, not shown again. Where the server won't
        cut, your blade only touches: stopped on a blade it doesn't break
        through (a bot mid attack blocks one stronger), resting on one, or
        bouncing back from a clash; the same one again within 0.3 seconds
        of a cut; someone in a duel that isn't yours; you staggered.
        cg_vrSaberShow 0 waits for the server's word to show them
  * Setup has a VR page (the VR button under Video, Sound and the rest,
    in the main menu and in game) with Left-Handed (above), Finger
    Tracking and Grip Press (YOUR FINGERS, above), Body Bends (BODY BENDS,
    above), Saber Inertia, Saber Weight, Vibration and the holsters'
    settings (HOLSTERS, above):
    point at Left-Handed and click it, or pick it with the arrow keys (or
    Tab) and set it with left (No) or right (Yes), or change it with Enter;
    point at a slider and click or drag it, or push the stick up or down
    (the mouse wheel) to move it a tenth at a time, or pick it with the
    arrow keys and move it with left and right. Each slider shows its
    value. A setting with named choices (Grip Press, Saber Grip, Hilts
    Hang, Holster Markers) steps on as you click it (or push the stick up, or press right or
    Enter) and back as you right-click it (the other trigger), push the
    stick down, or press left.
  * Cutting someone ends your spawn protection, like attacking always has.
On normal servers the saber works the old way (the trigger swings).
Servers fighting this way show "vrSaber 1" in their server info
("vrSaber 2": realistic sabers, above).
Server settings: g_vrSaber (1; 0 = the old animated combat),
g_vrSaberLight / g_vrSaberMedium / g_vrSaberHeavy (each "cut-from
full-damage-at max-damage recover": swing speeds in m/s, recovery after a
clash in ms; defaults "1.8 5.3 25 150", "2.5 7.1 40 220", "3.2 8.8 55
300"), g_vrSaberSpeedScale (1; higher = faster swings needed for every
weight), g_vrSaberDamageScale (1; e.g. 1.5 hits half as hard again, 0.5
half as hard), g_vrSaberKnockdown (1.5: how fast a heavy blow has to be to
knock someone down, in times its full-damage speed - five sixths of it
with both hands on a red blade; higher: harder blows; 0: never),
g_vrSaberUnlag (1: blades judged as the VR player saw them, below),
g_vrSaberRealistic (0; 1: realistic sabers, above - or realisticsabers
on|off),
g_vrSaberBolts (1: VR players' blades deflect blaster bolts; 0: bolts are
blocked for them automatically, as before), g_vrArmsForAll (1: players of
the normal game see VR players' sabers where they're held, and their arms
reaching them; 0: the game's stance), g_vrSaberDebug 1 (prints every
cut's speed and damage, and how every clash ended, to the console), and
the stock g_dismember 100 if you want limbs to come off.
A weight saved in a config at an earlier default (heavy's blows at 50, 60
or 100) is taken as today's; to keep one on purpose, write it another
way ("3.2 8.8 50.0 300").

THE FORCE: your Force hand - the left (the right, left-handed), whenever
it's empty - reaches out with the Force while you hold its grip (the Force
grip, squeezed as far as Use). With a saber of its own in it (two sabers,
say) it reaches out all the same, the saber still in your fist: Saber
Grip: Toggle (or your holsters off), with its grip as an empty hand's;
Saber Grip: Hold (its grip holds the saber), with X held instead - its
trigger the gestures' while you hold X, as the Force grip's, and a quick
tap of X still the previous Force power. Its gestures:
  Push             thrust it out, fast and far (from near your chest - with
                   Body Gestures, not steeply up: a hand raised fast to
                   your face or over your head isn't a Push): Push goes
                   the way you thrust
  Pull             reach out (not fast: a quick thrust out is a Push),
                   then yank it back toward you in one go: Pull goes
                   toward where you yanked it from
  Grip             hold it out still a moment (about a third of a second),
                   pointing at someone, first thing after you squeeze -
                   not with your palm turned up (that's Drain coming); if
                   Grip is yours, they stay held while you hold the Force
                   grip, as long as the game holds a Grip (five seconds at
                   level 1, four at levels 2 and 3 - still holding, it
                   grips again three seconds on); below level 3, only
                   while you point at them (within 25 degrees or so, side
                   to side)
  Lightning        its trigger, pointing at them - as long as you hold it
  Drain            the same, your palm turned up
  a quick squeeze  any other power: the one picked on the wheel's Force
                   ring (Heal, Speed, Protect, Absorb, Mind Trick, Seeing,
                   Rage, the team powers) or with X and Y
and, held still close in by you for a moment (Hold Time: 0.4 seconds as it
comes) - or with its trigger pulled there (Body Gestures):
  Heal             on your chest, your palm toward you
  Rage             the same place, the trigger pulled there
  Protect          up before your face, your palm out (the trigger there
                   is Lightning, as anywhere you point)
  Absorb           in front of your belly - or as high as your chest -
                   your palm turned up (the trigger there is Drain, as
                   with your palm up anywhere)
  Seeing           at your temple, beside your eye
  Team Heal        raised high over your head
  Team Energize    the same place, the trigger pulled there
Holding still casts the light (or neutral) power of a place; pulling the
trigger there casts its dark twin at once - Heal and Rage, Team Heal and
Team Energize, Absorb and Drain, Protect and Lightning each share a spot,
and the trigger tells them apart, so a character with both sides' powers
has a gesture for each of them. Only your own powers count: a place with
none of yours does nothing (and the trigger there is Lightning, as
anywhere); one with only its trigger's power (Rage, say: a dark-sider's
chest) does that alone. Your hand must stay still there - passing through
a place, or drifting slowly across it, does nothing, nor does a hand the
headset has lost sight of - and a place's power spends the squeeze: let go
and squeeze again for anything else (no Push, Pull, Grip or Lightning
after it). After a Push, a Pull, the trigger or a Grip, holding still in a
place casts nothing till you squeeze again - but its trigger still casts
its dark twin (Lightning by a hair? Move in - the tick says you're there -
and pull again for Rage; a Grip lets go for it). Once your hand's settled
in a place, it stays there for a couple of centimetres more - trembling at
its edge, or with the trigger's tug, it's still that place's - unless it's
well inside another place of yours. A soft tick says your hand has settled
in a place with a power of yours; keep still and its power comes (or,
where the trigger's is your only one, pull the trigger): two slow pulses
for Heal, a deep rumble for Rage, a firm press for Protect (and a faint
hum while it lasts), a rising buzz for Absorb, a soft ping for Seeing, two
quick pulses for the team powers - or a short, dull buzz if the game won't
(no Force left, still waiting, nothing to heal; the team powers are felt
whenever you cast them in a team game - your game can't tell whether a
teammate near you needed one). Cast Protect, Absorb, Rage or Seeing again
while it's going and it's turned off (a soft release), as in the game -
though not in the second and a half after one of them, Speed or Mind Trick
starts: the game won't then (the dull buzz). Readying Drain with your palm
turned up close in by you? Pull the trigger before Hold Time - kept still
there longer, it's Absorb, if that's yours. Places are measured from your
eyes the way your head faces - as players held their hands: your chest 14
to 44 cm below your eyes, from 10 cm behind them (look down at your hand
and your eyes go over it) to 20 cm in front; your face 12 to 35 cm in
front of them; a palm turned up 14 to 62 cm below them, from 20 cm behind
to 25 cm in front; your temple 8 to 22 cm out to your Force hand's side
(your hand beside your headset); over your head at least 20 cm above them.
Your palm turned up 30 degrees or more is the belly's, not the chest's -
and with it the trigger is Drain, wherever you are but over your head. A
hand already settled on your chest stays on it till the palm's a little
past 30 degrees (held still there, Heal); one settled at your belly stays
there till it's back down a little under. A hand held over your head never
Grips; nor does one held still in a place of yours.
And, moved so (Body Gestures too):
  Mind Trick       wave it across in front of you, side to side: 20 cm
                   or more within half a second, anywhere from 15 cm
                   above your eyes down to your chest (35 cm below
                   them: at your chin is fine), up to 55 cm in front of
                   them (your arm near straight is fine) but within 45
                   somewhere as it goes, and not within half a second
                   of your arm held out still further than that
                   (aiming - for Grip, say - then swept across isn't
                   waving; squeeze afresh with your hand brought in, 40
                   cm or nearer, and it's forgotten), going in or out
                   no more than 10 cm and up or down no more than 20,
                   your palm out ahead (the way you face) as it goes
                   across - in toward the middle, it's a wave once it's
                   8 cm past it, as you face and as you faced halfway
                   across (bringing your hand in to your face from your
                   side, for Protect, isn't waving, your head turning
                   or not; your head following your hand, wave further)
                   - your hand itself moving across (turning your head
                   isn't waving, nor is turning round or walking, the
                   hand still)
  Speed            swing it down and back past your hip, fast: from your
                   side at your waist or above (no more than 25 cm in
                   front of your eyes: a hand held out in front, lowered,
                   isn't a swing), 25 cm or more, all within 0.4
                   seconds, going back as fast as a Push (Thrust Speed),
                   to 8 cm or more behind your eyes and below your chest
Like a place's, a motion's power comes only first thing in a squeeze, and
spends it. A light flutter says Mind Trick's cast, one sharp kick Speed -
or the dull buzz if the game won't (no Force left; Mind Trick with your
hand busy - for a second after a trick, say - a swing going or a flag
carried). Cast either again while it's going and it's turned off (the soft
release), as Protect is - and, as with it, not in the second and a half
after one of them starts (after a level 1 trick of a player the game turns
it off from a second on, though your hand still gets the dull buzz till
the second and a half's up). Wave at once: your hand held still before
your face first, as long as Hold Time, is Protect - and bring it in to
your face for Protect, not across past it: across past the middle, it's a
wave. A thrust that may be a motion waits a moment for it: with Speed
yours, a thrust back and down, low by your side, is Speed if it's the
swing; with Mind Trick yours, a thrust or a yank across in front of your
face or chest is Mind Trick if it's the wave (one straight from your arm
held out aiming can't be: it's the Push or the Pull at once).
If not - your hand slows down, leaves where the motion goes, or a third of
a second passes (out of sight of the headset a moment meanwhile, it waits
on), or you pull the trigger or let go - it's the Push or the Pull it was,
the way it went, a moment late. On a server running this build, a level 1
Mind Trick goes at whoever your hand waved across - level from your eyes
toward your hand halfway across (however high or low you wave), onto
someone within 20 degrees of that - and from a quick squeeze or a key,
where your hand points (within 10 degrees); at nobody there it does
nothing (where you look, the game would hold your weapon and your hand a
second for a trick at the floor or a wall). Levels 2 and 3 trick everyone
round where you look, as in the game. On other servers, every trick goes
where you look.
The VR log (cg_vrLog) says where your hand was in each place - where it
was held still close in by you but in none of them, and where it was as
you pulled the trigger close in for Lightning or Drain, with how far your
head was tipped down - which helps fitting the places to you; and where it
went each time it moved 15 cm or more with the Force grip held, nothing
held down - from where to where, from your eyes, how long it took, how
fast it went at most (from your head) and how your palm was turned then -
which helps fitting the motions to you.
While a Grip holds someone, or Lightning or Drain is going, a thrust or a
yank does nothing (as in the game) - and after a Push, a Pull or the
trigger, let go and squeeze again to Grip. Squeeze the Force grip first,
then the trigger: pulled first, or both at once in a fist, the trigger
does what it always does (alt-attack; with the saber out, throws it). Each
power is as the game has it - your level, its cost, its reach - and the
controller tells you what happens: a light buzz as you reach out, a thump
as you Push and a tug as you Pull (when the game does them), a strain
while you Grip someone, a crackle with Lightning, a steady pull with
Drain. Holding your hand out still before a yank grips instead of pulling:
pull in one go - and before the trigger, it grips them first (the trigger
then lets go for Lightning or Drain, or a place's dark twin): for
Lightning at once, pull the trigger before your hand settles. A hand
holding a saber (two sabers, or both hands on one) holds it: its grip
does what it always did. Force Jump is still A held.
On a server running this build ("vrForce 2" in its server info) the Force
comes out of your hand: Push and Pull go the way you thrust or yanked,
Grip, Lightning and Drain where your hand points - where the controller
points, or, your hand held up where you see it, where your hand is as you
see it: put it over them. Whoever's near either of those, anywhere on them
(head to foot), within 15 degrees for Grip and 10 for Lightning and Drain,
is whom the power goes straight at - someone it works on, in its reach,
the one nearest (once it's on someone it stays on them till someone else
is clearly nearer; never onto, or off, someone cloaked or hidden from you
by a mind trick, unless your Seeing shows them); nobody near, it goes
where the controller points. Everyone on this build sees your Lightning
and Drain go from your hand to them. While you hold the Force grip, your
hand held out to Grip (reaching out, the palm not turned up), and your
Grip could catch someone (not after a Push, a Pull or the trigger in that
squeeze - squeeze again - nor in the three seconds after a Grip ends),
whoever it would catch glows (Aim Glow), and the controller ticks as it
lands on someone new (glow or no glow). Nobody the Grip couldn't hold
glows - someone you can't see from where you stand (over a low wall,
say), or high over you with your hand off to their side - and from your
hand it won't catch them at all (the game would let go of them at once,
your Force spent and the wait begun). Once you hold someone, the Grip
follows your hand along whichever of the two lines holds them. Grip from
your hand reaches a quarter further than the game's (320 units: about 9 m,
7.5 m before). Grip by Gaze: with a headset that tracks your eyes - the
Steam Frame does, through SteamVR - your Grip catches whoever you look at
instead, wherever on them you look (within 4 degrees far off, or a hand's
breadth off their side close in), with your hand held out their way: the
controller, or your hand as you see it, within 25 degrees of them side to
side (up or down doesn't matter - someone on a ledge high over your hand
can be caught by looking up at them). Glance from one to another and the
glow and the tick follow your eyes; a blink keeps it where it was, and
once it's on someone it stays on them till your eyes are clearly on
someone else. Looking at nobody (or at someone it couldn't catch: too
far, out of sight of your hand, cloaked), it goes as above, where your
hand points. Only the Grip: Lightning and Drain still go where your hand
points, Push and Pull the way it moves. Your eyes pick whom - nothing
about where you look is sent anywhere but the Grip's own aim at them, as
your hand's would be. Turn it off under VR Force (Grip by Gaze), or
vr_eyeTracking 0 to stop the game asking for your eyes at all (a restart
then to turn it back on); vr_status says what the headset gives (where
you're looking, from where your head faces). A server running an earlier
build ("vrForce 1") takes your Force from your hand as well, but there it
goes where the controller points, and nobody glows (nor does Grip by Gaze
work there). On other servers the gestures still work, but every power
aims where your head faces (with a gun out, where it points), as in the
normal game - and a Grip that's caught nobody, held on through a Push or a
Pull, can still catch whom your head faces after it. The Force Gestures,
Thrust Speed, Aim Glow, Grip Moves and Grip by Gaze settings are under VR
Force (above).
Whoever your Grip holds moves with your hand, on a server running this
build (Grip Moves, as it comes) - as if on the end of a long stick your
hand swings. At level 3, sweep your hand round and they swing round you,
raise or lower it and they rise or sink, pull it back from them (in to
your chest, say) and they come closer, push it toward them and they go
further: about a third of a metre of your hand takes them from 2 m away
to 8 m (a push or a pull doesn't swing them; a move more across the way
to them than toward or away from them is a sweep, wherever your hand
is), and never further from you than the Grip reaches (or than you
caught them). Level 2 only lifts and lowers them - they stay where you
caught them, any move of your hand up or down lifts or lowers them (not
out of the Grip's reach: caught at its very edge, as high as you are,
they can't be lifted), and you still point at them to hold them. Walls,
floors and ceilings stop them as they would anyone, and nobody goes
faster than the game's own level 3 floats them. Let go of the Force grip
with your hand moving and they fly on the way you were moving them -
thrown out to the 8 m limit (or as far as the Grip reaches), in to the
2 m one, or up to the top, with your hand still going, they fly on past
it - up off the ground as a Push lifts whoever it shoves (a swoosh in
the controller says so; falls hurt as they always do, and one that kills
them is yours); let go with your hand still and they drop where they
are - carried along as you run, they keep going with you, and if you're
the one knocked or flung away as the Grip ends, they aren't thrown.
Turning your head doesn't move them; turning with the stick - snap or
smooth - swings them round with you, and walking, leaning, crouching or
stepping takes them along. If your controller loses tracking for a
moment, they stay where you last put them, and when it's back they move
on from there. While you hold the Force grip, your body doesn't lean in
to reach further (a reach right out falls a little short). The strain in
the controller gets heavier the faster you move them, and a VR player
you move about sees their Comfort Vignette (if they use it) as for any
other motion. Level 1 holds them as the game does, and so do Grips on
each other that come back round to you (yours on someone gripping you,
or on someone whose Grip holds someone gripping you). Grip Moves: No, or
a server with g_vrGripMove 0, gives the Grip from your hand as before:
lifted at level 2, and at level 3 floated to just in front of you where
your hand points.

Push and Pull at level 1 do more on a server running this build, for
everyone there (VR or not). With nothing on the line you thrust or yanked
along (or look along) - or only a wall - they go at whoever's nearest it
within 30 degrees, as levels 2 and 3 take in everyone near it; someone or
something on the line itself is still whom it's at, as in the normal
game. They shove half again as hard as the normal game's level 1 (three
quarters as hard as level 2). And someone standing with level 1 of that
power of their own (a Push against your Push, a Pull against your Pull)
only halves it, instead of stopping it dead; moving, they don't resist at
all, and a higher level still stops it, moving or not. In the normal game,
level 1 only reaches whoever's right on that line, and anyone standing
with that power of their own stops it.

PLAYING WITH OTHERS: everyone who runs this build - in a headset or not -
sees a VR player as they really move, in a game hosted with this build:
  * their body faces where theirs does, their head turns, nods and tilts
    where they look, and their arms and hands are where their real ones
    are, fingers round whatever they hold: the saber along their real
    blade (which is what their blows are judged by), in whichever hand
    and wherever along the hilt they hold it, reversed if they hold it so,
    both hands on the hilt when they hold it with both, a gun where they
    hold it (the normal game draws a left-handed player's saber and gun in
    the right hand, as the game animates it)
  * they stay upright through flips and rolls, as they do in their headset,
    and crouch when they crouch in mid-air
  * cg_vrOthers 0 shows them with the game's animations instead.
Players without VR - this build's desktop copy (below), or the normal game
- fight the normal way, and block automatically as in the normal game:
against your swing that is their guard raised into its path (as bots do),
so it has to meet your blade, and a feint gets past it. With the normal
game they see VR players' animated characters.
Blades are judged as you saw them (lag compensation): your game shows the
others where the server had them a moment ago, and your moves reach it a
moment later still (20-60 ms on a LAN, more online), so your blade meets
their blade and their body - a player's, a bot's, an NPC's - where they
were when you saw them, and their cut on you waits
for your moves of that moment - if your blade met that swing of theirs
first, or cut them down first, the cut never lands. Bolts too: your blade
meets them where you saw them, and one that hits something near you
waits for your moves of that moment. (Between two VR players, blades
meet where the server has them - with realistic sabers, where either of
them saw them, so a VR player's cut on another waits for the other's
moves too. Server setting g_vrSaberUnlag 0 turns it off.)

VOICE CHAT: talk to the players near you, and hear them from where they
are - louder near, quieter further off, from the side they're on, their
lips moving as they talk. It works in games hosted with this build, for
everyone running it (in a headset or not). Set it up in Setup > Sound, in
the main menu or in game (left menu button, Setup, Sound), under the sound
settings:
  Voice Chat          on or off
  Voice Chat Volume   how loud the others are
  Microphone          click the one you talk into (the green one is in
                      use; "System default" is the one Windows uses). A
                      Quest's own microphone, over Link or Air Link, is
                      "Headset Microphone (Oculus Virtual Audio Device)".
  Input Mode          Voice Activity: you're heard when you speak.
                      Push to Talk: only while +voice is held - put it on
                      a button first, e.g. the left stick click:
                      bind AUX24 +voice   (that button walks otherwise)
  Voice Activation    how loud you are now: the bar turns green when you'd
                      be heard, and you're heard when it goes past the
                      orange mark. Click or drag along the bar to move the
                      mark (just above the bar's level when you're quiet).
  Mic Boost           if the others say you're too quiet
Everyone within about 45 m hears you (sv_voiceRange 1600 game units);
spectators hear the players near them (or near whoever they follow) and
other spectators. Console: voice_mics and voice_mic <number> list and pick
microphones; voice_mute <name or number> silences someone (voice_unmute
<name>, or voice_unmute all). If others hear themselves echo, the headset's
speakers are reaching its microphone: raise the orange mark, or use
headphones. Your settings: cl_voice, cl_voiceVolume, cl_voiceMic,
cl_voiceMode, cl_voiceThreshold, cl_voiceGain. Hosting: sv_voiceChat 0
turns it off on your server; sv_voiceRange 0 lets everyone hear everyone.

STREAM CAMERA: to record or stream, the game's window on the PC can show a
camera instead of what you see: its picture is the window's shape and
fills it (Desktop View on or off), and your headset shows what it always
does. Two of them - on the wheel's Camera ring (down and to the right),
the Camera menu there, or the console's vrcam:
  Handheld   a camera you hold, as in VRChat: it comes out half a metre in
             front of you, looking the way you face, its screen toward you.
             Put an empty hand on it (a tick says it's there) and squeeze
             the grip: it moves and turns with your hand, steadied a little.
             Let go and it stays where it is - in the world, or (Come with
             me) where it is round you as you move and turn. Look at me
             turns it to keep you in its picture. Its screen, on its back,
             shows what it sees. Only you see it, in your headset; it isn't
             in its own picture. Camera: here brings it back in front of
             you; turning the camera off puts it away.
  Body cam   rides with you, for the action: over your shoulder (your gun
             hand's), behind you, on your chest looking ahead, or out in
             front looking back at you - Body cam picked again goes to the
             next. It's steadied, so it doesn't shake with every turn of
             your head: small turns it leaves be, and when you turn
             further it swings round after you, keeping you where you
             were in its picture, then settles in behind you. A wall
             behind you brings it in at once - first beside your head,
             still over your shoulder; only with no room there either
             right to your head, which is then left off its picture - and
             it goes back out slowly.
Both see you as others do: your character whole, head and all (it turns
as yours does with Body Bends on), your gun in its hand, the AT-ST or the
swoop you're on - and none of what's only for your eyes (the aim dot,
holster markers, the HUD, a cockpit round you). The Camera menu: which
camera; the handheld one's field of view (65 degrees), whether it stays
put or comes with you, Look at me, Bring it here; where the body cam
rides, how far out (1.5 m) and its field of view (85); how much both are
steadied; and whether the view's drawn every frame or every other one
(lighter on the PC, the window less smooth). It's drawn once the headset
has its pictures, so it doesn't hold them up, but it's one more view of
the scene each frame. To record or stream it, capture the game's window
(OBS: Window Capture). Console: vrcam (off, handheld, body cam, off... in
turn), vrcam hand, vrcam body, vrcam off, vrcam here, vrcam menu.

Hosting: start a game from the menu the way you do with bots; your PC is
then the server. Others connect with  connect <your address>  in the
console (Shift+~); for players over the internet forward UDP port 29070 to
your PC. To see VR players as they move, the others need this build too:
give them this whole OpenJK-VR folder (it goes in their own GameData
folder, as above). A server that runs on its own, for others to join
whenever (on this PC or a rented Linux server): "Launch OpenJK VR
Server.bat", see README-SERVER.txt. Such a server takes each player's
commands - chat, what the menus ask for - five at once, then one more a
second, against floods (sv_floodProtectBurst, sv_floodProtect); one sent
sooner is dropped, and you're told. What this build asks by itself
(roleplay's cards, a remembered login) waits till the server has room for
it after what it sent before, so it leaves room for yours. A game you host
from the menu takes them all.

Duels: the Duel game type is the simplest way to fight one at a time. In
Free For All you can also challenge someone to a private duel the Jedi
way: salute them. Hold your lit blade upright close in front of your face,
in one hand, and keep it there while you look at them. A light tick says
it's being read as a salute (move if you didn't mean one), and a moment
later the challenge goes out, felt in that hand. When someone challenges
you, you feel it in both hands and see who: accept by saluting them back
within 10 seconds (5 on other servers). Both sabers go off, and on again
two seconds later, when the duel starts. From then on nobody else can hurt
either of you, nor can you hurt them, until one of you is down or you're
far apart. On a server of this build any number of duels go on at once,
and bots accept a challenge. To challenge someone else, lower the blade
and salute them (a few seconds after the last). Players without VR use
engage_duel (look at them, press it); you can put it on a button too, e.g.
the left stick click:  bind AUX24 engage_duel  (that button walks
otherwise). cg_vrDuelSalute 0 turns the salute off.

The wheel: hold Y, push the right stick toward a slot and let go of Y (a
quick press of Y still picks the next Force power):
  up     Say...       the chat line, with the headset's keyboard
  up and Force        pick a Force power for the Force grip's quick squeeze
  right               - the ones you know but Push, Pull, Grip, Lightning
                      and Drain (Heal, Speed, Protect, Absorb, Mind Trick,
                      Seeing, Rage, the team powers): a quick squeeze uses
                      it (see THE FORCE; not while you spectate)
  right  Poses        sit (on a chair or a bench: stand with your back to
                      it first), kneel, lie down, sit cross-legged
  down   Companions   orders to your companions (see COMPANIONS, under
                      ROLEPLAY)
  down   Camera       the stream camera (see STREAM CAMERA): handheld (out:
  and                 brought back in front of you), body cam (on: its
  right               next place), off, Look at me, Come with me, the
                      Camera menu
  left   Roleplay     read the bio of whom you look at, challenge them to a
                      duel, give up (when you're down), the Roleplay menu
                      (roleplay on or off: you log in there either way -
                      see ROLEPLAY)
  down   Console      the console, with the headset's keyboard to type in
  and                 it; either stick scrolls it, Close (or B) shuts it
  left                (its commands and settings: see below)
Rest on Force, Poses or Roleplay a moment and its ring opens: push toward
what you want there and let go of Y (Back, up and to the left, goes back;
let go with the stick in the middle and nothing happens). A stick already
pushed as the wheel or a ring comes up picks nothing till it moves off
that slot. What can't be done now is greyed out, and the line under the
wheel says why. Without the headset, hold P (or O or I, whichever was free
the first time: bind <key> +posewheel for another), move the mouse toward
a slot and let go (Escape: none).

Poses: your character goes down into it and your view with it, to its
eyes; your head and arms stay yours, so you can still talk with your
hands, and the body stays facing the way it went down while you look
about. Moving, jumping, crouching, attacking or using the Force gets you
up again (healing you can do sat) - so does lighting your saber, which a
pose puts away - and in the wheel the pose you're in reads "Stand up".
Everyone sees it, players without VR too. In the console: pose sit, pose
cross, pose kneel, pose lie, pose stand.

ROLEPLAY: on a server with roleplay switched on (its owner switches it on
and off at any time, no map change: g_rp 1 - or set Roleplay on Create
game when you host), you play characters of your own. Open the Roleplay
menu - the ROLEPLAY tab under the in-game menu's bar, or Roleplay menu on
the wheel's Roleplay ring - and make an account (a name for it and a
password, twice). Then make a character there: a name no one else on the
server has, and in the Editor its faction (Heroes, Villains or Neutral), a
one-line description and a bio. While roleplay is on, everyone sees your
character's name instead of yours, and what you wear while you play it
(model, saber and skin colours, chosen in the game's own player menu)
stays with that character. An account keeps up to 5 characters (the
server's g_rpCharacters). Switching characters respawns you, so it waits
until you're out of a duel and haven't been hurt for 10 s. With roleplay
off the game plays as before, and nothing is lost.
  FORCE POWERS: each character keeps its own, as it keeps its look: what
you set in the game's Force menu while you play it (rank, side and
powers) is that character's, so switching from your Jedi to your Sith
switches your powers too, and your own setup comes back when you log out,
delete the one you play or roleplay goes off. The Editor's Force line
shows its side (Light or Dark), and Force Powers beside it opens the Force
menu. Powers set there, or that come with logging in or out, take hold
where you stand once you're out of a fight - as switching characters
waits: out of a duel, not down, not carrying a flag or riding anything,
neither hurt nor hurting anyone for 10 s (in Duel, Power Duel and Siege,
out of the round) - or as you respawn. One that would give you a saber or
take yours (saber offence or none) respawns you then instead, as
switching characters does, and no more often (with roleplay off, it waits
for your next respawn). One the server would cut down to its rank waits
for you to set it anew in the Force menu - a respawn before then cuts it
down and sends you to spectate to set it (unless the server puts you
straight back in), as the game always has. In play, you're told when your
powers wait. A character made before characters kept their powers takes
yours the first time you play it. The server still holds every setup to
its own rank and rules. An older OpenJK VR, or this one on an older
server, keeps one setup for everything, as the game always has.
  GREY JEDI AND FORCE MASTERS: where the server's owner allows them (the
Server page's Grey Jedi and Force Masters rows), a character can be more
than Light or Dark. A Grey Jedi has powers from both sides, bought with
the same points as anyone's - at Jedi Master that's 100, and one whole
side at level 3 already costs 156, so a Grey Jedi still has to choose. In
the Force menu, Grey comes after Light and Dark; with it, the dark side's
powers show on the left under a heading, the light side's where they
always are, nothing dimmed. Either any character may be Grey, or only
those an admin picks. A Force Master has every power at level 3, with
nothing to spend; only an admin makes one. Its Force menu shows every
power at 3 and changes nothing - the setup you had is kept for when it's
put back. Where a character may not be Grey (any more), its Grey setup
counts as the side most of its points are on (those on powers the server
has): the Force menu says so and dims the other side's powers, and its
powers are set once you pick Light or Dark. You're told as what your
character may be changes, and its powers follow - where you stand once
you're out of a fight, or as you respawn. The Editor's Force line says
Grey or Force Master too. On Force-aligned teams everyone plays their
team's side, Grey or not, and the Force menu opened there makes a setup
that side's - a Grey one too. A Grey Jedi may take either Enlightenment
pickup. The wheel's Force ring has room for seven
powers and Back: with more (a Grey Jedi's, a Force Master's), the first
six and More >, where the rest are (Force > goes back). An older OpenJK VR
doesn't offer Grey; on it a Grey character counts as the side most of
its points are on.
  Your password never leaves your PC: the game makes a key of it and logs
in with that. Remember me keeps the key (never the password) and logs you
in on that server by itself next time; Log out forgets it. A forgotten
password: the server's owner can give you a temporary one. Logging in
works with roleplay off too (it changes nothing else then, but an
admin's cheats): the ROLEPLAY tab and the wheel's Roleplay menu open the
menu then as well.
  Talk (the chat key, or Say... on the wheel) reaches only the players
within about 15 m (the server's g_rpTalkRange), and shows over your head
in a speech bubble for 6 s;  /me draws his saber  shows as "* Kael draws
his saber". The team chat key, or /ooc <text>, goes to everyone, out of
character, under your own name. Commands work typed into the chat line
too.
  Look at someone playing a character - within 4 m, with your own saber
off or fists out - for half a second, and their card shows: name, faction
and description. Their bio: Read their bio on the wheel's Roleplay ring,
or the menu's People page (everyone here, with their faction and
description).
  Down, not dead (Free For All and Team FFA, unless the server's owner turns
it off: g_rpDowned): playing a character, when your health runs out you go
down where you stand instead of dying - flat on your back, sabers off,
able to talk but not to move, fight, switch weapons or use the Force - and
nothing harms you there. Someone of your faction gets you up: from close
by (a few steps) they look at you - or aim at you - and hold use (in the
headset, the right grip) for 3 seconds, and you're up with 25 health; a
bar fills for both of you as they do. Or you give up: hold attack (in the
headset, either trigger - whatever's in your hands, or nothing) for 1.5 s
- a press made after going down - or Give up on the wheel's Roleplay ring,
or /kill; you die as you would have (the kill is whoever put you down's)
and respawn; going to spectate, or to another team, while you're down is
giving up too. A map's own hazards still kill, down or not - a door's bump
or a breath of water is borne, but not much more: a pit, water (lying in
it, a hand's depth drowns you in about 16 s unless someone gets you up),
lava and slime, crushers, kill zones, lasers, fire, lightning, things of
the map's blowing up. A duel's loser goes down. Bots, players not playing
a character, and anyone riding a vehicle, at a gun or in a monster's jaws
die as ever. While you're down your character stays as it is: no logging
in or out, switching, deleting or changing faction.
  NPCs take sides: the light side's (Jedi, rebels) are with the Heroes and
go after Villains, the dark side's (Sith, stormtroopers, mercenaries) are
with the Villains and go after Heroes; Neutral characters are left alone -
until they attack an NPC, whose side then fights back for the rest of that
life. Nobody's NPCs, turrets or sentries harm someone who's down, and the
crosshair shows your side's NPCs as friends. Monsters are monsters.
  Admins: the server's owner can make an account an admin (rcon: rp admin
<account> on). Logged in to it - roleplay on or off - your cheats work on
that server even with its cheats off, for you alone, and each one goes in
its log; not while you're down. An Admin button shows at the top of the
Roleplay menu (only to you): its page lists every NPC and vehicle the
game has - Find narrows it - and Spawn puts the one picked in front of
you, on the side its Faction says: From its NPC file, Heroes (the light
side: beside Heroes, after Villains), Villains (the dark side), Neutral
(leaves everyone be till they attack it) or Creature (after everyone) -
so a custom NPC can be whichever you need (it comes as its file has it,
its weapon and all, then takes that side - a walker, a fighting droid or
a howler keeping its own ways; the crosshair shows a hero or a villain as
a friend or a foe; a vehicle takes none; one that doesn't come, the
page says why - the server's NPC files are what count, and it reads every
one, NPC packs and all; a pack's trooper of the Reborn's or the Jedi's
class with a gun of its file's fights as a gunner, as in the original
game - not as a Jedi, putting out a saber it hasn't, over and over); Kill my NPCs (the ones you
spawned there), Kill all NPCs; God mode, No-clip and No target, each
saying whether it's on; Give all; All Force
Powers (every power at level 3 till you change them or the map changes:
give forcepowers). On the People page, with someone picked, an admin
sees what their character is and makes it a Grey Jedi, a Force Master or
Normal again (logged like a cheat; rp force <player> grey|master|normal;
it stays so till an admin or the owner changes it). The console cheats
work too (npc spawn <name> [<tag>] [light | dark | neutral | creature],
god, noclip...). Nobody else is shown who's
an admin; logging out ends your god mode, no-clip, no target and All
Force Powers.
Only the server's owner makes admins - at its console, or by rcon with
its rcon password (on a game you host from your PC, you're the server:
your Server page does it straight away - and rcon reaches it too while
your game has an rcon password, such as one you typed on that page for
another server; its Admins says so). A player typing rp admin is turned
away, and the server's log says who tried.
  INVASIONS: an admin (roleplay on or off) sends waves of NPCs at the
players - Invasions... on the Admin page (on a server that has them):
Invaders - Reborn, Stormtroopers, Rebels, Jedi, or an NPC type by name
(any the server has but a vehicle, or - its Faction its file's - a droid
or civilian, who'd fight nobody) - and, on a server that takes them, up
to two more NPC types (and:, a row each, Nobody else leaving it out), each
mixed in with the others in every wave (How many: Mixed - the default:
In a wave shared evenly among the mixed ones) or so many of it every
wave (How many: 1 to 32 a wave, besides); Faction (From its NPC file, Heroes,
Villains or Creatures: their side, whatever their file says - a custom
NPC as either army); Waves (1 to 20, or till you stop it); In a wave; Up
at once (32 at most, every invasion's together); Next wave (once one's
beaten, or on a timer - 5 s at least) and Waiting; Start, Stop all - and
how each invasion on is going. The page starts at 4 waves of 6 Reborn, 16
up at once, the next 20 s after one's beaten; an invasion's NPC types are
all of one side - its Faction (or their files', if they share one). Whom
they go after is their side's (their Faction): with roleplay on,
the dark side's (Reborn, troopers) go after Heroes and the light side's
(Rebels, Jedi) after Villains, creatures after everyone - and nobody goes
after someone who's down or in a duel (though a rancor grabs whoever's in
its reach); with roleplay off, and for anyone playing no character and
bots, the dark side's go after everyone and the light side's fight on the
players' side. One invasion a side at once, so Rebels can come to the
Heroes' aid as Reborn come at them; companions go after whoever goes after
their player. Each comes out 17.5 to 30 m from a player it's after (12.5
to 16.3 m where there's no room so far off), out of everyone's sight, where
it can walk to them - in sight only where there's nowhere out of it, and
8 to 11 m off only where nowhere further will do (a saber or a creature
rather in sight, or near, where it can walk to them than out of sight
where it can't), a big one (a rancor) only where there's room for it.
Each of an invasion's for you is looked for from further round you than
its last for you (its first, behind you), a ring further out or in: they
come from all round you, near and far, not one after another behind you -
in sight, where it must be, the least in your sight first. With nobody it's after here, it comes out by someone
else and waits; with nobody to fight for a minute (and the other side's
invasion not on), the invasion's over - with nobody in the game at all,
it waits.
Everyone sees each wave come, and the end, on their screen. One that's
stuck or lost far off is brought out again somewhere better, out of
sight; bodies go after 10 s (16 at most lie about), and any still up 2
minutes after the last wave's all out. Not in Duel, Power Duel or Siege.
  WARS: on a server that has them, the Invasion part's Mode: War sets
factions of NPCs on each other where you stand - two of the Heroes, the
Villains and the Creatures, or all three. Each has its own lineup, as an
invasion's (Lineup of picks whose rows you see: Heroes:, Villains:,
Creatures:, each with up to two more and How many; Not in the war leaves
one out - the page starts at Rebels against Stormtroopers), and the first
line says what war they make. Waves, In a wave, Up at once, Next wave and
Waiting are each side's. Start war: each side comes in from its own way
round you - one you're not of ahead of you, yours (if it's in) last, behind
you - 12.5 to 20 m off where it can (nearer where there's no room), out of
everyone's sight where it can and where it can walk straight to you. Each
side's NPCs are on their side whatever their NPC files say, and fight
every other side's. The war is theirs: a player their side fights (by
faction, as an invasion's), a companion or any other NPC they take on only
up close (about 5.5 m - and, once they're after them, until they're about
12.5 m off) or once that one has hurt one of them (that NPC's for 15 s,
wherever they are) - so you can stand by and watch, or step in. A side's
next wave comes as Next wave says (reinforcements,
each side's own); a side whose last wave's beaten is out of the war; the
last side standing wins - everyone's told, and its NPCs go 15 s on (the
last of them all beaten at once: nobody wins). Stop war calls it off (Stop
all, in Invasion mode, ends it and every invasion; stopping one of its
sides' invasions calls it off too). One war at once; an invasion of a side
that isn't in it can go on beside it, one of a side that is can't. Not in
Duel, Power Duel or Siege.
Typed, or by rcon: rp invasion start <who> [waves <0-50, 0 till it's
stopped>] [per <1-32>] [cap <1-32>] [cleared <seconds> | every <5
seconds or more>] [side dark | light | creatures] (<who>: up to 4 NPC types
or presets, a comma between - reborn,stormtroopers - each mixed in, or so
many a wave after a colon: reborn:2,jedi); rp invasion stop [all
| dark | light | creatures | <who>] (villains and heroes say a side too);
rp invasion (how they're going); rp war start <side> <who> <side> <who>
[<side> <who>] [the settings as rp invasion start's] (side: light, dark,
creatures - heroes, villains; by rcon, at <client>: where they stand); rp
war stop; rp war (how it's going). Pick NPC types whose models are
the game's own: one a mod adds can crash the games of players who don't
have it, as spawning one would.
  COMPANIONS: each of your characters keeps up to 6 NPCs of its own. Make
them in the Profile menu's Companions page (COMPANIONS at the bottom of
the game's player menu, or Companions on the Roleplay menu's Editor
page); it shows the companions of the character you play. New makes one:
a name (up to 32 letters - shown over its head when you look at it, and
on its card), what it fights as (the game's NPCs that are people: Jedi,
Reborn, troopers, officers, mercenaries... - Find narrows the list; no
droids, beasts or vehicles), and its look: as its type comes, one of the
player models (on the server), or a custom character made as your own is
(species, colour, head, torso, legs). The preview shows it as it'll look.
Save sends it to the server, which says if it won't do. Tick up to 2 to
come out with you (Comes out); Change and Delete (asked first) the one
picked.
  While roleplay is on and you play that character, the ticked ones come
out a moment after you spawn, and go when you die, spectate, log out,
switch characters or roleplay goes off. They're on your side: they fight
for your faction, and you and they can't hurt one another (nor turn the
Force on one another), nor your teammates and theirs in a team game. Not
in Duel, Power Duel or Siege.
  Orders - the wheel's Companions ring (down): Follow me (they walk with
you and don't fight), Formation (behind you, beside you, or an escort:
one ahead and one behind - each choice the next), Attack (whoever you're
looking at), Defend me (they fight whoever hurts you or them, or goes
after you: what they do unordered), Hold here, Come to me (to you at once,
every 10 s at most - it also calls back one knocked out whose wait is
over), Pose with me (once they're at their spots they take your pose: you
sit, they sit on the floor). Look at one of them as you let go and the
order is that one's alone. What can't be ordered now is greyed, and says
why.
  They keep their spots - 1.5 m behind you side by side, 1.2 m beside, 2 m
ahead and behind - turning with you once you've turned past 45 degrees for
a second; where the way to you isn't straight they follow your trail
(round corners and pillars, up and down stairs), in single file where
there's no room for two (the one nearer you along the way takes the nearer
place), and step round anyone in their way - someone standing on a spot,
they stop by them. With nowhere behind you (your back to a wall) they wait
near you, or come your way. Stuck for 5 s (a second at the foot of a lift
you went up), more than 80 m away, or where your trail can't be walked (a
lift, a train, a jump up a ledge, lava), they come to just behind you -
you in mid-air, to just behind where you left the ground. They keep out of
lava and slime, and slow down at an edge rather than walk off it. They
fight no further than 30 m from you (5 m from where they hold - one with
a gun or thermals still takes on anyone up to 30 m off). One with a gun
and no clear shot (you, your other companion, a pillar or a doorway's
side in the way) steps aside till it has one, or goes after its enemy,
inside those limits (a rocket never nearer than 5.5 m); it backs you up in
a saber fight, fires the disruptor without sniping, and opens fire within
2 s, a villain's too. Thermals are lobbed to burst at their target's
feet, never within 5 m of the thrower (fists for anyone that near); fists
and a baton go up to their enemy and hit. One that can't get at its enemy
(a wall, a ledge or lava in the way) gives up after 2 s and comes back,
leaving them be for 5 s, or till they come at you. Of several after you,
they take on the one nearest you first. When you're down, one of yours (one
not fighting, if there is one) comes to you and gets you up (3 s by you), as
someone of your side would - brought to you if it's more than 40 m off, or
your trail's cut on its way to you.
  A companion whose health runs out is knocked out: it lies there 10 s,
then goes, and can come again 2 minutes later (Come to me, or your next
life) - the page shows the wait. One put away hurt (unticked, or changed)
comes back as hurt for 2 minutes. The server's owner sets how many come
out with each player and on the whole server, and whether they may look
like player models; a level near its limits holds them back for a while,
and says so. A companion in a look of its own looks itself only to
players running this build who have its model; anyone here without it
sees it as the NPC type it fights as, and every other game - the normal
game, other mods, an older OpenJK VR - is sent it as that type (a
Cultist_Saber companion in a custom model is a Cultist_Saber to them, in
the colours you gave it where that model takes colours; its body too when
it's knocked out). Nobody's game goes down drawing a model it hasn't got:
without that type's model either - or any NPC's, on any server - you see
a stand-in (a Jedi, a trooper or a rebel). A player of another game who
has the server's models can see companions' own looks too, by typing
/setu rpmodels 1 in their console (see README-SERVER.txt); you needn't.
  A companion in a look of its own sounds like it, too, wherever you see
it in that look: it cries out, falls and dies as a player of that model
does (the model's sounds.cfg; the game's own man's or woman's voice for
what it hasn't got), and says what the game's NPC of that character says
in a fight, chasing someone or as a Jedi (the NPC whose model it is, else
whose voice its sounds are) - lines that character hasn't got, it doesn't
say, rather than say them in the voice of the type it fights as. In its
type's own model, or seen as its type, it sounds as its type does.
Without the headset, the same wheel (hold P) and the same page.
  Roleplay needs this build on the server and on your PC: an older OpenJK
VR on a server with this one is told to update, and can't play a
character there.
  The menu's other pages: Chat & cards (speech bubbles, cards and Remember
me on or off: cg_rpBubbles, cg_rpCards, cg_rpRemember), Help, and Server,
for the owner: roleplay on or off, characters per account, how far talk
reaches, whether running out of health downs players and Saber physics
(Standard, or Realistic: realistic sabers, under SABER COMBAT) - straight
into a game you host; on your own server, after typing its rcon password
into the page (it shows the server's settings as they are). Its
Companions: how many come out with each player (none, 1 or 2), how many on
the server at once, and whether they may look like player models. Its
Admins makes an account an admin, or not (the console shows the server's
answer).
  In the console (Shift+~):  new <account> <password>,  login <account>
<password>,  logout,  changepassword <old> <new>,  bio (of whom you look
at), and  rp  for your characters: rp new <name>, rp play <name or
number>, rp faction heroes|villains|neutral, rp desc <text>, rp bio
<text>, rp delete <name>, rp giveup (down); rp look <player> shows anyone's
card; rpcomp list (your character's companions), rpcomp order follow|
formation|attack|defend|hold|come|pose (bind one to a key, if you like:
bind F1 rpcomp order come). A password
typed in the console shows as *s and isn't kept in its history (one with a
; or // in it goes in quotes; one with a " in it can only be typed in the
menu), and a line that would cut a password short doesn't run.

Watching yourself: "Launch OpenJK Desktop.bat" starts the same game
without the headset (also for friends without VR). It keeps its own
settings (Documents\My Games\OpenJK-VR-Desktop), so it never changes your
VR setup, and its own logs (logs\Desktop). Start the VR game first and
host, then in the desktop copy:
  name Watcher           (so the two of you aren't both "Padawan")
  connect 127.0.0.1      (not "localhost": that only reaches the same copy)
  team s                 (spectate)
then click to follow the next player (jump stops following). With a saber
out you see them from behind; with a gun type  cg_thirdPerson 1.

Playing on a monitor (the desktop copy, or vr_enabled 0): Setup > Video has
  Display Mode       Windowed, Fullscreen, or Borderless Window (a window
                     covering the screen, with no edges: switching away
                     from the game is instant)
  Video Mode         Desktop (your monitor's own resolution - best with a
                     borderless window), every resolution your monitor
                     has (widescreen and ultrawide too), or Custom
  Custom Resolution  the size Custom is: click it and type one, e.g.
                     2560x1080
then Apply Changes. On a widescreen the HUD and menus keep their shape
(r_aspectCorrect2D 1; 0 stretches them across the screen as the original
game did), and you see more to the sides rather than less above and below
(cg_fovAspectAdjust 1, at your cg_fov). In the console: r_mode -2 is the
desktop's resolution, r_mode -1 uses r_customwidth and r_customheight,
r_fullscreen 1 is fullscreen, r_noborder 1 (with r_fullscreen 0) a
borderless window - then vid_restart.
With more than one monitor the game opens on the one it was on last time,
where it was (fullscreen too: move the window to the monitor you want, then
choose Fullscreen). The picture always fills the window, on a monitor with
other Windows scaling (125%, 150%) too - the window keeps its resolution -
and a window at the Desktop resolution takes the resolution of the monitor
it's moved to (the game restarts its display for that, once you've let go of
it). vid_xpos and vid_ypos are where it was.
Brightness (Setup > Video, r_gamma) is drawn into the game's own picture
(r_gammaShaders 1), so it never changes the rest of your screen and
switching away from the game (Alt+Tab) leaves your desktop as it is;
r_gammaShaders 0 (then vid_restart) sets it on the monitor itself, as the
original game did. A borderless window is an ordinary window to Windows,
not one in true fullscreen, so switching away and back doesn't flash the
screen black; the taskbar still stays behind it (r_noborderPopup 1, then
vid_restart: as before).

LOGS for working out what feels off (both on by default):
  games.log    (g_vrSaberLog 1, games you host) every swing - how fast,
               which weight, one or two hands - every cut and clash, every
               knockdown (how hard the blow was, and what it needed),
               every bot swing your blade stopped, every touch of blades,
               every guard raised against you (bots, players without VR),
               every cut on you your blade stopped as you saw it
               ("blocked"), and every bolt your blade deflected
               ("deflect": whose, your Saber Defense, what became of it)
  vrdebug.log  (cg_vrLog 1) your two-handed holds (of sabers and guns:
               where your other hand took hold, why it let go, how long
               it held a gun and how far round it turned it), swings,
               clashes, the animation and fingers of the hand holding the
               saber, every 2 s how your arms are drawn ("arms:" - each
               elbow's height, how your real wrist is bent and your
               forearm turned against the arm drawn, and the shoulder),
               and every 10 s how smoothly the game arrives ("net:" -
               snapshots a second, ping, and how often others had to
               stand still because the next snapshot was late)
Both are in the logs folder inside OpenJK-VR, next to the launchers (the
desktop game's in logs\Desktop, the server's in logs\Server), so each copy
of the game you have keeps its own. Where the game can't write in its own
folder (installed in Program Files) they're in
Documents\My Games\OpenJK-VR\base, as they used to be. To put them
elsewhere:  "Launch OpenJK VR.bat" +set fs_logpath "D:\jka logs"  (or ""
for Documents).

The controller buttons are ordinary keys named AUX16-AUX27, so you can
rebind them in the console, e.g.  bind AUX23 force_throw
  AUX16 right trigger   AUX20 A   AUX24 left stick click
  AUX17 left trigger    AUX21 B   AUX25 right stick click
  AUX18 right grip      AUX22 X   AUX26 right stick up
  AUX19 left grip       AUX23 Y   AUX27 right stick down

Console (Shift+~; in the headset, Console on the wheel) commands:
  vr_recenter        re-centre your position and the menu screen
  vr_setHeight       your eyes' height above the floor becomes your height
                     (stand up straight)
  vr_status          print headset / runtime information


SETTINGS (console cvars, saved automatically)
---------------------------------------------
(The ones for turning, moving, your view, the HUD, the menu screen, guns'
aim, the resolution and the Force gestures are in Setup > Controls too: VR
MOVEMENT, VR VIEW AND VR FORCE, above.)
  vr_enabled 1           0 = desktop mode (then: vid_restart); the VR
                         launcher always starts in VR (for desktop mode
                         use "Launch OpenJK Desktop.bat")
  vr_resolutionScale 1   eye resolution vs. headset recommendation (vid_restart)
  vr_worldScale 34       game units per metre (bigger = world feels smaller)
  vr_positional 1        camera follows your head movement
  vr_positionalMax 0.25  ...up to this many metres
  vr_hudFov 50           HUD size (vertical degrees)
  vr_hudDepth 3          HUD distance (metres)
  vr_hudWrist 0          1 = the HUD's status on your wrist (THE HUD ON YOUR
                         WRIST)
  vr_menuDistance 3      menu screen distance (metres)
  vr_menuHeight 2.2      menu screen height (metres)
  vr_headAim 1           0 = aim with the mouse only; head just looks around
  vr_mirror 1            show the left eye in the desktop window
  cg_vrCam 0             the stream camera in the desktop window instead:
                         1 handheld, 2 the body cam (STREAM CAMERA)
  cg_vrCamFov 65         the handheld camera's field of view (degrees)
  cg_vrCamFollow 0       1 = the handheld camera, let go of, comes with you
  cg_vrCamLookAt 0       1 = ...and turns to keep you in its picture
  cg_vrBodyCam 0         the body cam: 0 over your shoulder, 1 behind you,
                         2 on your chest, 3 facing you
  cg_vrBodyCamDist 1.5   ...how far out (metres)
  cg_vrBodyCamFov 85     ...its field of view (degrees)
  cg_vrCamSmooth 0.5     how much the camera's steadied (0 not at all - 1)
  cg_vrCamRate 1         2 = its view drawn every other frame (lighter).
                         Drawing it is the frame drawn once more: on a
                         heavy map, if that makes your headset's frames
                         come late, it's drawn every 2nd, 3rd or 4th
                         frame till they come on time again (the VR log
                         says when)
  vr_handAim 1           0 = guns aim with your head too
  vr_turnMode 0          0 = snap turn, 1 = smooth turn
  vr_turnAngle 45        snap turn angle
  vr_turnSpeed 180       smooth turn speed (degrees per second)
  vr_snapFade 0          1 = snap turns dip the view to dark (Snap Fade)
  vr_vignette 0          Comfort Vignette: 1 = low, 2 = medium, 3 = high
  vr_moveDirection 0     1 = move where the hand holding the moving stick
                         points
  vr_swapSticks 0        1 = move with the right stick, turn and switch
                         weapon with the left (their clicks swap too)
  vr_deadzone 0.2        thumbstick deadzone
  vr_seated 0            1 = Play Seated: your head as you sit is at your
                         height (taken at Recenter)
  vr_height 0            how high your eyes are, standing, in metres above
                         the floor (vr_setHeight measures it; 0 = not known)
  vr_realCrouch 1        your head below 70% of vr_height crouches you
  cg_vrAimDot 1          the floating crosshair (cg_vrAimDotSize to resize)
  cg_vrCockpit 1         0 = drive an AT-ST from behind it, as the game has
                         it, not from its cockpit (AN AT-ST'S COCKPIT)
  cg_vrSeat 1            0 = ride a swoop or a tauntaun from behind it, as
                         the game has it, not from its seat (A SWOOP'S
                         SEAT, A TAUNTAUN'S SADDLE)
  cg_vrGunX/Y/Z 0        nudge the gun in your hand (forward/left/up units)
  cg_vrWorldGun 1        0 = hold the old first-person gun models instead
  vr_gunPitch 0          tilt the gun (and its aim) in your hand, + = up
  cg_vrBody 1            0 = no body in first person (classic view)
  cg_vrBodyArms 1        0 = body without tracked arms (animated arms)
  cg_vrOthers 1          0 = other VR players animated as in the normal
                         game (not as they really move)
  cg_vrBodyBack 4        how far (units) the body stands behind your eyes;
                         smaller = closer to you, but you may see the neck
                         when looking straight down (the server's told it
                         too: where your neck is, for your Grip)
  cg_vrBodyTwist 45      how far you can turn your head before the torso
                         follows (degrees; with Body Bends, the chest -
                         up to 70, the furthest the neck turns - the hips
                         another 30 after it)
  cg_vrBodyBend 1        0 = your body (and other VR players', as you see
                         them) stays upright, moved whole under the head
                         (Setup, VR: Body Bends)
  cg_vrHandX/Y/Z 0       nudge an empty hand or the saber hilt on the
                         controller (forward/inward/up units); a gun's
                         grip follows cg_vrGunX/Y/Z
  cg_vrHandPitch 0       tilt an empty hand on the controller (degrees)
  cg_vrHandYaw 25        how your hand lies round the controller: its
                         knuckles turned toward the thumb from square
                         across the grip (degrees) - a fist runs from the
                         heel of the hand out past the index finger's
                         knuckle. Your elbows and forearms are worked out
                         from your hand as it lies; taken as square (0, as
                         before), your wrists read as bent hard toward the
                         little finger and the arms twisted about to ease
                         them
  cg_vrBodyWrist 1       0 = stiff wrists (the forearm turns the hand)
  cg_vrSaber 1           0 = saber in third person, as in the stock game
  cg_vrSaberPitch 0      tilt the blade forward from your fist (degrees;
                         not a saber passed over from the other hand: it
                         stays at the angle it lay at as you passed it)
  cg_vrSaberSolid 1      0 = blades pass through each other (the game
                         still stops them where they met); not on a
                         server with realistic sabers
  cg_vrSaberShow 1       0 = your cuts' and clashes' sound and sparks wait
                         for the server's word on them (a moment later
                         online), as in the stock game (with realistic
                         sabers, a cut on a VR player always does)
  cg_vrTwoHand 1         0 = the left grip never takes hold of the hilt
  cg_vrFingers 1         0 = your character's fingers as the animation
                         has them (Setup, VR: Finger Tracking)
  vr_gripPress 0.85      how far a grip must be squeezed for Use and the
                         Force (0.6 to 0.95; Setup, VR: Grip Press) - a
                         lighter squeeze only closes your fingers
  vr_fingerJoints 1      your fingers from their joints, where the runtime
                         tracks them (see YOUR FINGERS): 1 = with SteamVR
                         (the Index's and the Steam Frame's controllers
                         sense each finger), 2 = with any runtime, 0 =
                         never (0 at startup, the runtime isn't asked for
                         them: turning it on takes a restart)
  vr_forceGestures 1     your Force hand's gestures: 1 = while the Force
                         grip's held, 2 = Push and Pull with an open hand
                         too, 0 = off (the Force grip uses the power picked)
  vr_forceThrust 1.6     how fast a thrust or yank must be for Push and
                         Pull, or a swing for Speed (metres a second, 0.8
                         to 3)
  vr_forceBody 1         0 = no places or motions: your Force hand held
                         still by your body (or its trigger there), waved
                         or swung casts nothing (Setup, Controls, VR Force:
                         Body Gestures)
  vr_forceHold 0.4       how long your Force hand must stay still in a place
                         for its power (seconds, 0.3 to 0.8; Setup,
                         Controls, VR Force: Hold Time)
  cg_vrForceGlow 1       0 = no glow on whom your Grip's aimed at (the tick
                         as it lands on someone still comes; Setup,
                         Controls, VR Force: Aim Glow)
  cg_vrGripMove 1        0 = whom your Grip holds doesn't move with your
                         hand: lifted at level 2, floated in front of you
                         at level 3 (Setup, Controls, VR Force: Grip Moves)
  cg_vrGripGaze 1        0 = your Grip catches whom your hand points at,
                         not whoever you look at (eye tracking; Setup,
                         Controls, VR Force: Grip by Gaze)
  vr_eyeTracking 1       0 = the game doesn't ask the runtime where your
                         eyes look at all (Grip by Gaze off; 0 as the game
                         starts, turning it back on takes a restart)
  cg_vrHaptics 1         how strong the controllers' vibration is (0 off,
                         up to 2; Setup, VR: Vibration)
  cg_vrSaberWeight 1     how heavy the saber feels as you swing it (the
                         vibration of its weight: 0 none, up to 2; Setup,
                         VR: Saber Weight)
  cg_vrSaberInertia 1    how much a blade's weight holds it back as you
                         swing it (0 = none: exactly where the controller
                         points it; up to 3; Setup, VR: Saber Inertia)
  cg_vrLog 1             0 = don't write vrdebug.log
  cg_vrTwoHandLever 0.7  how much the line between your hands steers a
                         two-handed blade when they are far apart
                         (0 = only your wrists, 1 = only the line)
  cg_vrBodyDebug 0       1 = log what the body found on your model,
                         2 = also log how exactly the hand grips the gun,
                         3 = also show the body's own copy of the gun

On first start the VR build turns off view bobbing (cg_bobPitch/Roll/Up);
the camera dip on landing is also skipped in the headset.
Settings and downloads live in Documents\My Games\OpenJK-VR, separate from
regular OpenJK; logs in the logs folder here (LOGS, above).

Camera: guns, the lightsaber and force powers are first person. The game
itself switches to a third-person camera (behind your character) with fists
out, in saber locks, while knocked down, in vehicles (but an AT-ST's cockpit
and a swoop's seat), on emplaced guns, while watching another player and
when dead.
Head tracking still works there: you look around from the third-person
camera. "cg_thirdPerson 1" gives third person all the time.


KNOWN LIMITATIONS
-----------------
  * The AT-ST's cockpit: its hatch doesn't open, and your hands in it are
    plain gloves. Its ground screen is drawn from what the AT-ST does, not
    a real camera; its legs show one armour between them, as the game has
    it. Only the AT-ST has one.
  * A swoop's seat: its bars are where a rider's hands would be, not taken
    from the swoop's model, so they may sit a little off the bars it draws
    - and those don't turn (the model doesn't turn them); the trigger goes
    or doesn't (no half throttle). A tauntaun's reins are plain straps; a
    flick is told from how fast your hands snap down, so a slow one
    doesn't count (the log's "ride:" lines say how fast each one was).
    Other vehicles you ride from behind, as ever. From a seat, players of
    the normal game see your arm only with your saber in your hand, the
    body sat as the game sits a rider holding one out (its other arm only
    roughly toward the bars or reins), turned as the swoop or tauntaun
    faces.
  * Shots start at your gun's muzzle only on servers running this build
    (and games hosted with it); elsewhere they start at your eye (they go
    exactly where the aim dot shows either way). Round a corner, the
    muzzle fires only while your character's eyes can see your hand with
    room round it (about 12 cm each way): a gun held round a corner
    blind, or poked through a gap narrower than about 24 cm, fires from
    your eye. Your game doesn't see a portable shield (or the few
    breakable things only shots stop): with one in the way of your gun
    the shot leaves from your eye, while the aim dot is still traced
    from the barrel.
  * Other players see your real arms and head only in games hosted with
    this build, and only if they run it too (in a headset or not);
    elsewhere they see an animated character facing where your gun
    points. In games hosted with this build, players of the normal game
    see your saber where you hold it, in a fist, and your arms reaching
    it, the body above the legs held in one of the game's poses (the
    Server page's "Non-VR players see"). That body stands upright where
    the game's stands, so if you lean or crouch further, its arm reaches
    only as far as it can (the saber drawn along yours, nearer the body);
    a saber in your left hand is held in its right, across the body; a
    second saber goes to your other hand, but only roughly along your
    blade; its head faces the way your body does; and someone following
    you as a spectator sees the game's stance.
  * Online, other players' arms and blades are drawn a little behind where
    the server has them (the same delay as everyone's movement). Your
    blade is judged as you saw them (see PLAYING WITH OTHERS), but someone
    else's cut on you lands only once your moves for that moment are in -
    a moment later on their screen; with much lag (over a quarter second)
    it lands anyway. Between two VR players blades meet where the server
    has them (with realistic sabers, as either of them saw them), so those
    blocks are the most exact with a low ping.
  * Solid blades stop only your own blade. Another player's blade is drawn
    where they had it a moment ago; one swung fast into yours can pass
    through it on your screen (it stopped on yours in their game, or the
    server parried it). With realistic sabers another VR player's blade
    rests on yours on your screen too, but a bot's, or the blade of a
    player without VR, goes as the game animates it: swung fast into
    yours, it can still pass through it on your screen (the server
    parried it).
  * Demos recorded with this build in games hosted with it (record, or
    the server's svrecord / sv_autoDemo of players running it) keep the VR
    bodies, so they play back in this build only (the normal game and
    older builds stop at the first one).
  * The game picks your leg animation from the gun's direction, so with
    the gun pointed far to the side of where you walk, the legs may strafe.
  * If your real arm reaches much further than the character's, the hand
    stops at full stretch while the gun stays in your real hand.
  * On normal servers saber hits and blocks still come from the game's
    swing animations; your real blade only counts on servers running this
    build.
  * Saber combat: the disruptor's beam is still blocked automatically; no
    saber locks or disarming while you hold the saber in VR; a clash, a
    cut or a bolt going off your blade shows a moment after it happens (it
    comes back from the game's server); custom sabers with more than two
    blades only fight with the first two.
  * A bolt your blade sends back goes on from the moment it met the blade
    as you saw it: with lag, the others - and whoever fired it - see it
    jump a little way along its new way, and one held near you can be
    seen hanging in the air for a moment first. With lag, a bolt turned by
    something else before your moves of that moment came in (another
    blade, a Force Push) can't be met where it was before that.
  * Guns are held in your gun hand only (the right; the left,
    left-handed); only sabers can be held with both hands.
  * The Force: whom your Grip moves goes where your hand takes them as the
    server sees your hand - with lag, a moment behind it. Your shoulders
    aren't tracked: the game puts them where your body faces as it
    follows your head, so turning your body round (not with the stick)
    swings whom you hold a little more or less than you turned, depending
    where your arm points. The server has your head where your body's
    eyes are drawn, so as the game's animation bobs them - walking,
    landing - whom you hold far out bobs a little with them. A push or a
    pull is told from a sweep by which way your hand moves - toward whom
    you hold, back from them, or across - not by where your arm points:
    a swing of your arm that takes your hand mostly toward them (up from
    hanging at your side, or up at someone held high above you) pushes
    them on rather than swinging them. With your hand right by your
    shoulder, a small move of it swings them further than the same move
    with your arm out.
    Only the Force grip's hand is the Force hand: with your saber in that
    hand (and the other one empty), there's none (switch vr_leftHanded).
  * Fingers: the game's skeleton moves three fingers a hand - the thumb,
    the index finger, and the other three together (as far as yours are
    closed on average: a middle finger raised alone doesn't show) - and
    each follows only what your controller, or the runtime's tracking of
    your joints, can tell (see YOUR FINGERS).
  * Body Bends: the body bends only standing still (moving, the game's
    animation has it), takes no steps (its feet pivot as it turns round),
    can't stand taller than the model stands or crouch lower than the
    view follows you, and blades meet the server's upright body, not the
    bent one (see BODY BENDS).
  * Holsters: on a model with a cape or a jetpack, what hangs on your back
    (and a hilt at the hip) can sink into it, and long hair or lekku can
    cover a shoulder's; a hilt can touch the leg in some of the game's
    poses (a run, a crouch). Others with the normal game see nothing
    hanging on you.
  * Mirrors show your character without a head (it is hidden for your view).
  * Full-screen 2D effects (damage flash, fades, scope overlay) only cover
    the HUD rectangle.
  * The HUD on your wrist is drawn over everything in front of it - your
    other hand can't cover it.
  * Things near the edge of your view can pop in (the game culls with its
    own, narrower field of view).
  * Name tags and the third-person dynamic crosshair are drawn at the
    game's field of view and may not line up with the 3D scene.
  * On emplaced guns and vehicles the game limits how far you can turn;
    head yaw beyond that limit is ignored.
  * Video recording (/video) records black frames in VR: capture the
    window instead (the stream camera, or Desktop View).
  * The stream camera: while a menu's open in the headset, the window
    shows it, not the camera. The handheld camera's screen is a frame
    behind what it sees. Your character's head turns as yours does only
    with Body Bends on (else it faces the way your body does).
  * Voice chat works only in games hosted with this build (others don't
    pass voices on), between players running it. There's no echo
    cancelling: in a game where you hear others through speakers next to
    your microphone, use headphones or raise the voice activation mark.
    On a Sound page a menu mod has filled up, the voice chat settings are
    behind a "Voice Chat Settings..." button there (where EAX was).
  * Mods that ship their own client DLL (cgame) need an x86_64 build of it;
    servers running server-side mods (JA+, base, etc.) work.
  * rd-vanilla only (the experimental rend2 renderer has no VR support).


HOW IT WORKS (for modders)
--------------------------
VR lives in the engine (openjk.x86_64.exe), the renderer
(rd-vanilla_x86_64.dll) and the client game module (base\cgamex86_64.dll,
for the gun in your hand and your body). It works on ordinary servers.
Servers running this build (base\jampgamex86_64.dll and the engine) also
fight with the VR player's real blades: the client sends the blade poses
with every usercmd (clc_moveVR, only to servers whose systeminfo has
sv_vrx), and the game module sweeps them for cuts and clashes. The dedicated
server (openjkded.x86_64.exe) is the same server code and game module, with
no client. Source files:

  codemp/client/cl_vr.cpp      OpenXR session, frame loop, tracking, aim,
                               controllers, menu pointer; the Comfort
                               Vignette and Snap Fade, drawn over each
                               eye's finished picture (VR_DrawComfort);
                               your height, Play Seated and Real Crouch
                               (VR_HeightFrame, VR_PlaceEyes; the cgame
                               says where the game's eyes are each frame:
                               cg_view.c CG_VR_ReportEyes)
  codemp/qcommon/vr_public.h   state the engine shares with the cgame
  codemp/rd-common/tr_vr.h     state shared with the renderer
  codemp/rd-vanilla/tr_scene.cpp   per-eye camera, HUD placement
  codemp/rd-vanilla/tr_main.cpp    asymmetric per-eye projection
  codemp/cgame/cg_vr.c         hands, aim dot
  codemp/game/g_vrgun.c        shots from a VR player's gun barrel, the
                               server's side: the gun as their avatar holds
                               it, its world model's "*flash" (the rule both
                               sides go by: game/bg_vrgun.h; the aim dot's
                               side: cgame/cg_vr.c, cg_weapons.c, and
                               cg_vrbody.c CG_VR_AvatarGun - your avatar's
                               gun hand as the server's told it)
  codemp/cgame/cg_vrwrist.c    the HUD on your wrist: the status drawn for
                               it, once more after the left eye (the
                               renderer draws it into its own picture:
                               vrRenderState_t.wristPass; the engine draws
                               that into both eyes' where your wrist is:
                               cl_vr.cpp VR_WristFrame, VR_DrawWristInEye)
  codemp/cgame/cg_vrbody.c     your body: placement, facing, arm IK; the
                               blade's weight and solid blades; the blade
                               poses sent to the server, haptics
  codemp/qcommon/vr_net.h      blade poses on the wire, and the avatar
                               (VR_POSE_PROTOCOL 7: its head and fingers,
                               its Force hand; a Push's or Pull's way)
  codemp/qcommon/vr_fingers.h  your fingers from what the controllers feel
  codemp/qcommon/vr_force.h    the Force hand's gestures (the engine's:
                               client/cl_vr.cpp makes the game's inputs)
  codemp/cgame/cg_vrforce.c    the Force hand, the player's side: its feel,
                               its effects, the wheel's Force ring
  codemp/game/g_vrforce.c      the Force aimed from the hand, on the server
  codemp/game/g_vrsaber.c      physical saber combat on the server
  codemp/game/bg_vrsaber.h     how heavy a blade feels, and the share of
                               its cut speeds that makes up for it
  codemp/ui/ui_vrsetup.c       the VR page of Setup (base\ui\vr_setup.menu)
  codemp/ui/ui_vrcontrols.c    VR Movement, VR View and VR Force in Setup >
                               Controls (base\ui\vr_controls.menu)
  codemp/cgame/cg_vrholster.c  holsters, the player's side: where they hang
                               on the model, taking out, putting away,
                               swapping, two sabers, everyone's hilts
  codemp/game/g_vrholster.c    holsters, the server's side (shared rules:
                               game/bg_vrholster.h, bg_pmove.c, bg_saber.c)
  codemp/cgame/cg_vrwall.c     hanging on to walls and climbing, your side:
                               where a squeeze takes hold, how fast your
                               hands move you (the engine sends it in your
                               commands: cl_vr.cpp VR_SetClimb)
  codemp/game/g_vrwall.c       ...the server's side: whose grip it takes
                               (the rules both go by: bg_pmove.c
                               PM_VRWallGrip, PM_VRClimb)
  codemp/cgame/cg_vrwalker.c   an AT-ST's cockpit, the driver's side: where
                               it is, its yoke, the view and aim from it,
                               what its screens show (the engine's:
                               cl_vr.cpp VR_SetCockpit, VR_SetCockpitScreens)
  codemp/game/g_vrwalker.c     ...the server's side: whose yoke drives it
                               (the rules both go by: game/bg_vrwalker.h;
                               WalkerNPC.c turns it, g_weapon.c aims it) -
                               and whose bars steer a swoop
  codemp/cgame/cg_vrride.c     a swoop's or a tauntaun's seat, the rider's
                               side: the riding pose measured, the view from
                               it, the bars, the reins, the triggers, a
                               weapon in one hand, the footfalls (the
                               engine's: the cockpit's, cl_vr.cpp
                               VR_SetCockpit - and on a seat, aiming with
                               your hand, your saber lit by the game's
                               switch; the rules both go by:
                               game/bg_vrride.h - SpeederNPC.c and
                               AnimalNPC.c turn it, bg_pmove.c keeps your
                               view from tipping it and the game's mounted
                               swings from taking a side from the bars,
                               g_weapon.c fires a rider's gun where it
                               points; your body sat there: cg_vrbody.c;
                               your saber arm for the other builds:
                               game/g_vrarms.c)
  codemp/rd-vanilla/tr_vratst.cpp  ...its models, pictures and shaders,
                               built in (the models made by
                               vr/atst/make_cockpit.py from the study's
                               vr/atst/cockpit.json; the pictures drawn by
                               tr_vratst_art.cpp), and its screens drawn
                               afresh as they change
  codemp/client/cl_voice.cpp   voice chat: microphone, Opus, sending,
                               receiving (clc_voice / svc_voice, only with
                               servers whose systeminfo has sv_voice)
  codemp/client/snd_voice.cpp  voices played from where the players are
  codemp/server/sv_client.cpp  the server passing voices on to those near
  codemp/ui/ui_vrvoice.c       the voice chat settings (base\ui\vr_voice.menu)
  codemp/client/cl_vrkeyboard.cpp  the headset's keyboard
  codemp/cgame/cg_vrpose.c     the wheel (poses: game/bg_vrpose.c)
  codemp/game/g_vrrp.c         roleplay, the server's side: the switch,
                               accounts, logins, characters, chat, admins
                               (g_cmds.c asks it whether a cheat runs)
  codemp/cgame/cg_vrrp.c       roleplay, the player's side: logging in,
                               speech bubbles, cards, the Admin page's cheats
  codemp/game/g_vrdown.c       roleplay: down, not dead; NPCs taking sides
  codemp/cgame/cg_vrdown.c     being down, getting someone up: the panel,
                               the prompts, Give up
  codemp/game/g_vrcomp.c       roleplay: companions, the server's side -
                               coming out, following, orders, fighting
  codemp/cgame/cg_vrcomp.c     companions, the player's side: the wheel's
                               orders, whose they are, stand-in models,
                               their looks' voices
  codemp/game/bg_vrcomp.c      what a companion may fight as and look like
  codemp/game/bg_vrcrypt.c     SHA-256, HMAC and PBKDF2 for the logins
  codemp/ui/ui_vrrp.c          the Roleplay menu (base\ui\vr_rp.menu)
  codemp/ui/ui_vrcomp.c        the Companions menu (base\ui\vr_comp.menu)
  shared/sdl/sdl_window.cpp    session creation after the GL context
  vr/build-win64.sh            how these binaries were built
  vr/build-linux-server.sh     the Linux dedicated server (vr/server/)

The arm IK re-aims the upper arm and forearm with Ghoul2 bone overrides
after the game's animation, and turns the hand at the wrist with a new
engine bone transform (G2API_SetBoneVRTransform), so any model on the
_humanoid skeleton works. cg_vrBodyDebug 1 prints what the solver's
self-checks find on your model.

Build (Linux, cross-compiling for Windows with llvm-mingw):  vr/build-win64.sh
Build (Windows, Visual Studio 2022): run CreateVisualStudio2022Projects.bat,
build the "openjk.x86_64" project (x64, Release), and copy
lib/openxr/bin/x64/libopenxr_loader.dll next to the exe.


CREDITS
-------
OpenJK VR was made by Haloexe, developed with Claude (Anthropic). It stands
on the work of many others:

  * OpenJK (https://github.com/JACoders/OpenJK) by the JACoders and every
    OpenJK contributor: the engine and game code this is built on (GPLv2).
  * Raven Software, who made Jedi Academy and released its source code under
    the GPLv2, and id Software, whose id Tech 3 (Quake III Arena) engine it
    grew from.
  * Team Beef (DrBeef, Baggyg and Bummser) for JKXR, their VR port of Jedi
    Outcast and Jedi Academy (https://github.com/Team-Beef-Studios/JKXR,
    GPLv2; lead programmer DrBeef, additional development by MuadDib and
    BaggyG). OpenJK VR's OpenXR session, swapchain and frame handling started
    from JKXR's TBXR_Common.cpp, and its floating screen for menus, the
    console and loading follows JKXR's VR_UseScreenLayer. JKXR showed what
    Jedi Knight can be in VR, with a motion-controlled lightsaber, guns in
    your hands and the game's menus in a headset, and this multiplayer
    version follows its lead. Support them: https://www.patreon.com/teambeef
  * The Khronos Group for the OpenXR SDK. Its headers and loader are
    "Apache-2.0 OR MIT", used here under MIT (LICENSE-OpenXR-loader.txt);
    the loader includes JsonCpp by Baptiste Lepilleur and the JsonCpp
    Authors.
  * Opus by Xiph.Org, Skype, Jean-Marc Valin, Timothy B. Terriberry, Koen Vos
    and the other Opus authors, for voice chat (BSD, LICENSE-Opus.txt).
  * The libraries that come with OpenJK: SDL2 (Sam Lantinga and the SDL
    contributors), zlib (Jean-loup Gailly and Mark Adler), minizip (Gilles
    Vollant), libpng (Cosmin Truta and the libpng authors), libjpeg (the
    Independent JPEG Group) and gsl-lite (Martin Moene). This software is
    based in part on the work of the Independent JPEG Group.
  * llvm-mingw by Martin Storsjö, with LLVM and mingw-w64, which builds the
    Windows version.

Licence: GPLv2 (LICENSE-OpenJK-GPLv2.txt), like OpenJK and JKXR. Jedi
Academy's own files are not included: you need the game. This is a fan
project, not made, distributed or supported by Activision, Raven Software,
Lucasfilm or Disney. Star Wars, Jedi and Jedi Knight are trademarks of
Lucasfilm Ltd. and Disney.
