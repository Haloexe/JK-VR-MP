/*
===========================================================================
OpenJK VR (multiplayer) - riding a swoop or a tauntaun from its seat, in
VR: your game's side (the rules the server goes by too: bg_vrride.h,
g_vrwalker.c; an AT-ST's cockpit, which this seat is made like:
cg_vrwalker.c).

Riding a swoop or a tauntaun in VR on a server that lets you ("vrRide 1" in
its serverinfo), Seat on (cg_vrSeat):
- you sit on it, where its rider sits: your view's from your rider's eyes
  as the game's riding pose has them (CG_VRR_Pose: measured on your rider
  as your game draws it there, else on a copy of your model, else guessed -
  the log says why) - just ahead of them, as your body's eyes are just
  behind yours on foot (cg_vrBodyBack) - not from behind. Your VR body sits
  there as the game sits its rider (cg_vrbody.c: its riding pose, sat still
  in your view - not leaning, hunching for a boost or swinging - facing the
  way it faces, its arms on your hands), moved as your head moves, as on
  foot: its eyes just behind yours, its head never in your view. Your body
  not drawn (cg_vrBody off, a gun aimed with your head), you aren't drawn
  in your view at all (only in mirrors), your hands gloves. The swoop or
  the tauntaun is under you.
- the seat goes where it goes, as it faces - not as it banks or tips over
  the ground, nor as its saddle sways - and only as it rises and falls, that
  smoothed: its bobbing, its stride, its bumps and landings
  (VRR_RISE_SECONDS; never more than VRR_RISE_SLACK behind it).
- the way you face as you sit down is its front (and as you Recenter): your
  view turns as it turns, and else only with your head (the engine's side:
  ext.VR_SetCockpit, as in an AT-ST's cockpit).
- a swoop's bars are where your rider's hands hold them in that pose, if
  they hold them in front of it, one each side (the game's own riding poses
  don't, as measured: its swoop rider's hands are together at the middle,
  its tauntaun rider holds the reins in one hand) - else as a bike's, ahead
  of your rider's eyes and well below them, either side (vrrGripFromEyes):
  squeeze a grip with an empty hand at one to take hold of it (it holds on
  till your hand opens well, not as your squeeze eases: VR_GRAB_HOLDS), and
  turn them as a bike's to steer - holding one, push it forward or pull it
  back.
  Turned all the way they turn it as fast as the game turns it at all at
  that speed (bg_vrride.h); standing, it doesn't turn, as in the game. The
  right trigger speeds it up, the left one brakes it, then backs it up
  (both: it brakes) - a hand's holding no weapon; A boosts it - your saber
  off or no weapon out, as the game has it.
- a tauntaun's reins are where your rider's hands hold them if they hold
  one each, else where a swoop's bars would be: take hold the same way, an
  empty hand. Pull one toward you to turn that way (holding them in one
  hand: move it left or right); flick them - a snap of your hands down - to
  walk on, and again to run; pull both toward you for a step slower each
  time, and hold them there, stopped, to back up. A: its sprint. Pulled all
  the way a rein turns it as sharply as the game turns it at that speed,
  and standing it turns slowly on the spot.
- holding neither grip or rein, the turning stick steers it too; the moving
  stick speeds it up and brakes it (a swoop: the triggers not pressed; a
  tauntaun: pushed part way, a walk), whatever the hands said.
- a weapon in one hand, the other rides it: a hand holding your saber or a
  gun holds neither bars nor reins (one holding them lets go as it takes
  one) - with holsters (cg_vrholster.c) a hand free of them takes your
  saber from your hip as on foot. Its trigger's the weapon's: a gun fires
  where it points (on a seat the engine aims with your hand: cl_vr.cpp),
  your saber lights and goes out (by the game's switch: the game lights
  none by its attack on a vehicle) and you swing it as you will, cutting as
  on foot (g_vrsaber.c) - everyone else sees your arm where it is: this
  build's games your body, the others four of its bones (g_vrarms.c). The
  game's own mounted swings and side shots aren't yours: your sideways move
  is the bars' turn.
- either grip squeezed away from the bars or reins (not holding your saber
  by its grip), held a moment, gets you off: one press of Use (the
  engine's, as in the cockpit).
- your hands drawn as gloves, a swoop's are on its bars, holding them; a
  tauntaun's reins are two straps from your hands to its head - and you
  feel it: on a swoop, a hum in the hands on the bars that rises with its
  speed, a kick as it boosts; on a tauntaun its footfalls, harder at a run,
  and a tick as a flick or a pull takes; on either a jolt as it lands.
On a server without it (or Seat off) you ride it as the game has it,
watching from behind: it turns toward where you look - as you do out of
VR, always. Your game says it goes by these rules to every server ("vrr 1"
in your userinfo), VR or not: the server takes the bars and reins from no
other game.

This file is part of the OpenJK source code and is licensed under the GNU
General Public License version 2, like the rest of OpenJK.
===========================================================================
*/

#include "cg_local.h"
#include "ghoul2/G2.h"
#include "game/bg_vrride.h"

#define VRR_RISE_SECONDS	0.2f	// how the seat rises and falls, smoothed this much (a time constant)...
#define VRR_RISE_SLACK		6.0f	// ...never more than this behind it (units: some 18 cm - it rises or falls further, the view with it)
#define VRR_RISE_JUMP		64.0f	// it's this far from it in a frame: taken there at once (a teleport, respawning)
#define VRR_GRIP_REACH		4.5f	// a hand this near a grip of the bars (units: some 13 cm) takes hold of it as its grip's squeezed...
#define VRR_GRIP_LEAVE		12.0f	// ...and lets go of it this far from it (else as it's let go of)
#define VRR_BARS_FULL		25.0f	// the bars turned this far (degrees) turn it all the way
#define VRR_DEAD			0.12f	// under this much of all the way, not at all (the hands aren't still)
#define VRR_STICK_DEAD		0.15f	// the moving stick: under this much, not at all
#define VRR_WORD_MS			100		// zones said this lately are still offered
#define VRR_MEASURE_RETRY	500		// ms: the riding pose not to be measured - tried again this much later
#define VRR_MEASURE_AGAIN	1500	// ms after sitting down it's measured once more (your model settled on it)
#define VRR_BODY_FRESH		200		// your rider as drawn (CG_VR_RideRiderEyes): measured on it only told this lately
#define VRR_EYES_LOW		8.0f	// a riding pose's eyes this far over the seat at least: a rider's (a small one's too)
#define VRR_HOLD_AHEAD		2.0f	// a riding pose's hands hold bars or reins in front of it: each this far ahead of its eyes at least...
#define VRR_HOLD_BELOW		8.0f	// ...this far below them at least...
#define VRR_HOLD_REACH		30.0f	// ...no further from them than this (units: some 90 cm)...
#define VRR_HOLD_APART		8.0f	// ...one each side, this far apart at least...
#define VRR_HOLD_EVEN		6.0f	// ...and even: as far ahead and as high as each other, either side of its eyes alike, to this
#define VRR_HUM_IDLE		0.04f	// the hum in a hand on the bars: standing...
#define VRR_HUM_FAST		0.14f	// ...at its top speed (and more, boosting)
#define VRR_HUM_GRAIN		0.35f
#define VRR_LAND_SPEED		150.0f	// coming down faster than this (units a second) as it lands: a jolt...
#define VRR_LAND_HARD		700.0f	// ...as hard as it gets this fast
#define VRR_EYES_AHEAD		12.0f	// your view ahead of your rider's eyes (cg_vrBodyBack) no further than this (units)
#define VRR_EYES_EASE		0.25f	// your view eased to your rider's eyes as they're measured (a time constant, seconds): not jumping
#define VRR_WEAPON_MS		500		// which hand's trigger is a weapon's, as said this lately (the engine's goes by it as long)

// a tauntaun's reins
#define VRR_REIN_REACH		6.0f	// a hand this near where its rein's held (units) takes hold of it as its grip's squeezed...
#define VRR_REIN_LEAVE		24.0f	// ...and lets go of it this far from where it took hold (a rein's only so long)
#define VRR_REIN_TURN		5.0f	// one rein pulled this much further toward you than the other (units: some 15 cm): turned all
									// the way...
#define VRR_REIN_SIDE		5.0f	// ...or, held in one hand, that moved this far left or right
#define VRR_REIN_PULL		4.0f	// both pulled this far toward you: a step slower...
#define VRR_REIN_SLACK		2.0f	// ...let back under this: pulled again after
#define VRR_REIN_STOP_MS	800		// held pulled this long, stopped: backing up
#define VRR_FLICK_SPEED		50.0f	// the hands holding them snapped down this fast (units a second: some 1.5 m/s): a flick...
#define VRR_FLICK_REARM		15.0f	// ...slower than this again before another
#define VRR_FLICK_GAP		300		// ms between flicks at least
#define VRR_FLICK_SPAN		50		// ms its speed is measured over
#define VRR_FLICK_SAMPLES	8		// (where the hands were lately)
#define VRR_STICK_WALK		0.7f	// the moving stick pushed less than this: a walk
#define VRR_STEP_WALK		0.3f	// a footfall in your hands: walking...
#define VRR_STEP_RUN		0.5f	// ...running...
#define VRR_STEP_SPRINT		0.7f	// ...sprinting
#define VRR_STEP_GAP		120		// ms between two footfalls at least (one foot's sound and step alike)

// a tauntaun's gaits, as your hands have it (VR_GAIT_*: the command's)
enum { VRR_GAIT_BACK = -1, VRR_GAIT_STOP, VRR_GAIT_WALK, VRR_GAIT_RUN };
static const char *const vrrGaitNames[4] = { "backing up", "stopped", "walking", "running" };
static const char *const vrrHandNames[2] = { "left", "right" };	// (VR_HAND_LEFT, VR_HAND_RIGHT)

// The riding pose's eyes as the game has them for a humanoid that can't be
// measured (CG_VRR_Measure: no such bones, no such animation): from the
// seat, its way (forward, left, up) - a rider sitting up, leaning a little
// forward.
static const vec3_t vrrEyesGuess = { 6.0f, 0.0f, 32.0f };

// Where the bars' grips are (a tauntaun's reins held) from your rider's
// eyes - its riding pose's hands not holding them in front of it, one each
// side (CG_VRR_NotHolding: the game's own riding poses don't - a swoop's
// rider has its hands together at the middle, a tauntaun's the reins in one
// hand): as a bike's, ahead and well below, either side - where a hand
// sat up reaches them.
static const vec3_t vrrGripFromEyes[2] = { { 10.0f, 9.0f, -20.0f }, { 10.0f, -9.0f, -20.0f } };	// (VR_HAND_LEFT, VR_HAND_RIGHT)

// Where a tauntaun's reins meet its head, from where they're held - its head
// not to be found on its model (CG_VRR_Bit): ahead of the hands, a little
// down, a little apart.
static const vec3_t vrrBitGuess = { 26.0f, 3.0f, -4.0f };
static const char *const vrrHeadBolts[4] = { "*head_front", "*head", "head", "cranium" };	// (a tauntaun's head, as its model may call it)
#define VRR_HEAD_FAR		90.0f	// a head this far from the seat isn't its head

static struct {
	qboolean	registered;
	qhandle_t	handModel;		// (models/vr/atst: the renderer's own - the cockpit's gloves)

	int			time;			// (worked out for this cg.time)
	qboolean	on;				// in the seat this frame
	int			vehNum;			// of this vehicle...
	int			sitTime;		// ...since (cg.time)
	int			kind;			// ...a swoop or a tauntaun (VH_SPEEDER, VH_ANIMAL)

	// the riding pose (CG_VRR_Pose): from the seat, its way
	qboolean	measured;		// (else guessed: vrrEyesGuess)
	int			measureTime;	// last tried (cg.time; 0: not yet)
	int			measures;		// times measured since sitting down
	vec3_t		eyes;			// your rider's eyes...
	vec3_t		grip[2];		// ...and the bars' grips (a tauntaun's reins held: VR_HAND_*)
	vec3_t		viewEyes;		// your view's place on it: the eyes, eased there (VRR_EYES_EASE)...
	int			viewEyesTime;	// ...as of (cg.time; 0: not yet - in it afresh)
	vec3_t		bodyEyes;		// your rider's eyes as your game draws it on the seat (cg_vrbody.c: its riding animation's)...
	int			bodyTime;		// ...told then (cg.time; 0: not since sitting down)
	char		whyNot[192];	// why it couldn't be measured, as the log said last

	// the seat, where it is
	vec3_t		seat;			// from the vehicle's origin, its way, as it sat you down (ahead and to the side: there all along)
	float		z;				// how high it is in the world, smoothed...
	int			riseTime;		// ...as of (cg.time; 0: not yet - in it afresh)
	vec3_t		place;			// the seat in the world...
	vec3_t		axis[3];		// ...its axes (the vehicle's yaw alone)
	float		yaw;			// which way it faces (the vehicle's yaw)
	float		viewYaw;		// the game's view on it (its yaw, your head's from its front)

	// the bars
	qboolean	held[2];		// a hand holds its grip (taken hold of where offered)...
	qboolean	grabWas[2];		// ...the hand's grab as it was last frame
	vec3_t		hold[2];		// ...the hand from its grip as it took hold (the seat's axes)
	vec3_t		hand[2];		// the hands where they are (the seat's frame)...
	vec3_t		handAxis[2][3];	// ...and their axes (the world's)
	qboolean	handValid[2];
	int			zones;			// hands a squeeze takes hold of a grip with now...
	int			zoneTime;		// ...as of
	float		bars;			// the bars as your hands turn them (degrees, + left; 0 let go of: straight)
	float		move, turn;		// what rides it (-1..1: speeding up, turning left) - told the engine
	int			barsTime;		// (cg.time they were worked out for)
	qboolean	told;			// the engine's been told you sit in it
	int			weaponHand;		// the hand whose trigger's a weapon's (-1: neither - both ride it; 2: both), as said...
	int			weaponHandTime;	// ...then (cg.time; 0: not yet)

	// a tauntaun's reins
	int			gait;			// as your hands have it (VRR_GAIT_*)...
	int			cmdGait;		// ...as the command goes (VR_GAIT_*: the stick's, or the hands')
	float		pull[2];		// each rein pulled toward you from where it was taken hold of (units)...
	float		side;			// ...or, held in one hand, it moved to the left (units)
	qboolean	pulled;			// both pulled - a step slower taken (till let back)...
	int			pullTime;		// ...since (cg.time)
	qboolean	flickArmed;		// the hands not snapped down lately: a flick may come
	int			flickTime;		// the last flick (cg.time; 0: none)
	struct {
		int			time;
		float		z;			// how high the hands holding them are (the seat's frame, the mean)
		int			mask;		// (which hands)
	}			flickHist[VRR_FLICK_SAMPLES];
	int			flickHead;
	vec3_t		bit[2];			// where the reins meet its head (the world's: left, right - CG_VRR_Bit)
	int			stepTime;		// a footfall last felt (cg.time; 0: none)...
	int			steps;			// ...and how many since the log said

	// what you feel (CG_VRR_Feel), and the log (CG_VRR_LogRide)
	qboolean	feltAir;		// it was off the ground last frame...
	float		feltFall;		// ...coming down this fast (units a second)
	qboolean	feltBoost;		// it was boosting last frame
	int			logTime;		// (cg.time; 0: not yet)
} vrr;

/*
================================================================================

The seat, where it is

================================================================================
*/

// The gloves (the renderer's own model: there on every server).
static void CG_VRR_Register( void ) {
	if ( vrr.registered ) {
		return;
	}
	vrr.registered = qtrue;
	vrr.handModel = trap->R_RegisterModel( "models/vr/atst/hand.md3" );
}

// As the game's loaded (CG_RegisterGraphics): the gloves, ready.
void CG_VR_RideRegister( void ) {
	vrr.registered = qfalse;
	CG_VRR_Register();
}

// The vehicle you ride from its seat, if you do now: in VR, on a server that
// lets you (and Seat on), alive, in your own game, its rider - a humanoid's
// model (whose riding pose there is) on a swoop or a tauntaun.
static centity_t *CG_VRR_Vehicle( void ) {
	const playerState_t *ps = &cg.predictedPlayerState;
	const centity_t *self = &cg_entities[cg.clientNum];
	centity_t *veh;

	if ( !cg_vrSeat.integer || !cgs.vrRide || !CG_VR() || !CG_VR_Engine() || !trap->ext.VR_SetCockpit || !cg.snap ||
		cg.demoPlayback || ( cg.snap->ps.pm_flags & PMF_FOLLOW ) || ps->clientNum != cg.clientNum || ps->stats[STAT_HEALTH] <= 0 ||
		ps->pm_type == PM_SPECTATOR || ps->pm_type == PM_INTERMISSION || ps->m_iVehicleNum <= 0 || ps->m_iVehicleNum >= ENTITYNUM_WORLD ) {
		return NULL;
	}
	veh = &cg_entities[ps->m_iVehicleNum];
	if ( !veh->m_pVehicle || !BG_VRRideSeat( veh->m_pVehicle->m_pVehicleInfo ) || veh->currentState.owner != cg.clientNum ||
		!veh->ghoul2 ) {
		return NULL;	// (no seat - not a swoop, nor a tauntaun - or someone else rides it)
	}
	if ( !self->ghoul2 || self->localAnimIndex < 0 || self->localAnimIndex > 1 ) {
		return NULL;	// (not a humanoid: no riding pose to sit you in)
	}
	CG_VRR_Register();
	return veh;
}

// Whether you'd sit on it this frame (cg_view.c: your view from its seat,
// not from behind).
qboolean CG_VR_RideWanted( void ) {
	return (qboolean)( CG_VRR_Vehicle() != NULL );
}

// A point of a model posed at the world's origin, its way: a bolt's.
static qboolean CG_VRR_Bolt( void *g2, const char *name, const vec3_t scale, vec3_t out ) {
	static vec3_t zero = { 0.0f, 0.0f, 0.0f };
	mdxaBone_t m;
	const int bolt = trap->G2API_AddBolt( g2, 0, name );

	if ( bolt < 0 || !trap->G2API_GetBoltMatrix( g2, 0, bolt, &m, zero, zero, cg.time, cgs.gameModels, (float *)scale ) ) {
		return qfalse;
	}
	BG_GiveMeVectorFromMatrix( &m, ORIGIN, out );
	return qtrue;
}

// Why a pose's eyes couldn't be a rider's (NULL: they could) - from the
// seat, its way: over the seat (VRR_EYES_LOW at least), within reach of it.
static const char *CG_VRR_NotRiderEyes( const vec3_t eyes ) {
	if ( eyes[2] < VRR_EYES_LOW || eyes[2] > 80.0f || fabsf( eyes[0] ) > 48.0f || fabsf( eyes[1] ) > 24.0f ) {
		return va( "its eyes at %.1f %.1f %.1f", eyes[0], eyes[1], eyes[2] );
	}
	return NULL;
}

// Why a riding pose's hands couldn't be holding a bike's bars in front of it
// - or a tauntaun's reins, one in each (NULL: they could) - from the seat,
// its way: each ahead of its eyes, well below them, within an arm of them;
// one each side, apart; even - as far ahead and as high as each other,
// either side of its eyes alike.
static const char *CG_VRR_NotHolding( const vec3_t eyes, const vec3_t grip[2] ) {
	const float *l = grip[VR_HAND_LEFT], *r = grip[VR_HAND_RIGHT];
	int h;

	for ( h = 0; h < 2; h++ ) {
		if ( grip[h][0] - eyes[0] < VRR_HOLD_AHEAD || eyes[2] - grip[h][2] < VRR_HOLD_BELOW || Distance( grip[h], eyes ) > VRR_HOLD_REACH ) {
			return va( "its %s hand at %.1f %.1f %.1f, its eyes at %.1f %.1f %.1f", vrrHandNames[h], grip[h][0], grip[h][1], grip[h][2],
				eyes[0], eyes[1], eyes[2] );
		}
	}
	if ( l[1] - r[1] < VRR_HOLD_APART ) {
		return va( "its hands at %.1f and %.1f across", l[1], r[1] );
	}
	if ( fabsf( l[0] - r[0] ) > VRR_HOLD_EVEN || fabsf( l[2] - r[2] ) > VRR_HOLD_EVEN ||
		fabsf( ( l[1] + r[1] ) * 0.5f - eyes[1] ) > VRR_HOLD_EVEN ) {
		return va( "its hands uneven, at %.1f %.1f %.1f and %.1f %.1f %.1f", l[0], l[1], l[2], r[0], r[1], r[2] );
	}
	return NULL;
}

// The bars' grips (a tauntaun's reins held) where a rider's hands would be
// from your rider's eyes (vrr.eyes): vrrGripFromEyes.
static void CG_VRR_GripsFromEyes( void ) {
	VectorAdd( vrr.eyes, vrrGripFromEyes[VR_HAND_LEFT], vrr.grip[VR_HAND_LEFT] );
	VectorAdd( vrr.eyes, vrrGripFromEyes[VR_HAND_RIGHT], vrr.grip[VR_HAND_RIGHT] );
}

/*
=================
CG_VRR_Measure

The riding pose on a copy of your model, measured: put in the riding
animation's first frame - the game's own riding pose, every bone as the
animation has it - and from there, standing at the world's origin its way:
between its eyes (its skull, a model without eyes), and its hands' tags
(where they hold what they hold: *noHands NULL, else why not). As your rider
is drawn: from the seat (its origin, which the game puts on the vehicle's
*driver tag: AttachRidersGeneric), the vehicle's way. qfalse (why: said) if
its eyes can't be - or aren't a rider's.
=================
*/
static qboolean CG_VRR_Measure( centity_t *self, int anim, vec3_t eyes, vec3_t grip[2], const char **noHands, char *why, int whySize ) {
	static const char *const spine[5] = { "lower_lumbar", "upper_lumbar", "thoracic", "cervical", "cranium" };
	static const char *const animBones[3] = { "model_root", "lower_lumbar", "Motion" };
	const clientInfo_t *ci = &cgs.clientinfo[cg.clientNum];
	const animation_t *a;
	vec3_t le, re;
	void *g2 = NULL;
	const char *no = NULL;
	int i;

	*noHands = NULL;
	if ( !ci->ghoul2Model || self->localAnimIndex < 0 || self->localAnimIndex > 1 || !bgAllAnims[self->localAnimIndex].anims ||
		anim < 0 || anim >= MAX_ANIMATIONS ) {
		Q_strncpyz( why, "a copy of your model: none", whySize );
		return qfalse;
	}
	a = &bgAllAnims[self->localAnimIndex].anims[anim];
	if ( a->numFrames <= 0 ) {
		Q_strncpyz( why, "a copy of your model: no riding animation", whySize );
		return qfalse;
	}
	trap->G2API_DuplicateGhoul2Instance( ci->ghoul2Model, &g2 );
	if ( !g2 ) {
		Q_strncpyz( why, "a copy of your model: not made", whySize );
		return qfalse;
	}
	for ( i = 0; i < 3; i++ ) {
		trap->G2API_SetBoneAnim( g2, 0, animBones[i], a->firstFrame, a->firstFrame + 1, BONE_ANIM_OVERRIDE_FREEZE, 1.0f, cg.time,
			(float)a->firstFrame, 0 );
	}
	for ( i = 0; i < 5; i++ ) {
		trap->G2API_SetBoneAngles( g2, 0, spine[i], vec3_origin, BONE_ANGLES_POSTMULT, POSITIVE_X, NEGATIVE_Y, NEGATIVE_Z, NULL, 0,
			cg.time );	// (as the game turns a rider's: not at all - BG_G2PlayerAngles)
	}
	if ( CG_VRR_Bolt( g2, "leye", self->modelScale, le ) && CG_VRR_Bolt( g2, "reye", self->modelScale, re ) ) {
		VectorAdd( le, re, eyes );
		VectorScale( eyes, 0.5f, eyes );
	} else if ( !CG_VRR_Bolt( g2, "cranium", self->modelScale, eyes ) ) {
		no = "its eyes not found";
	}
	if ( !CG_VRR_Bolt( g2, "*l_hand", self->modelScale, grip[VR_HAND_LEFT] ) ) {
		*noHands = "its left hand's tag not found";
	} else if ( !CG_VRR_Bolt( g2, "*r_hand", self->modelScale, grip[VR_HAND_RIGHT] ) ) {
		*noHands = "its right hand's tag not found";
	}
	trap->G2API_CleanGhoul2Models( &g2 );
	if ( !no ) {
		no = CG_VRR_NotRiderEyes( eyes );
	}
	if ( no ) {
		Q_strncpyz( why, va( "a copy of your model: %s", no ), whySize );
		return qfalse;
	}
	return qtrue;
}

/*
=================
CG_VR_RideRiderEyes

Your rider as your game draws it on the seat this frame (cg_vrbody.c):
between its eyes - from the seat (its origin), its way. The riding pose's
eyes are measured on it (CG_VRR_Pose); not its hands - your body's forearms
are a fist's, its fingers round a hilt (cg_vrbody.c), not the riding
animation's: those are measured on a copy of your model.
=================
*/
void CG_VR_RideRiderEyes( const vec3_t eyes ) {
	if ( !CG_VR_InSeat() ) {
		return;
	}
	VectorCopy( eyes, vrr.bodyEyes );
	vrr.bodyTime = cg.time ? cg.time : 1;
}

// The riding pose's eyes on your rider as drawn (CG_VR_RideRiderEyes: told
// since sitting down - so first tried half a second on, its riding
// animation blended in by then). qfalse (why: said) if they can't be.
static qboolean CG_VRR_BodyEyes( vec3_t eyes, char *why, int whySize ) {
	const int age = cg.time - vrr.bodyTime;
	const char *no;

	if ( !vrr.bodyTime || age < 0 || age > VRR_BODY_FRESH ) {
		Q_strncpyz( why, "your body: not drawn on it", whySize );
		return qfalse;
	}
	no = CG_VRR_NotRiderEyes( vrr.bodyEyes );
	if ( no ) {
		Q_strncpyz( why, va( "your body: %s", no ), whySize );
		return qfalse;
	}
	VectorCopy( vrr.bodyEyes, eyes );
	return qtrue;
}

// The riding pose, as it's known (once a frame on the seat): measured as you
// sit down - on a copy of your model, your rider not drawn there yet - and
// half a second on if it couldn't be, then once more as you've settled: its
// eyes on your rider as your game draws it there (else on the copy again) -
// till then, or if they can't be, guessed. The bars' grips (the reins held)
// where the copy's hands are, if they hold them in front of it, one each
// side (the riding animation's own hands) - else where a rider's would be
// from its eyes (vrrGripFromEyes). A swoop's rider's, a tauntaun's rider's.
// Why it couldn't be: in the log, as it changes.
static void CG_VRR_Pose( centity_t *veh ) {
	centity_t *self = &cg_entities[cg.clientNum];
	const int since = cg.time - vrr.measureTime;
	const int anim = ( vrr.kind == VH_ANIMAL ) ? BOTH_VT_IDLE : BOTH_VS_IDLE;
	char whyBody[96], whyCopy[96], whyHands[160], why[192];
	vec3_t copyEyes, copyGrip[2], eyes;
	const char *how, *noHands;
	qboolean copied;

	if ( vrr.measureTime && since >= 0 && since < ( vrr.measures ? VRR_MEASURE_AGAIN : VRR_MEASURE_RETRY ) ) {
		return;
	}
	if ( vrr.measures >= 2 ) {
		return;
	}
	vrr.measureTime = cg.time ? cg.time : 1;
	whyBody[0] = whyCopy[0] = '\0';
	copied = CG_VRR_Measure( self, anim, copyEyes, copyGrip, &noHands, whyCopy, sizeof( whyCopy ) );
	if ( CG_VRR_BodyEyes( eyes, whyBody, sizeof( whyBody ) ) ) {
		how = "on your body";
	} else if ( copied ) {
		VectorCopy( copyEyes, eyes );
		how = "on a copy of your model";
	} else {
		if ( !vrr.measured ) {
			VectorCopy( vrrEyesGuess, vrr.eyes );
			CG_VRR_GripsFromEyes();
		}
		Com_sprintf( why, sizeof( why ), "%s; %s", whyBody, whyCopy );
		if ( Q_stricmp( why, vrr.whyNot ) ) {
			Q_strncpyz( vrr.whyNot, why, sizeof( vrr.whyNot ) );
			CG_VR_Log( "ride: the riding pose not measured (%s) - %s\n", why, vrr.measured ? "as it was" : "guessed" );
		}
		return;
	}
	VectorCopy( eyes, vrr.eyes );

	// its hands: the riding animation's (the copy's), holding them - else
	// from its eyes
	whyHands[0] = '\0';
	if ( !copied ) {
		Q_strncpyz( whyHands, whyCopy, sizeof( whyHands ) );
	} else if ( noHands || ( noHands = CG_VRR_NotHolding( copyEyes, (const vec3_t *)copyGrip ) ) != NULL ) {
		Com_sprintf( whyHands, sizeof( whyHands ), "a copy of your model: %s", noHands );
	}
	if ( whyHands[0] ) {
		CG_VRR_GripsFromEyes();
	} else {
		VectorCopy( copyGrip[VR_HAND_LEFT], vrr.grip[VR_HAND_LEFT] );
		VectorCopy( copyGrip[VR_HAND_RIGHT], vrr.grip[VR_HAND_RIGHT] );
	}

	vrr.measured = qtrue;
	vrr.measures++;
	vrr.whyNot[0] = '\0';
	CG_VR_Log( "ride: the riding pose measured %s - eyes %.1f %.1f %.1f, the %s %.1f %.1f %.1f and %.1f %.1f %.1f from the seat (%s)\n",
		how, vrr.eyes[0], vrr.eyes[1], vrr.eyes[2], ( vrr.kind == VH_ANIMAL ) ? "reins held at" : "bars' grips", vrr.grip[0][0],
		vrr.grip[0][1], vrr.grip[0][2], vrr.grip[1][0], vrr.grip[1][1], vrr.grip[1][2],
		whyHands[0] ? va( "ahead of its eyes - %s", whyHands ) : "where its hands hold them" );
}

// Where its rider's seat is (its *driver tag, where the game puts its
// rider: AttachRidersGeneric) from the vehicle's origin, its way, as its
// animation has it now - qfalse if that can't be told.
static qboolean CG_VRR_SeatNow( centity_t *veh, vec3_t out ) {
	return CG_VRR_Bolt( veh->ghoul2, "*driver", veh->modelScale, out );
}

// Where the seat is this frame (once a frame - both eyes alike): where the
// vehicle is, as it faces (as your game moves it), its seat as far ahead and
// to the side of it as it was when you sat down - and as high as it is now,
// smoothed - and the game's view on it.
static void CG_VRR_Place( centity_t *veh, const vrClientState_t *vr ) {
	vec3_t angles, seat;
	qboolean seatKnown;
	float z;
	int dt;

	if ( vrr.time == cg.time && vrr.on && vrr.vehNum == veh->currentState.number ) {
		return;
	}
	seatKnown = CG_VRR_SeatNow( veh, seat );
	if ( !vrr.on || vrr.vehNum != veh->currentState.number ) {
		// sitting down: afresh
		vrr.sitTime = cg.time;
		vrr.riseTime = 0;
		vrr.held[0] = vrr.held[1] = qfalse;
		vrr.grabWas[0] = vrr.grabWas[1] = qfalse;
		vrr.bars = vrr.move = vrr.turn = 0.0f;
		vrr.barsTime = 0;
		vrr.measured = qfalse;
		vrr.measureTime = 0;
		vrr.measures = 0;
		vrr.bodyTime = 0;
		vrr.whyNot[0] = '\0';
		vrr.viewEyesTime = 0;
		vrr.weaponHand = -1;
		vrr.weaponHandTime = 0;
		vrr.feltAir = vrr.feltBoost = qfalse;
		vrr.feltFall = 0.0f;
		vrr.logTime = 0;
		vrr.kind = veh->m_pVehicle->m_pVehicleInfo->type;
		vrr.gait = VRR_GAIT_STOP;
		vrr.cmdGait = VR_GAIT_RUN;
		vrr.pull[0] = vrr.pull[1] = vrr.side = 0.0f;
		vrr.pulled = qfalse;
		vrr.flickArmed = qtrue;
		vrr.flickTime = 0;
		memset( vrr.flickHist, 0, sizeof( vrr.flickHist ) );
		vrr.stepTime = vrr.steps = 0;
		if ( seatKnown ) {
			VectorCopy( seat, vrr.seat );
		} else {
			// (its seat's tag not found: where the game has you on it - your
			// origin, AttachRidersGeneric's - from its origin, its way)
			vec3_t d, ax[3], ang;
			VectorSet( ang, 0.0f, cg.predictedVehicleState.viewangles[YAW], 0.0f );
			AnglesToAxis( ang, ax );
			VectorSubtract( cg.predictedPlayerState.origin, cg.predictedVehicleState.origin, d );
			vrr.seat[0] = DotProduct( d, ax[0] );
			vrr.seat[1] = DotProduct( d, ax[1] );
			vrr.seat[2] = DotProduct( d, ax[2] );
		}
		CG_VR_Log( "ride: on the seat of %i (%s) - its seat %.1f %.1f %.1f from its origin%s\n", veh->currentState.number,
			( vrr.kind == VH_ANIMAL ) ? "a tauntaun" : "a swoop", vrr.seat[0], vrr.seat[1], vrr.seat[2],
			seatKnown ? "" : " (its tag not found: where the game has you)" );
	}
	vrr.on = qtrue;
	vrr.vehNum = veh->currentState.number;
	vrr.time = cg.time;
	vrr.yaw = AngleNormalize180( cg.predictedVehicleState.viewangles[YAW] );
	CG_VRR_Pose( veh );

	// how high the seat is: where its vehicle is and the seat on it now - its
	// rise and fall smoothed, never more than VRR_RISE_SLACK off it
	z = cg.predictedVehicleState.origin[2] + ( seatKnown ? seat[2] : vrr.seat[2] );
	dt = cg.time - vrr.riseTime;
	if ( !vrr.riseTime || dt < 0 || dt > 1000 || fabsf( z - vrr.z ) > VRR_RISE_JUMP ) {
		vrr.z = z;
	} else {
		vrr.z += ( z - vrr.z ) * ( 1.0f - expf( -dt * 0.001f / VRR_RISE_SECONDS ) );
		vrr.z = Com_Clamp( z - VRR_RISE_SLACK, z + VRR_RISE_SLACK, vrr.z );
	}
	vrr.riseTime = cg.time ? cg.time : 1;

	// your view's place on it: the riding pose's eyes - eased there as they're
	// measured (from a guess, say), not jumping
	dt = cg.time - vrr.viewEyesTime;
	if ( !vrr.viewEyesTime || dt < 0 || dt > 1000 ) {
		VectorCopy( vrr.eyes, vrr.viewEyes );
	} else {
		vec3_t d;
		VectorSubtract( vrr.eyes, vrr.viewEyes, d );
		VectorMA( vrr.viewEyes, 1.0f - expf( -dt * 0.001f / VRR_EYES_EASE ), d, vrr.viewEyes );
	}
	vrr.viewEyesTime = cg.time ? cg.time : 1;

	// the seat: as far ahead and to the side as it sat you down, as high as it is
	VectorSet( angles, 0.0f, vrr.yaw, 0.0f );
	AnglesToAxis( angles, vrr.axis );
	VectorCopy( cg.predictedVehicleState.origin, vrr.place );
	VectorMA( vrr.place, vrr.seat[0], vrr.axis[0], vrr.place );
	VectorMA( vrr.place, vrr.seat[1], vrr.axis[1], vrr.place );
	vrr.place[2] = vrr.z;

	// the game's view on it: its yaw, your head's from its front
	vrr.viewYaw = vrr.yaw;
	if ( vr && vr->cockpit ) {
		vrr.viewYaw = AngleNormalize180( vrr.yaw + AngleSubtract( vr->referenceYaw, vr->cockpitYaw ) );
	}
}

// ...and back.
static void CG_VRR_ToWorld( const vec3_t local, vec3_t out ) {
	VectorCopy( vrr.place, out );
	VectorMA( out, local[0], vrr.axis[0], out );
	VectorMA( out, local[1], vrr.axis[1], out );
	VectorMA( out, local[2], vrr.axis[2], out );
}

/*
=================
CG_VR_RideView

The view, as it's placed (CG_CalcViewValues): on the seat, from your
rider's eyes - just ahead of them, as your body's eyes are just behind
yours on foot (cg_vrBodyBack: its neck out of your view) - its way; qfalse
if you're not on one.
=================
*/
qboolean CG_VR_RideView( void ) {
	centity_t *veh = CG_VRR_Vehicle();
	vec3_t eyes;

	if ( !veh ) {
		vrr.on = qfalse;
		return qfalse;
	}
	CG_VRR_Place( veh, CG_VR() );
	VectorCopy( vrr.viewEyes, eyes );
	eyes[0] += CG_VR_RideEyesAhead();
	CG_VRR_ToWorld( eyes, cg.refdef.vieworg );
	cg.refdef.viewangles[PITCH] = cg.predictedPlayerState.viewangles[PITCH];
	cg.refdef.viewangles[YAW] = vrr.viewYaw;
	cg.refdef.viewangles[ROLL] = 0.0f;
	return qtrue;
}

// How far your view is ahead of your rider's eyes on a seat (as your body's
// eyes are behind yours on foot: cg_vrBodyBack, no further than
// VRR_EYES_AHEAD) - your body there keeps its eyes that far behind yours
// (cg_vrbody.c).
float CG_VR_RideEyesAhead( void ) {
	return Com_Clamp( 0.0f, VRR_EYES_AHEAD, cg_vrBodyBack.value );
}

// Whether you sit on a seat this frame (as the view was placed).
qboolean CG_VR_InSeat( void ) {
	return (qboolean)( vrr.on && vrr.time == cg.time );
}

// Whether your VR body sits on the seat this frame (cg_vrbody.c: as the game
// sits its rider, its arms on your hands) - else you aren't drawn there, and
// your hands are gloves.
qboolean CG_VR_RideBody( void ) {
	return (qboolean)( CG_VR_InSeat() && CG_VR_BodyActive( &cg_entities[cg.clientNum] ) );
}

// Which way your body faces on the seat (cg_vrbody.c): the seat's way, as the
// game turns its rider - qfalse off it.
qboolean CG_VR_RideYaw( float *yaw ) {
	if ( !CG_VR_InSeat() ) {
		return qfalse;
	}
	*yaw = vrr.yaw;
	return qtrue;
}

// Whether an entity is you, on the seat, your body not drawn there: you're
// not drawn in your view (cg_players.c - only in a mirror).
qboolean CG_VR_RideHides( const centity_t *cent ) {
	return (qboolean)( CG_VR_InSeat() && cent->currentState.number == cg.clientNum && !CG_VR_RideBody() );
}

/*
================================================================================

A weapon in a hand, or the ride

================================================================================
*/

// Whether hand h holds a weapon: with holsters, what it took out of one -
// your saber, a gun - or your other hand's saber's hilt (cg_vrholster.c);
// without, your saber's hand (it's always in it, not thrown), or your gun
// hand with a gun in it (aimed with it: CG_VR_HandAim). It holds neither bars
// nor reins.
static qboolean CG_VRR_Armed( int h ) {
	const playerState_t *ps = &cg.predictedPlayerState;

	if ( h != VR_HAND_LEFT && h != VR_HAND_RIGHT ) {
		return qfalse;
	}
	if ( CG_VRH_On() ) {
		return (qboolean)!CG_VRH_HandEmpty( h );
	}
	if ( ps->weapon == WP_SABER ) {
		return (qboolean)( ( CG_VR_SaberHand( 0 ) == h && !ps->saberInFlight ) ||
			( CG_VR_SaberHand( 1 ) == h && cgs.clientinfo[cg.clientNum].saber[1].model[0] ) );
	}
	return (qboolean)( ps->weapon != WP_NONE && ps->weapon != WP_MELEE && CG_VR_HandAim() && h == CG_VR_GunHand() );
}

// Whether hand h's trigger rides it (speeding it up, braking it) - not a
// weapon's: as said last (CG_VR_RideWeaponHand - the engine's triggers go by
// that too).
static qboolean CG_VRR_TriggerRides( int h ) {
	const int w = ( vrr.weaponHandTime && cg.time - vrr.weaponHandTime >= 0 && cg.time - vrr.weaponHandTime < VRR_WEAPON_MS ) ?
		vrr.weaponHand : -1;

	return (qboolean)( w != 2 && w != h );
}

/*
=================
CG_VR_RideWeaponHand

The hand whose trigger attacks (cg_vrbody.c - normal: as off a seat), on
the seat: a hand holding a weapon (2: both, a saber in each) - its trigger
fires it, lights it, puts it out; the other's rides it. -1: neither (your
body not drawn there: nothing in your hands - the triggers ride). -2: off
the seat.
=================
*/
int CG_VR_RideWeaponHand( int normal ) {
	int hand = -1;

	if ( !CG_VR_InSeat() ) {
		return -2;
	}
	if ( CG_VR_RideBody() ) {
		if ( normal == 2 ) {
			const qboolean left = CG_VRR_Armed( VR_HAND_LEFT ), right = CG_VRR_Armed( VR_HAND_RIGHT );
			hand = ( left && right ) ? 2 : left ? VR_HAND_LEFT : right ? VR_HAND_RIGHT : -1;
		} else if ( CG_VRR_Armed( normal ) ) {
			hand = normal;
		}
	}
	if ( hand != vrr.weaponHand || !vrr.weaponHandTime ) {
		CG_VR_Log( "ride: the triggers - %s\n", ( hand == 2 ) ? "both your weapons'" : ( hand < 0 ) ? "both ride it" :
			va( "the %s your weapon's, the %s rides it", vrrHandNames[hand], vrrHandNames[hand ^ 1] ) );
	}
	vrr.weaponHand = hand;
	vrr.weaponHandTime = cg.time ? cg.time : 1;
	return hand;
}

/*
================================================================================

A swoop's bars

================================================================================
*/

// A point in the world in the seat's frame (or a way: axes only).
static void CG_VRR_ToSeat( const vec3_t world, vec3_t out, qboolean point ) {
	vec3_t d;

	if ( point ) {
		VectorSubtract( world, vrr.place, d );
	} else {
		VectorCopy( world, d );
	}
	out[0] = DotProduct( d, vrr.axis[0] );
	out[1] = DotProduct( d, vrr.axis[1] );
	out[2] = DotProduct( d, vrr.axis[2] );
}

// Why a hand let go of the bars or the reins (for the log): its grip opened,
// it's not tracked, a weapon in it, or pulled this far off what it held.
static const char *CG_VRR_WhyLetGo( const vrClientState_t *vr, int h, float off ) {
	if ( !( vr && vr->grabbing[h] ) ) {
		return "its grip opened";
	}
	if ( !vrr.handValid[h] ) {
		return "not tracked";
	}
	if ( CG_VRR_Armed( h ) ) {
		return "a weapon in it";
	}
	return va( "pulled %.1f off", off );
}

// The middle between the bars' grips (the seat's frame): what they turn
// round.
static void CG_VRR_BarsMiddle( vec3_t out ) {
	VectorAdd( vrr.grip[VR_HAND_LEFT], vrr.grip[VR_HAND_RIGHT], out );
	VectorScale( out, 0.5f, out );
}

// Where a grip is (the seat's frame), the bars turned 'bars' degrees (+ left).
static void CG_VRR_GripAt( int h, float bars, vec3_t out ) {
	const float r = DEG2RAD( bars ), c = cosf( r ), s = sinf( r );
	vec3_t mid, d;

	CG_VRR_BarsMiddle( mid );
	VectorSubtract( vrr.grip[h], mid, d );
	out[0] = mid[0] + d[0] * c - d[1] * s;
	out[1] = mid[1] + d[0] * s + d[1] * c;
	out[2] = vrr.grip[h][2];
}

// How far a line along the ground's turned from another (degrees, + left).
static float CG_VRR_TurnFrom( const vec3_t rest, const vec3_t now ) {
	return RAD2DEG( atan2f( rest[0] * now[1] - rest[1] * now[0], rest[0] * now[0] + rest[1] * now[1] ) );
}

/*
=================
CG_VRR_BarsTurn

How far the hands holding the bars turn them (degrees, + left): each where
it took hold of its grip (the hand, less how far from the grip it was) -
both: as the line from the left one to the right one is turned from the
bars' own; one: as it's gone round the middle of the bars from its grip
(pushed forward, pulled back).
=================
*/
static float CG_VRR_BarsTurn( void ) {
	vec3_t a, b, rest, now, mid;
	int h;

	if ( vrr.held[VR_HAND_LEFT] && vrr.held[VR_HAND_RIGHT] ) {
		VectorSubtract( vrr.hand[VR_HAND_LEFT], vrr.hold[VR_HAND_LEFT], a );
		VectorSubtract( vrr.hand[VR_HAND_RIGHT], vrr.hold[VR_HAND_RIGHT], b );
		VectorSubtract( b, a, now );
		VectorSubtract( vrr.grip[VR_HAND_RIGHT], vrr.grip[VR_HAND_LEFT], rest );
		return CG_VRR_TurnFrom( rest, now );
	}
	h = vrr.held[VR_HAND_LEFT] ? VR_HAND_LEFT : VR_HAND_RIGHT;
	CG_VRR_BarsMiddle( mid );
	VectorSubtract( vrr.hand[h], vrr.hold[h], a );
	VectorSubtract( a, mid, now );
	VectorSubtract( vrr.grip[h], mid, rest );
	return CG_VRR_TurnFrom( rest, now );
}

// The hand whose stick moves you (the engine's vr_swapSticks: the right; else
// the left) - the other's turns you.
static int CG_VRR_MoveStickHand( void ) {
	char buf[16];

	trap->Cvar_VariableStringBuffer( "vr_swapSticks", buf, sizeof( buf ) );
	return atoi( buf ) ? VR_HAND_RIGHT : VR_HAND_LEFT;
}

static float CG_VRR_Dead( float v, float dead ) {
	if ( fabsf( v ) < dead ) {
		return 0.0f;
	}
	return ( v - ( v > 0.0f ? dead : -dead ) ) / ( 1.0f - dead );
}

// How far the hands holding the bars turn them now (as far as they go: all
// the way).
static void CG_VRR_BarsHeld( void ) {
	if ( vrr.held[VR_HAND_LEFT] || vrr.held[VR_HAND_RIGHT] ) {
		vrr.bars = Com_Clamp( -VRR_BARS_FULL, VRR_BARS_FULL, CG_VRR_BarsTurn() );
	} else {
		vrr.bars = 0.0f;	// (let go of: straight)
	}
}

// Your hands where they are, on the seat (its frame; their axes the
// world's).
static void CG_VRR_Hands( const vrClientState_t *vr ) {
	int h;

	for ( h = 0; h < 2; h++ ) {
		vrr.handValid[h] = (qboolean)( vr && vr->handValid[h] );
		if ( vrr.handValid[h] ) {
			vec3_t world, ax[3];
			int i;
			for ( i = 0; i < 3; i++ ) {
				VectorCopy( vr->gripAxis[h][i], ax[i] );
			}
			VR_ToWorld( vr, cg.refdef.vieworg, cg.refdef.viewaxis, vr->gripOrigin[h], ax, world, vrr.handAxis[h] );
			CG_VRR_ToSeat( world, vrr.hand[h], qtrue );
		}
	}
}

// The bars, once a frame: your hands where they are, how far those holding
// the bars turn them, a hand let go (its grip, or pulled off them, or a
// weapon in it now), a squeeze at a grip taken - and so how far it's turned:
// your hands on the bars, else the turning stick; and how it's sped up: the
// triggers of hands holding no weapon, else the moving stick.
static void CG_VRR_Bars( const vrClientState_t *vr ) {
	const int offered = ( cg.time - vrr.zoneTime >= 0 && cg.time - vrr.zoneTime <= VRR_WORD_MS ) ? vrr.zones : 0;
	const int moveHand = CG_VRR_MoveStickHand();
	vec3_t grip;
	int h;

	vrr.barsTime = cg.time;
	vrr.cmdGait = VR_GAIT_RUN;	// (a swoop has no walk)
	CG_VRR_Hands( vr );

	// the bars as the hands holding them turn them now - and a hand let go:
	// its grip opened, or pulled off its grip (where it holds it: as far from
	// the grip as it was as it took hold), as far as the bars go - or a
	// weapon in it (the stick brought one, say)
	CG_VRR_BarsHeld();
	for ( h = 0; h < 2; h++ ) {
		vec3_t at;
		if ( !vrr.held[h] ) {
			continue;
		}
		CG_VRR_GripAt( h, vrr.bars, grip );
		VectorSubtract( vrr.hand[h], vrr.hold[h], at );
		if ( !( vr && vr->grabbing[h] ) || !vrr.handValid[h] || Distance( at, grip ) > VRR_GRIP_LEAVE || CG_VRR_Armed( h ) ) {
			vrr.held[h] = qfalse;
			CG_VR_Log( "ride: your %s hand let go of the bars (%s)\n", vrrHandNames[h], CG_VRR_WhyLetGo( vr, h, Distance( at, grip ) ) );
		}
	}
	CG_VRR_BarsHeld();

	// a squeeze where it was offered: that grip's, the bars as they're turned
	// (straight, held by neither hand), till it's let go - an empty hand's
	for ( h = 0; h < 2; h++ ) {
		const qboolean grabbing = (qboolean)( vr && vr->grabbing[h] );
		if ( !vrr.held[h] && grabbing && !vrr.grabWas[h] && ( offered & ( 1 << h ) ) && vrr.handValid[h] && !CG_VRR_Armed( h ) ) {
			CG_VRR_GripAt( h, vrr.bars, grip );
			vrr.held[h] = qtrue;
			VectorSubtract( vrr.hand[h], grip, vrr.hold[h] );
			CG_VR_BlockGrab( h );
			CG_VR_Feel( h, 0.5f, 30, 0.15f, 100 );
			CG_VR_Log( "ride: your %s hand took hold of the bars\n", vrrHandNames[h] );
		}
		vrr.grabWas[h] = grabbing;
	}
	CG_VRR_BarsHeld();

	// how far it's turned: by your hands on the bars, else the turning stick
	if ( vrr.held[VR_HAND_LEFT] || vrr.held[VR_HAND_RIGHT] ) {
		vrr.turn = CG_VRR_Dead( vrr.bars / VRR_BARS_FULL, VRR_DEAD );
	} else {
		vrr.turn = vr ? Com_Clamp( -1.0f, 1.0f, -vr->stick[moveHand ^ 1][0] ) : 0.0f;
	}

	// how it's sped up: the right trigger speeds it up, the left one brakes
	// (both: it brakes) - a hand's holding no weapon (a weapon's trigger is
	// its own); neither pressed, the moving stick
	if ( vr && vr->trigger[VR_HAND_LEFT] && CG_VRR_TriggerRides( VR_HAND_LEFT ) ) {
		vrr.move = -1.0f;
	} else if ( vr && vr->trigger[VR_HAND_RIGHT] && CG_VRR_TriggerRides( VR_HAND_RIGHT ) ) {
		vrr.move = 1.0f;
	} else {
		vrr.move = vr ? CG_VRR_Dead( Com_Clamp( -1.0f, 1.0f, vr->stick[moveHand][1] ), VRR_STICK_DEAD ) : 0.0f;
	}

	// where a squeeze takes hold of a grip now: an empty hand at its own
	// (none at a grip it holds already)
	vrr.zones = 0;
	for ( h = 0; h < 2; h++ ) {
		if ( vrr.held[h] || !vrr.handValid[h] || CG_VRR_Armed( h ) ) {
			continue;
		}
		CG_VRR_GripAt( h, vrr.bars, grip );
		if ( Distance( vrr.hand[h], grip ) <= VRR_GRIP_REACH ) {
			vrr.zones |= 1 << h;
		}
	}
	vrr.zoneTime = cg.time;
}

/*
================================================================================

The reins

A tauntaun's reins, held where your rider's hands hold them in the riding
pose, else ahead of its eyes (vrr.grip: one each - or both in one hand, held
by one alone: CG_VRR_Pose). Each is
pulled toward you as far as the hand holding it has gone back from where it
took hold of it; one pulled further than the other turns it that way, all
the way VRR_REIN_TURN further (held in one hand: that hand moved left or
right VRR_REIN_SIDE). Both pulled VRR_REIN_PULL toward you: a step slower
(running, walking, stopped) - and held there, stopped, VRR_REIN_STOP_MS:
backing up, till they're let back. The hands holding them snapped down
(VRR_FLICK_SPEED): a step faster (backing up, stopped, walking, running).

================================================================================
*/

// The gait a step faster or slower, said in the log, felt as a tick.
static void CG_VRR_Gait( int gait, const char *how ) {
	int h;

	gait = Com_Clampi( VRR_GAIT_BACK, VRR_GAIT_RUN, gait );
	if ( gait == vrr.gait ) {
		return;
	}
	vrr.gait = gait;
	for ( h = 0; h < 2; h++ ) {
		if ( vrr.held[h] ) {
			CG_VR_Feel( h, 0.35f, 25, 0.0f, 0 );
		}
	}
	CG_VR_Log( "ride: %s - %s\n", how, vrrGaitNames[gait + 1] );
}

// A flick: the hands holding the reins (a hand: its mean) snapped down -
// how fast they went down over the last VRR_FLICK_SPAN ms (units a second),
// these hands holding them all along.
static float CG_VRR_FlickSpeed( int mask, float z ) {
	int i, n = vrr.flickHead;
	float down = 0.0f;

	vrr.flickHist[n].time = cg.time;
	vrr.flickHist[n].z = z;
	vrr.flickHist[n].mask = mask;
	vrr.flickHead = ( n + 1 ) % VRR_FLICK_SAMPLES;
	for ( i = 1; i < VRR_FLICK_SAMPLES; i++ ) {
		const int k = ( n - i + VRR_FLICK_SAMPLES ) % VRR_FLICK_SAMPLES;
		const int dt = cg.time - vrr.flickHist[k].time;
		if ( !vrr.flickHist[k].time || vrr.flickHist[k].mask != mask || dt <= 0 || dt > VRR_FLICK_SPAN * 2 ) {
			break;
		}
		down = ( vrr.flickHist[k].z - z ) * 1000.0f / dt;
		if ( dt >= VRR_FLICK_SPAN ) {
			break;
		}
	}
	return down;
}

// The reins, once a frame: your hands where they are, a hand let go (its
// grip, or gone further than a rein reaches, or a weapon in it now), a
// squeeze where a rein's held taken - and so how far it's turned (the reins,
// else the turning stick) and its gait (flicks and pulls, else the moving
// stick).
static void CG_VRR_Reins( const vrClientState_t *vr ) {
	const int offered = ( cg.time - vrr.zoneTime >= 0 && cg.time - vrr.zoneTime <= VRR_WORD_MS ) ? vrr.zones : 0;
	const int moveHand = CG_VRR_MoveStickHand();
	vec3_t at;
	float both = 0.0f, z = 0.0f, stick;
	int h, held = 0, mask = 0;

	vrr.barsTime = cg.time;
	CG_VRR_Hands( vr );

	// a hand let go: its grip opened, or gone further than a rein reaches, or
	// a weapon in it
	for ( h = 0; h < 2; h++ ) {
		if ( !vrr.held[h] ) {
			continue;
		}
		VectorSubtract( vrr.hand[h], vrr.hold[h], at );
		if ( !( vr && vr->grabbing[h] ) || !vrr.handValid[h] || Distance( at, vrr.grip[h] ) > VRR_REIN_LEAVE || CG_VRR_Armed( h ) ) {
			vrr.held[h] = qfalse;
			CG_VR_Log( "ride: your %s hand let go of the reins (%s)\n", vrrHandNames[h], CG_VRR_WhyLetGo( vr, h, Distance( at, vrr.grip[h] ) ) );
		}
	}
	// a squeeze where it was offered: that rein, till it's let go - an empty
	// hand's
	for ( h = 0; h < 2; h++ ) {
		const qboolean grabbing = (qboolean)( vr && vr->grabbing[h] );
		if ( !vrr.held[h] && grabbing && !vrr.grabWas[h] && ( offered & ( 1 << h ) ) && vrr.handValid[h] && !CG_VRR_Armed( h ) ) {
			vrr.held[h] = qtrue;
			VectorSubtract( vrr.hand[h], vrr.grip[h], vrr.hold[h] );
			CG_VR_BlockGrab( h );
			CG_VR_Feel( h, 0.5f, 30, 0.15f, 100 );
			CG_VR_Log( "ride: your %s hand took hold of the reins\n", vrrHandNames[h] );
		}
		vrr.grabWas[h] = grabbing;
	}

	// how far each's pulled, from where it was taken hold of
	vrr.pull[0] = vrr.pull[1] = vrr.side = 0.0f;
	for ( h = 0; h < 2; h++ ) {
		if ( !vrr.held[h] ) {
			continue;
		}
		VectorSubtract( vrr.hand[h], vrr.hold[h], at );
		vrr.pull[h] = vrr.grip[h][0] - at[0];
		vrr.side = at[1] - vrr.grip[h][1];
		z += at[2];
		mask |= 1 << h;
		held++;
	}

	// how far it's turned: one rein pulled further than the other (held in one
	// hand: that moved left or right) - neither held, the turning stick
	if ( held == 2 ) {
		vrr.turn = CG_VRR_Dead( Com_Clamp( -1.0f, 1.0f, ( vrr.pull[VR_HAND_LEFT] - vrr.pull[VR_HAND_RIGHT] ) / VRR_REIN_TURN ), VRR_DEAD );
		both = Q_min( vrr.pull[0], vrr.pull[1] );
	} else if ( held == 1 ) {
		vrr.turn = CG_VRR_Dead( Com_Clamp( -1.0f, 1.0f, vrr.side / VRR_REIN_SIDE ), VRR_DEAD );
		both = vrr.held[VR_HAND_LEFT] ? vrr.pull[VR_HAND_LEFT] : vrr.pull[VR_HAND_RIGHT];
	} else {
		vrr.turn = vr ? Com_Clamp( -1.0f, 1.0f, -vr->stick[moveHand ^ 1][0] ) : 0.0f;
	}

	// both pulled toward you: a step slower - held there, stopped, backing up
	if ( held && both >= VRR_REIN_PULL ) {
		if ( !vrr.pulled ) {
			vrr.pulled = qtrue;
			vrr.pullTime = cg.time;
			CG_VRR_Gait( ( vrr.gait > VRR_GAIT_STOP ) ? vrr.gait - 1 : vrr.gait, "the reins pulled" );
		} else if ( vrr.gait == VRR_GAIT_STOP && cg.time - vrr.pullTime >= VRR_REIN_STOP_MS ) {
			CG_VRR_Gait( VRR_GAIT_BACK, "the reins held pulled" );
		}
	} else if ( vrr.pulled && ( !held || both < VRR_REIN_SLACK ) ) {
		vrr.pulled = qfalse;
		if ( vrr.gait == VRR_GAIT_BACK ) {
			CG_VRR_Gait( VRR_GAIT_STOP, "the reins let back" );
		}
	}

	// a flick of them: a step faster
	if ( held ) {
		const float down = CG_VRR_FlickSpeed( mask, z / held );
		if ( vrr.flickArmed && down >= VRR_FLICK_SPEED && !vrr.pulled &&
			( !vrr.flickTime || cg.time - vrr.flickTime >= VRR_FLICK_GAP || cg.time - vrr.flickTime < 0 ) ) {
			vrr.flickArmed = qfalse;
			vrr.flickTime = cg.time ? cg.time : 1;
			CG_VRR_Gait( vrr.gait + 1, va( "a flick of the reins (%.0f a second)", down ) );
		} else if ( down < VRR_FLICK_REARM ) {
			vrr.flickArmed = qtrue;
		}
	} else {
		memset( vrr.flickHist, 0, sizeof( vrr.flickHist ) );
		vrr.flickArmed = qtrue;
	}

	// its gait, as the command goes: the moving stick pushed rides it (part
	// way: a walk), whatever the hands said - else the hands' gait
	stick = vr ? CG_VRR_Dead( Com_Clamp( -1.0f, 1.0f, vr->stick[moveHand][1] ), VRR_STICK_DEAD ) : 0.0f;
	if ( stick > 0.0f ) {
		vrr.move = 1.0f;
		vrr.cmdGait = ( stick < VRR_STICK_WALK ) ? VR_GAIT_WALK : VR_GAIT_RUN;
	} else if ( stick < 0.0f ) {
		vrr.move = -1.0f;
		vrr.cmdGait = VR_GAIT_RUN;
	} else {
		vrr.move = ( vrr.gait > VRR_GAIT_STOP ) ? 1.0f : ( vrr.gait == VRR_GAIT_BACK ) ? -1.0f : 0.0f;
		vrr.cmdGait = ( vrr.gait == VRR_GAIT_WALK ) ? VR_GAIT_WALK : VR_GAIT_RUN;
	}

	// where a squeeze takes hold of a rein now: an empty hand at where its own
	// is held (none holding it already)
	vrr.zones = 0;
	for ( h = 0; h < 2; h++ ) {
		if ( !vrr.held[h] && vrr.handValid[h] && !CG_VRR_Armed( h ) && Distance( vrr.hand[h], vrr.grip[h] ) <= VRR_REIN_REACH ) {
			vrr.zones |= 1 << h;
		}
	}
	vrr.zoneTime = cg.time;
}

// Hands whose squeeze takes hold of a grip of the bars now (bit per hand):
// the engine's told (VR_SetGrabZones).
int CG_VR_RideZones( void ) {
	if ( !CG_VR_InSeat() ) {
		return 0;
	}
	return ( cg.time - vrr.zoneTime >= 0 && cg.time - vrr.zoneTime <= VRR_WORD_MS ) ? vrr.zones : 0;
}

// The buttons your commands carry (VR_SetCmdButtons): on the seat, your hands
// steer it (bg_vrride.h).
int CG_VR_RideButtons( void ) {
	return CG_VR_InSeat() ? BUTTON_VR_YOKE : 0;
}

// Whether a hand holds the bars or the reins now: its grip lets go of them
// only opened well (VR_GRAB_HOLDS - cg_vrbody.c tells the engine), not as soon
// as your squeeze eases a little.
qboolean CG_VR_RideHolding( void ) {
	return (qboolean)( CG_VR_InSeat() && ( vrr.held[VR_HAND_LEFT] || vrr.held[VR_HAND_RIGHT] ) );
}

// Hands riding it (bit per hand), for the holsters (cg_vrholster.c: nothing
// taken out or put away by them, nothing offered them): holding the bars or
// the reins, or where a squeeze takes hold of them. A hand free of them
// reaches for your holsters as on foot.
int CG_VR_RideBusyHands( void ) {
	int h, busy;

	if ( !CG_VR_InSeat() ) {
		return 0;
	}
	busy = CG_VR_RideZones();
	for ( h = 0; h < 2; h++ ) {
		if ( vrr.held[h] ) {
			busy |= 1 << h;
		}
	}
	return busy;
}

/*
================================================================================

What's drawn, what you feel

================================================================================
*/

// Where a tauntaun's reins meet its head (once a frame, the world's: left,
// right): its head's, as its model has it now - else, not to be found (or
// too far off to be its head), ahead of where they're held.
static void CG_VRR_Bit( centity_t *veh ) {
	vec3_t head, angles, local;
	mdxaBone_t m;
	int i, h;

	for ( i = 0; i < 4; i++ ) {
		const int bolt = trap->G2API_AddBolt( veh->ghoul2, 0, vrrHeadBolts[i] );
		VectorSet( angles, 0.0f, vrr.yaw, 0.0f );
		if ( bolt >= 0 && trap->G2API_GetBoltMatrix( veh->ghoul2, 0, bolt, &m, angles, cg.predictedVehicleState.origin, cg.time,
			cgs.gameModels, veh->modelScale ) ) {
			BG_GiveMeVectorFromMatrix( &m, ORIGIN, head );
			if ( Distance( head, vrr.place ) <= VRR_HEAD_FAR && DotProduct( head, vrr.axis[0] ) > DotProduct( vrr.place, vrr.axis[0] ) ) {
				for ( h = 0; h < 2; h++ ) {
					VectorMA( head, ( h == VR_HAND_LEFT ) ? vrrBitGuess[1] : -vrrBitGuess[1], vrr.axis[1], vrr.bit[h] );
				}
				return;
			}
		}
	}
	for ( h = 0; h < 2; h++ ) {
		local[0] = ( vrr.grip[0][0] + vrr.grip[1][0] ) * 0.5f + vrrBitGuess[0];
		local[1] = ( h == VR_HAND_LEFT ) ? vrrBitGuess[1] : -vrrBitGuess[1];
		local[2] = ( vrr.grip[0][2] + vrr.grip[1][2] ) * 0.5f + vrrBitGuess[2];
		CG_VRR_ToWorld( local, vrr.bit[h] );
	}
}

// A rein: a strap from where it's held to its head.
static void CG_VRR_Strap( const vec3_t from, const vec3_t to ) {
	refEntity_t ent;

	memset( &ent, 0, sizeof( ent ) );
	ent.reType = RT_LINE;
	VectorCopy( from, ent.origin );
	VectorCopy( to, ent.oldorigin );
	ent.radius = 0.35f;
	ent.customShader = cgs.media.whiteShader;
	ent.shaderRGBA[0] = 58;
	ent.shaderRGBA[1] = 40;
	ent.shaderRGBA[2] = 26;
	ent.shaderRGBA[3] = 255;
	ent.shaderTexCoord[0] = ent.shaderTexCoord[1] = 1.0f;
	ent.renderfx = RF_NOSHADOW;
	trap->R_AddRefEntityToScene( &ent );
}

// A tauntaun's reins from your hands (from both, holding them in one: that
// one's; neither: from where they're held) to its head; and your hands,
// your body not drawn on the seat, as gloves: a swoop's on the grips they
// hold (the bars as they're turned), else where they are - as your hands are
// turned (each eye's scene).
static void CG_VRR_Draw( void ) {
	refEntity_t ent;
	vec3_t at, lightAt, from;
	int h;

	if ( vrr.kind == VH_ANIMAL ) {
		for ( h = 0; h < 2; h++ ) {
			const int by = vrr.held[h] ? h : vrr.held[h ^ 1] ? ( h ^ 1 ) : -1;
			if ( by >= 0 && vrr.handValid[by] ) {
				CG_VRR_ToWorld( vrr.hand[by], from );
			} else {
				CG_VRR_ToWorld( vrr.grip[h], from );
			}
			CG_VRR_Strap( from, vrr.bit[h] );
		}
	}
	if ( !vrr.handModel || CG_VR_RideBody() ) {
		return;	// (your body's own hands, on your controllers: cg_vrbody.c)
	}
	CG_VRR_ToWorld( vrr.eyes, lightAt );
	for ( h = 0; h < 2; h++ ) {
		if ( !vrr.handValid[h] ) {
			continue;
		}
		memset( &ent, 0, sizeof( ent ) );
		ent.reType = RT_MODEL;
		ent.hModel = vrr.handModel;
		if ( vrr.held[h] && vrr.kind != VH_ANIMAL ) {
			CG_VRR_GripAt( h, vrr.bars, at );
			CG_VRR_ToWorld( at, ent.origin );
		} else {
			CG_VRR_ToWorld( vrr.hand[h], ent.origin );
		}
		VectorCopy( ent.origin, ent.oldorigin );
		AxisCopy( vrr.handAxis[h], ent.axis );
		VectorCopy( lightAt, ent.lightingOrigin );
		ent.renderfx = RF_LIGHTING_ORIGIN | RF_NOSHADOW | RF_FIRST_PERSON;	// (lit as one, where your head is; only in your eyes)
		trap->R_AddRefEntityToScene( &ent );
	}
}

// What you feel riding it (once a frame): on a swoop a hum in the hands on
// the bars, rising with its speed; a jolt in both as it lands (as hard as it
// came down); a kick in both as it boosts (a tauntaun's sprint: its first
// footfalls say it).
static void CG_VRR_Feel( centity_t *veh ) {
	const vehicleInfo_t *info = veh->m_pVehicle->m_pVehicleInfo;
	const playerState_t *vps = &cg.predictedVehicleState;
	const qboolean air = (qboolean)( vps->groundEntityNum == ENTITYNUM_NONE );
	const qboolean boost = (qboolean)( ( vps->eFlags & EF_JETPACK_ACTIVE ) != 0 );
	const float top = ( info->speedMax > 0.0f ) ? info->speedMax : 1.0f;
	const float hum = VRR_HUM_IDLE + ( VRR_HUM_FAST - VRR_HUM_IDLE ) * Com_Clamp( 0.0f, 1.0f, fabsf( vps->speed ) / top );
	int h;

	for ( h = 0; h < 2 && vrr.kind != VH_ANIMAL; h++ ) {
		if ( vrr.held[h] ) {
			CG_VR_FeelSteady( h, hum, VRR_HUM_GRAIN );
		}
	}
	if ( vrr.feltAir && !air && vrr.feltFall > VRR_LAND_SPEED ) {
		const float hard = Com_Clamp( 0.25f, 1.0f, vrr.feltFall / VRR_LAND_HARD );
		for ( h = 0; h < 2; h++ ) {
			CG_VR_Feel( h, hard, 40, hard * 0.3f, 180 );
		}
		CG_VR_Log( "ride: landed, coming down at %.0f\n", vrr.feltFall );
	}
	if ( boost && !vrr.feltBoost && vrr.kind != VH_ANIMAL ) {
		for ( h = 0; h < 2; h++ ) {
			CG_VR_Feel( h, 0.8f, 60, 0.35f, 350 );
		}
		CG_VR_Log( "ride: boosting\n" );
	}
	vrr.feltAir = air;
	vrr.feltFall = air ? -vps->velocity[2] : 0.0f;
	vrr.feltBoost = boost;
}

// Whether a tauntaun's legs walk or run (or it sprints).
static float CG_VRR_Stride( int legs ) {
	switch ( legs ) {
	case BOTH_VT_WALK_FWD:
	case BOTH_VT_WALK_REV:
		return VRR_STEP_WALK;
	case BOTH_VT_RUN_FWD:
		return VRR_STEP_RUN;
	case BOTH_VT_TURBO:
		return VRR_STEP_SPRINT;
	default:
		return 0.0f;
	}
}

/*
=================
CG_VR_RideAnimEvent

An animation's event (CG_PlayerAnimEventDo): on a tauntaun's seat, its
footfalls - a footstep of the tauntaun you ride, or a sound as its legs walk
or run (its animevents.cfg's steps, whichever it has) - thump in both your
hands, harder at a run; one a foot at most (VRR_STEP_GAP).
=================
*/
void CG_VR_RideAnimEvent( const centity_t *cent, const animevent_t *ev ) {
	float hard;
	int h;

	if ( !cent || !ev || !CG_VR_InSeat() || vrr.kind != VH_ANIMAL || cent->currentState.number != vrr.vehNum ) {
		return;
	}
	if ( ev->eventType != AEV_FOOTSTEP && ev->eventType != AEV_SOUND && ev->eventType != AEV_SOUNDCHAN ) {
		return;
	}
	hard = CG_VRR_Stride( cent->currentState.legsAnim );
	if ( hard <= 0.0f ) {
		return;	// (standing: a snort, not a step)
	}
	if ( vrr.stepTime && cg.time - vrr.stepTime >= 0 && cg.time - vrr.stepTime < VRR_STEP_GAP ) {
		return;
	}
	vrr.stepTime = cg.time ? cg.time : 1;
	vrr.steps++;
	for ( h = 0; h < 2; h++ ) {
		CG_VR_Feel( h, hard, 30, hard * 0.25f, 120 );
	}
}

// The ride in the log (once a frame on the seat): how fast it goes, how far
// the bars are turned and what rides it - every 2 seconds it moves or is
// steered.
static void CG_VRR_LogRide( centity_t *veh ) {
	const vehicleInfo_t *info = veh->m_pVehicle->m_pVehicleInfo;
	const float top = ( info->speedMax > 0.0f ) ? info->speedMax : 1.0f;

	if ( vrr.logTime && cg.time - vrr.logTime >= 0 && cg.time - vrr.logTime < 2000 ) {
		return;
	}
	if ( !cg.predictedVehicleState.speed && !vrr.turn && !vrr.move ) {
		return;
	}
	if ( vrr.kind == VH_ANIMAL ) {
		CG_VR_Log( "ride: %.0f%% of its top speed, %s (turn %.2f; the reins pulled %.1f and %.1f, %.1f to the side), %s; %i footfalls felt\n",
			cg.predictedVehicleState.speed * 100.0f / top, vrrGaitNames[vrr.gait + 1], vrr.turn, vrr.pull[VR_HAND_LEFT],
			vrr.pull[VR_HAND_RIGHT], vrr.side, ( vrr.held[0] && vrr.held[1] ) ? "the reins in both hands" :
			( vrr.held[0] || vrr.held[1] ) ? "the reins in one hand" : "by the sticks", vrr.steps );
		vrr.steps = 0;
	} else {
		CG_VR_Log( "ride: %.0f%% of its top speed, the bars at %.0f (turn %.2f, speeding up %.2f), %s\n",
			cg.predictedVehicleState.speed * 100.0f / top, vrr.bars, vrr.turn, vrr.move,
			( vrr.held[0] && vrr.held[1] ) ? "both hands on the bars" : ( vrr.held[0] || vrr.held[1] ) ? "one hand on the bars" : "by the sticks" );
	}
	vrr.logTime = cg.time ? cg.time : 1;
}

/*
=================
CG_VR_RideFrame

Each frame as it ends (CG_VR_BodyEndFrame: the scene built, before the
engine's told where a squeeze takes hold of something): on the seat, the
bars or the reins (once a frame) and what's drawn of them (each eye's); and
the engine told whether you sit there, which way it faces and how it's
ridden.
=================
*/
void CG_VR_RideFrame( const vrClientState_t *vr ) {
	centity_t *veh;
	vrCockpit_t cp;

	if ( !CG_VR_InSeat() ) {
		vrr.held[0] = vrr.held[1] = qfalse;
		vrr.zones = 0;
		if ( vrr.told && CG_VR_Engine() && trap->ext.VR_SetCockpit ) {
			trap->ext.VR_SetCockpit( NULL );
			CG_VR_Log( "ride: off the seat\n" );
		}
		vrr.told = qfalse;
		return;
	}
	veh = &cg_entities[vrr.vehNum];
	if ( vrr.barsTime != cg.time ) {
		if ( vrr.kind == VH_ANIMAL ) {
			CG_VRR_Reins( vr );
			CG_VRR_Bit( veh );
		} else {
			CG_VRR_Bars( vr );
		}
		CG_VRR_Feel( veh );
		CG_VRR_LogRide( veh );
	}
	CG_VRR_Draw();

	memset( &cp, 0, sizeof( cp ) );
	cp.yaw = vrr.yaw;
	cp.move = vrr.move;
	cp.turn = vrr.turn;
	cp.lookPitch = veh->m_pVehicle->m_pVehicleInfo->lookPitch;
	cp.seat = qtrue;
	cp.gait = vrr.cmdGait;
	trap->ext.VR_SetCockpit( &cp );
	vrr.told = qtrue;
}

// A map begun: on no seat.
void CG_VR_RideInit( void ) {
	trap->Cvar_Register( NULL, "vrr", XSTRING( VR_RIDE_RULE ), CVAR_USERINFO | CVAR_ROM | CVAR_TEMP );	// (these rules: bg_vrride.h)
	vrr.on = qfalse;
	vrr.time = 0;
	vrr.held[0] = vrr.held[1] = qfalse;
	vrr.told = qfalse;
	vrr.weaponHand = -1;
	vrr.weaponHandTime = 0;
}
