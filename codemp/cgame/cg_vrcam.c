/*
===========================================================================
OpenJK VR (multiplayer) - the stream camera: a view of you for the desktop
window - what you record or stream - instead of your left eye's (cg_vrCam).
Two of them:

  Handheld (cg_vrCam 1)  a camera in the game you take hold of, as in VRChat:
                         it comes out in front of you, looking the way you
                         face, its screen toward you; an empty hand's grip
                         squeezed on it takes it (a tick in that hand as it
                         gets there) and it moves and turns as your hand
                         does; let go, it stays there - where it is in the
                         world (cg_vrCamFollow 0), or where it is round you,
                         as you move and turn (1). It can keep turning to keep
                         you in its picture (cg_vrCamLookAt). Its screen, on
                         its back, shows what it sees (a frame behind). Only
                         you see it, in your headset: it isn't in its own
                         picture, nor the body cam's.
  Body cam (cg_vrCam 2)  rides with you, for the action: over your shoulder
                         (cg_vrBodyCam 0 - the right, the left left-handed),
                         behind you (1), on your chest looking ahead (2), or
                         out in front looking back at you (3) - steadied, so
                         it doesn't shake with every turn of your head, and
                         pulled in short of walls (cg_vrBodyCamDist how far
                         out it is).

Its picture is the window's shape and fills it (Desktop View on or off); your
headset shows what it always does. Its view is the frame drawn once more (the
engine's: VR_SetCamera - its camPass, once the eyes' pictures are in the
headset, so they're not held up), as the second eye's is (nothing moves on),
from the camera, with its own field of view (cg_vrCamFov, cg_vrBodyCamFov):
you're in it as others see you - your head on, the gun in your character's
hand (the one at your controller is your eyes' alone), the AT-ST or the swoop
you're on - and what's only for your eyes isn't (the aim dot, holster
markers, the HUD, a cockpit round you). It's steadied as cg_vrCamSmooth says
(0: not at all); cg_vrCamRate 2 draws it every other frame (lighter on the
PC: the window shows the last one meanwhile).

The wheel's Camera ring (cg_vrpose.c), the Camera menu (ui/vr_cam.menu) and
the console's vrcam:
  vrcam              off, handheld, body cam, off... in turn
  vrcam hand         the handheld camera (out already: back in front of you)
  vrcam body         the body cam (on already: its next mount)
  vrcam off          neither: the window shows your view
  vrcam here         the handheld camera, out in front of you again
  vrcam menu         the Camera menu

This file is part of the OpenJK source code and is licensed under the GNU
General Public License version 2, like the rest of OpenJK.
===========================================================================
*/

#include "cg_local.h"

// the camera (metres; its own axes: x out through its lens, y to its left, z up)
#define VRC_BODY_D		0.045f	// its body: front to back...
#define VRC_BODY_W		0.13f	// ...across...
#define VRC_BODY_H		0.085f	// ...up and down
#define VRC_LENS_R		0.025f	// its lens: round...
#define VRC_LENS_LEN	0.035f	// ...and out in front this far
#define VRC_LENS_SIDES	12
#define VRC_SCREEN_W	0.118f	// its screen on its back: at most this wide...
#define VRC_SCREEN_H	0.072f	// ...and this tall (the window's shape in that)
#define VRC_REACH		0.08f	// a hand this near its body takes it
#define VRC_OUT_AHEAD	0.5f	// out: this far in front of your eyes...
#define VRC_OUT_DOWN	0.12f	// ...and this far below them
#define VRC_JUMP		4.0f	// your head this far (or more) from where it was a frame ago: moved there at once (a
								// respawn, a teleport) - the views start afresh there

// the body cam's mounts (metres), round where it hangs from - your eyes, steadied
#define VRC_SHOULDER_SIDE	0.32f	// over the shoulder: out to that side...
#define VRC_SHOULDER_UP		0.12f	// ...this high over your eyes...
#define VRC_SHOULDER_AIM	3.0f	// ...looking at a point this far in front of you...
#define VRC_SHOULDER_DROP	0.2f	// ...this far below your eyes
#define VRC_BEHIND_UP		0.4f	// behind you: this high over your eyes, looking at a point...
#define VRC_BEHIND_AIM		2.0f	// ...this far in front...
#define VRC_BEHIND_DROP		0.3f	// ...this far below them
#define VRC_BEHIND_PIVOT	0.25f	// (pulled in by a wall: no nearer your head than this over it)
#define VRC_CHEST_DOWN		0.28f	// on your chest: this far below your eyes...
#define VRC_CHEST_AHEAD		0.14f	// ...this far in front of them...
#define VRC_CHEST_PITCH		0.6f	// ...looking up and down this much of your head's way (and no more than...
#define VRC_CHEST_PITCH_MAX	40.0f	// ...this, degrees)
#define VRC_FRONT_UP		0.05f	// out in front: a little over your eyes, looking back at them
#define VRC_FRONT_PIVOT		0.3f	// (pulled in by a wall: no nearer your face than this)
#define VRC_WALL			0.08f	// pulled in short of a wall by this much
#define VRC_AT_HEAD			0.25f	// a camera nearer your eyes than this sees from inside your head: it's left off its picture

// how it's steadied, at cg_vrCamSmooth 1 (less as that's less; 0: not at all)
#define VRC_FOLLOW			0.12f	// s: where it hangs from follows your eyes this closely...
#define VRC_FOLLOW_UP		0.3f	// ...up and down a little less closely (a jump, ducking)
#define VRC_TURN			0.9f	// s: it comes round after you as you turn this slowly...
#define VRC_TURN_FREE		30.0f	// ...once you face more than this many degrees from its way...
#define VRC_TURN_SETTLE		2.0f	// ...and settles in behind you this slowly
#define VRC_CHEST_TURN		0.4f	// s: on your chest, it turns with you this closely (no freedom)...
#define VRC_CHEST_FOLLOW	0.06f	// ...and keeps to you this closely

enum { VRC_OFF, VRC_HAND, VRC_BODY, VRC_MODES };
enum { VRC_SHOULDER, VRC_BEHIND, VRC_CHEST, VRC_FRONT, VRC_MOUNTS };

static const char *vrcMountNames[VRC_MOUNTS] = { "over the shoulder", "behind you", "on your chest", "facing you" };

static struct {
	int			frameTime;			// (the frame worked out: cg.time)
	int			mode;				// VRC_* as of that frame
	qboolean	shown;				// the engine told there's one this frame
	int			frames;				// frames shown (cg_vrCamRate: which are drawn)
	// the handheld camera
	qboolean	out;				// it's out, somewhere...
	qboolean	tracked;			// ...where it is round you (tracking space: metres, VR_ToWorld), or the world's
	vec3_t		origin, axis[3];	// ...there
	int			hand;				// the hand holding it (-1: none)...
	vec3_t		holdOrigin;			// ...and where it is in that hand's own axes (its grip's: units)
	vec3_t		holdAxis[3];
	int			zone[2];			// a hand at it: its squeeze takes it...
	int			zones, zoneTime;	// ...the hands offered the engine
	qboolean	grabWas[2];
	vec3_t		at, atAxis[3];		// where it is in the world this frame (drawn there)
	qboolean	atValid;
	// the body cam: a rig hung from your eyes - where it sits and where it
	// looks both from it, so turning swings it round you, you kept in its picture
	qboolean	bodyValid;
	vec3_t		bodyAt;				// where it hangs from: your eyes (steadied)
	float		bodyYaw, bodyPitch;	// the way you face (steadied: lazily)
	float		bodyOut;			// how far out along it the walls let it be: 0 your eyes, 1 its pivot (beside your
									// head), 2 its mount (in short of a wall at once; back out slowly)

	int			loggedW, loggedH;	// (the log: its picture's size as said last...
	int			loggedEvery;		// ...and how often it's drawn)
	// the view (the camera pass's): where from, steadied
	qboolean	viewValid;
	vec3_t		viewOrigin, viewAxis[3];
	float		viewFov;
	vec3_t		lastHead;			// (your eyes, as of last frame: a jump starts the views afresh)
	qboolean	lastHeadValid;
} vrc;

static qhandle_t vrcScreenShader, vrcBodyShader, vrcLightShader;

/*
--------------------------------------------------------------------------------
Bits of maths
--------------------------------------------------------------------------------
*/

// How far toward where it's going a thing eased with this time constant gets in
// dt seconds (none: all the way).
static float CG_VRC_Ease( float tau, float dt ) {
	if ( tau <= 0.0001f ) {
		return 1.0f;
	}
	return 1.0f - expf( -dt / tau );
}

// An axis looking along dir (unit), upright (no roll) - straight up or down,
// facing yaw.
static void CG_VRC_LookAxis( const vec3_t dir, float yaw, vec3_t axis[3] ) {
	vec3_t up = { 0.0f, 0.0f, 1.0f };

	VectorCopy( dir, axis[0] );
	if ( fabsf( dir[2] ) > 0.999f ) {
		VectorSet( up, -cosf( DEG2RAD( yaw ) ) * dir[2], -sinf( DEG2RAD( yaw ) ) * dir[2], 0.0f );
	}
	CrossProduct( up, axis[0], axis[1] );
	VectorNormalize( axis[1] );
	CrossProduct( axis[0], axis[1], axis[2] );
}

// a turned toward b, f of the way (forward and up eased, made square again).
static void CG_VRC_EaseAxis( vec3_t a[3], vec3_t b[3], float f ) {
	vec3_t fwd, up;
	int i;

	for ( i = 0; i < 3; i++ ) {
		fwd[i] = a[0][i] + ( b[0][i] - a[0][i] ) * f;
		up[i] = a[2][i] + ( b[2][i] - a[2][i] ) * f;
	}
	if ( VectorNormalize( fwd ) < 0.001f ) {
		VectorCopy( b[0], fwd );
	}
	CrossProduct( up, fwd, a[1] );
	if ( VectorNormalize( a[1] ) < 0.001f ) {
		AxisCopy( b, a );
		return;
	}
	VectorCopy( fwd, a[0] );
	CrossProduct( a[0], a[1], a[2] );
}

// A pose in the world <-> where it is round you (tracking space: metres, the
// way VR_ToWorld turns it into the world's).
static void CG_VRC_ToWorld( const vrClientState_t *vr, const vec3_t origin, vec3_t axis[3], vec3_t outOrigin, vec3_t outAxis[3] ) {
	VR_ToWorld( vr, cg.refdef.vieworg, cg.refdef.viewaxis, origin, axis, outOrigin, outAxis );
}

static void CG_VRC_FromWorld( const vrClientState_t *vr, const vec3_t origin, vec3_t axis[3], vec3_t outOrigin, vec3_t outAxis[3] ) {
	const float d = DEG2RAD( VR_AxisYaw( cg.refdef.viewaxis ) - vr->referenceYaw );
	const float c = cosf( d ), s = sinf( d );
	const float scale = ( vr->worldScale > 0.001f ) ? 1.0f / vr->worldScale : 0.0f;
	vec3_t rel;
	int i;

	VectorSubtract( origin, cg.refdef.vieworg, rel );
	outOrigin[0] = ( rel[0] * c + rel[1] * s ) * scale;
	outOrigin[1] = ( -rel[0] * s + rel[1] * c ) * scale;
	outOrigin[2] = rel[2] * scale;
	for ( i = 0; i < 3; i++ ) {
		const float x = axis[i][0], y = axis[i][1];
		outAxis[i][0] = x * c + y * s;
		outAxis[i][1] = -x * s + y * c;
		outAxis[i][2] = axis[i][2];
	}
}

// A point's place in an origin's axes, and back.
static void CG_VRC_Local( const vec3_t origin, vec3_t axis[3], const vec3_t p, vec3_t out ) {
	vec3_t d;

	VectorSubtract( p, origin, d );
	out[0] = DotProduct( d, axis[0] );
	out[1] = DotProduct( d, axis[1] );
	out[2] = DotProduct( d, axis[2] );
}

static void CG_VRC_Unlocal( const vec3_t origin, vec3_t axis[3], const vec3_t p, vec3_t out ) {
	VectorCopy( origin, out );
	VectorMA( out, p[0], axis[0], out );
	VectorMA( out, p[1], axis[1], out );
	VectorMA( out, p[2], axis[2], out );
}

/*
--------------------------------------------------------------------------------
What's asked of it
--------------------------------------------------------------------------------
*/

// Which camera (VRC_*), as cg_vrCam says - in a headset, in a game.
static int CG_VRC_Mode( void ) {
	if ( !CG_VR() || !cg.snap || !CG_VR_Engine() || !trap->ext.VR_SetCamera ) {
		return VRC_OFF;
	}
	return Com_Clampi( VRC_OFF, VRC_BODY, cg_vrCam.integer );
}

static int CG_VRC_Mount( void ) {
	return Com_Clampi( 0, VRC_MOUNTS - 1, cg_vrBodyCam.integer );
}

// The frame drawn once more for its view (the engine's camPass).
qboolean CG_VRC_Pass( void ) {
	const vrClientState_t *vr = CG_VR();
	return (qboolean)( vr && vr->camPass );
}

// The handheld camera, out in front of your eyes, looking the way you face (its
// screen toward you) - where it is round you, or in the world (cg_vrCamFollow).
static void CG_VRC_Out( const vrClientState_t *vr ) {
	vec3_t eyes, eyesAxis[3], fwd, at, axis[3];
	float yaw;

	if ( !CG_VR_HeadPose( eyes, eyesAxis ) ) {
		return;
	}
	yaw = VR_AxisYaw( eyesAxis );
	VectorSet( fwd, cosf( DEG2RAD( yaw ) ), sinf( DEG2RAD( yaw ) ), 0.0f );
	VectorMA( eyes, VRC_OUT_AHEAD * vr->worldScale, fwd, at );
	at[2] -= VRC_OUT_DOWN * vr->worldScale;
	CG_VRC_LookAxis( fwd, yaw, axis );
	vrc.out = qtrue;
	vrc.hand = -1;
	vrc.tracked = (qboolean)( cg_vrCamFollow.integer != 0 );
	if ( vrc.tracked ) {
		CG_VRC_FromWorld( vr, at, axis, vrc.origin, vrc.axis );
	} else {
		VectorCopy( at, vrc.origin );
		AxisCopy( axis, vrc.axis );
	}
	vrc.viewValid = qfalse;	// (its view starts there)
	CG_VR_Log( "camera: out in front of you%s\n", vrc.tracked ? " (with you)" : "" );
}

static void CG_VRC_SetMode( int mode ) {
	trap->Cvar_Set( "cg_vrCam", va( "%i", mode ) );
	trap->Cvar_Update( &cg_vrCam );
}

/*
--------------------------------------------------------------------------------
The handheld camera: hands on it
--------------------------------------------------------------------------------
*/

// How far a point is from its body (units; 0 inside).
static float CG_VRC_BodyDist( const vrClientState_t *vr, const vec3_t p ) {
	const float s = vr->worldScale;
	const float half[3] = { ( VRC_BODY_D * 0.5f + VRC_LENS_LEN * 0.5f ) * s, VRC_BODY_W * 0.5f * s, VRC_BODY_H * 0.5f * s };
	vec3_t local, centre;
	float d2 = 0.0f;
	int i;

	VectorMA( vrc.at, VRC_LENS_LEN * 0.5f * s, vrc.atAxis[0], centre );	// (lens and all)
	CG_VRC_Local( centre, vrc.atAxis, p, local );
	for ( i = 0; i < 3; i++ ) {
		const float out = fabsf( local[i] ) - half[i];
		if ( out > 0.0f ) {
			d2 += out * out;
		}
	}
	return sqrtf( d2 );
}

// Let go of (or put down as the camera's switched): resting where it is now -
// round you, or in the world (cg_vrCamFollow).
static void CG_VRC_Rest( const vrClientState_t *vr ) {
	vrc.hand = -1;
	if ( !vrc.atValid ) {
		return;
	}
	vrc.tracked = (qboolean)( vr && cg_vrCamFollow.integer != 0 );
	if ( vrc.tracked ) {
		CG_VRC_FromWorld( vr, vrc.at, vrc.atAxis, vrc.origin, vrc.axis );
	} else {
		VectorCopy( vrc.at, vrc.origin );
		AxisCopy( vrc.atAxis, vrc.axis );
	}
}

// The hands: which can take it (an empty one at it: offered the engine, a tick
// as it gets there), the one that took it (its squeeze where it was offered),
// and letting go.
static void CG_VRC_Hands( const vrClientState_t *vr ) {
	const int claimed = CG_VR_TwoHandZones() | CG_VRH_Zones() | CG_VR_GunZones() | CG_VR_WallZones() |
		CG_VR_SaberDropZones() | CG_VR_WalkerZones() | CG_VR_RideZones();
	const int offered = ( cg.time - vrc.zoneTime >= 0 && cg.time - vrc.zoneTime <= 100 ) ? vrc.zones : 0;
	int h;

	vrc.zones = 0;
	vrc.zoneTime = cg.time;

	// let go of
	if ( vrc.hand >= 0 && !vr->grabbing[vrc.hand] ) {
		const int was = vrc.hand;
		CG_VRC_Rest( vr );
		CG_VR_Feel( was, 0.25f, 15, 0.0f, 0 );	// (let go)
		CG_VR_Log( "camera: let go of%s\n", vrc.tracked ? " (stays with you)" : " (stays there)" );
	}

	for ( h = 0; h < 2; h++ ) {
		const qboolean grabbing = vr->grabbing[h];
		const int was = vrc.zone[h];
		vec3_t grip, gripAxis[3];

		vrc.zone[h] = 0;
		if ( vrc.hand < 0 && grabbing && !vrc.grabWas[h] && ( offered & ( 1 << h ) ) && was &&
			CG_VR_HandGrip( h, grip, gripAxis ) ) {
			// taken: where it is in that hand's own axes, so it doesn't jump
			int i;
			vrc.hand = h;
			CG_VRC_Local( grip, gripAxis, vrc.at, vrc.holdOrigin );
			for ( i = 0; i < 3; i++ ) {
				vrc.holdAxis[i][0] = DotProduct( vrc.atAxis[i], gripAxis[0] );
				vrc.holdAxis[i][1] = DotProduct( vrc.atAxis[i], gripAxis[1] );
				vrc.holdAxis[i][2] = DotProduct( vrc.atAxis[i], gripAxis[2] );
			}
			CG_VR_Feel( h, 0.5f, 25, 0.15f, 50 );	// (in your hand)
			CG_VR_Log( "camera: taken in the %s hand\n", h == VR_HAND_LEFT ? "left" : "right" );
		}
		vrc.grabWas[h] = grabbing;
		if ( vrc.hand == h ) {
			vrc.zones |= 1 << h;	// (still its grab while it's held)
			continue;
		}
		if ( vrc.hand >= 0 || !vr->handValid[h] || ( claimed & ( 1 << h ) ) || !CG_VRH_HandEmpty( h ) ||
			!CG_VR_HandGrip( h, grip, gripAxis ) ) {
			continue;
		}
		if ( CG_VRC_BodyDist( vr, grip ) > VRC_REACH * vr->worldScale ) {
			continue;
		}
		vrc.zone[h] = 1;
		vrc.zones |= 1 << h;
		if ( !was ) {
			CG_VR_Feel( h, 0.3f, 18, 0.0f, 0 );	// (a tick: at it)
		}
	}
}

// Where it is in the world this frame - in the hand that holds it, or resting
// (round you, or the world's).
static void CG_VRC_Place( const vrClientState_t *vr ) {
	vec3_t grip, gripAxis[3];
	int i;

	if ( !vrc.out ) {
		vrc.atValid = qfalse;
		return;
	}
	if ( vrc.hand >= 0 ) {
		if ( CG_VR_HandGrip( vrc.hand, grip, gripAxis ) ) {
			CG_VRC_Unlocal( grip, gripAxis, vrc.holdOrigin, vrc.at );
			for ( i = 0; i < 3; i++ ) {
				VectorScale( gripAxis[0], vrc.holdAxis[i][0], vrc.atAxis[i] );
				VectorMA( vrc.atAxis[i], vrc.holdAxis[i][1], gripAxis[1], vrc.atAxis[i] );
				VectorMA( vrc.atAxis[i], vrc.holdAxis[i][2], gripAxis[2], vrc.atAxis[i] );
			}
			vrc.atValid = qtrue;
		}	// (the hand lost a moment: where it was)
		return;
	}
	// resting: round you or in the world as cg_vrCamFollow says now
	if ( vrc.tracked != (qboolean)( cg_vrCamFollow.integer != 0 ) ) {
		vec3_t o, ax[3];
		if ( vrc.tracked ) {
			CG_VRC_ToWorld( vr, vrc.origin, vrc.axis, o, ax );
		} else {
			CG_VRC_FromWorld( vr, vrc.origin, vrc.axis, o, ax );
		}
		VectorCopy( o, vrc.origin );
		AxisCopy( ax, vrc.axis );
		vrc.tracked = !vrc.tracked;
	}
	if ( vrc.tracked ) {
		CG_VRC_ToWorld( vr, vrc.origin, vrc.axis, vrc.at, vrc.atAxis );
	} else {
		VectorCopy( vrc.origin, vrc.at );
		AxisCopy( vrc.axis, vrc.atAxis );
	}
	vrc.atValid = qtrue;
}

/*
--------------------------------------------------------------------------------
The views
--------------------------------------------------------------------------------
*/

// The handheld camera's view: from it, the way it points - or, resting with
// cg_vrCamLookAt, turned to keep your head in its picture (the camera turned
// with it, as it's drawn).
static void CG_VRC_HandView( const vrClientState_t *vr, float dt, qboolean fresh ) {
	const float smooth = Com_Clamp( 0.0f, 1.0f, cg_vrCamSmooth.value );
	vec3_t want[3], eyes, eyesAxis[3], dir, lens;
	float f;

	if ( !vrc.atValid ) {
		return;
	}
	AxisCopy( vrc.atAxis, want );
	if ( vrc.hand < 0 && cg_vrCamLookAt.integer && CG_VR_HeadPose( eyes, eyesAxis ) ) {
		VectorSubtract( eyes, vrc.at, dir );
		if ( VectorNormalize( dir ) > 1.0f ) {
			CG_VRC_LookAxis( dir, VR_AxisYaw( vrc.atAxis ), want );
		}
	}
	VectorMA( vrc.at, ( VRC_BODY_D * 0.5f + VRC_LENS_LEN ) * vr->worldScale, vrc.atAxis[0], lens );	// (from its lens)
	if ( fresh || !vrc.viewValid ) {
		VectorCopy( lens, vrc.viewOrigin );
		AxisCopy( want, vrc.viewAxis );
	} else {
		// held, it's steadied (your hand's shake); resting, it's where it rests
		f = ( vrc.hand >= 0 ) ? CG_VRC_Ease( smooth * 0.12f, dt ) : 1.0f;
		vrc.viewOrigin[0] += ( lens[0] - vrc.viewOrigin[0] ) * f;
		vrc.viewOrigin[1] += ( lens[1] - vrc.viewOrigin[1] ) * f;
		vrc.viewOrigin[2] += ( lens[2] - vrc.viewOrigin[2] ) * f;
		CG_VRC_EaseAxis( vrc.viewAxis, want, CG_VRC_Ease( smooth * 0.2f, dt ) );
	}
	if ( vrc.hand < 0 && cg_vrCamLookAt.integer ) {
		AxisCopy( vrc.viewAxis, vrc.atAxis );	// (the camera turns as it looks)
		if ( !vrc.tracked ) {
			AxisCopy( vrc.viewAxis, vrc.axis );
		} else {
			vec3_t o, ax[3];
			CG_VRC_FromWorld( vr, vrc.at, vrc.viewAxis, o, ax );
			AxisCopy( ax, vrc.axis );
		}
	}
	vrc.viewFov = Com_Clamp( 10.0f, 130.0f, cg_vrCamFov.value );
	vrc.viewValid = qtrue;
}

// An angle into 0..360 (as AngleNormalize360 does, without its rounding to
// 16 bits - which, a little each frame, would hold an eased angle short).
static float CG_VRC_Wrap360( float a ) {
	a = fmodf( a, 360.0f );
	return ( a < 0.0f ) ? a + 360.0f : a;
}

// A way of facing (degrees) followed lazily: past free degrees from it, it
// comes round after you (tau); within them, it settles in behind you
// (settle). (No freedom: it just follows, tau.)
static float CG_VRC_FollowYaw( float cur, float want, float dt, float tau, float free, float settle ) {
	const float err = AngleSubtract( want, cur );

	if ( err > free ) {
		cur += ( err - free ) * CG_VRC_Ease( tau, dt );
	} else if ( err < -free ) {
		cur += ( err + free ) * CG_VRC_Ease( tau, dt );
	}
	if ( free > 0.0f ) {
		cur += AngleSubtract( want, cur ) * CG_VRC_Ease( settle, dt );
	}
	return CG_VRC_Wrap360( cur );
}

// How far along from a to b (0..1) a camera may go short of a wall (and of
// being in one).
static float CG_VRC_Clear( const vec3_t a, const vec3_t b, float margin ) {
	vec3_t mins, maxs;
	trace_t tr;
	float len = Distance( a, b );

	if ( len < 0.01f ) {
		return 1.0f;
	}
	VectorSet( mins, -4.0f, -4.0f, -4.0f );
	VectorSet( maxs, 4.0f, 4.0f, 4.0f );
	CG_Trace( &tr, a, mins, maxs, b, cg.predictedPlayerState.clientNum, MASK_SOLID );
	if ( tr.startsolid ) {
		return 0.0f;
	}
	if ( tr.fraction >= 1.0f ) {
		return 1.0f;
	}
	return Q_max( 0.0f, len * tr.fraction - margin ) / len;
}

// The body cam's view. A rig hung from your eyes (steadied), facing the way
// you do (lazily: your turns swing it round you, after you - they don't
// sweep its view off you first): its mount and what it looks at are both
// worked out from it, so however it lags, you stay where you are in its
// picture. Walls: it comes in toward a pivot beside your head (over it,
// before your face) - in at once, out again slowly - and only past that,
// toward your eyes.
static void CG_VRC_BodyView( const vrClientState_t *vr, float dt, qboolean fresh ) {
	const float s = vr->worldScale;
	const float smooth = Com_Clamp( 0.0f, 1.0f, cg_vrCamSmooth.value );
	const int mount = CG_VRC_Mount();
	const float reach = Com_Clamp( 0.5f, 4.0f, cg_vrBodyCamDist.value );
	vec3_t eyes, eyesAxis[3], fwd, left, up = { 0.0f, 0.0f, 1.0f }, P, pivot, want, aim, dir, at;
	float yaw, pitch, f, side, out, lb;

	if ( !CG_VR_HeadPose( eyes, eyesAxis ) ) {
		return;
	}
	if ( !CG_VR_BodyFacing( &yaw ) ) {
		yaw = VR_AxisYaw( eyesAxis );	// (no body of yours drawn: the way you look)
	}
	pitch = -RAD2DEG( asinf( Com_Clamp( -1.0f, 1.0f, eyesAxis[0][2] ) ) );

	// the rig: where it hangs from, the way it faces - steadied
	if ( fresh || !vrc.bodyValid ) {
		VectorCopy( eyes, vrc.bodyAt );
		vrc.bodyYaw = yaw;
		vrc.bodyPitch = pitch;
		vrc.bodyOut = 2.0f;
	} else if ( mount == VRC_CHEST ) {
		f = CG_VRC_Ease( VRC_CHEST_FOLLOW * smooth, dt );
		vrc.bodyAt[0] += ( eyes[0] - vrc.bodyAt[0] ) * f;
		vrc.bodyAt[1] += ( eyes[1] - vrc.bodyAt[1] ) * f;
		vrc.bodyAt[2] += ( eyes[2] - vrc.bodyAt[2] ) * f;
		vrc.bodyYaw = CG_VRC_FollowYaw( vrc.bodyYaw, yaw, dt, VRC_CHEST_TURN * smooth, 0.0f, 0.0f );
		vrc.bodyPitch += ( pitch - vrc.bodyPitch ) * CG_VRC_Ease( 0.1f + 0.3f * smooth, dt );
	} else {
		f = CG_VRC_Ease( VRC_FOLLOW * smooth, dt );
		vrc.bodyAt[0] += ( eyes[0] - vrc.bodyAt[0] ) * f;
		vrc.bodyAt[1] += ( eyes[1] - vrc.bodyAt[1] ) * f;
		vrc.bodyAt[2] += ( eyes[2] - vrc.bodyAt[2] ) * CG_VRC_Ease( VRC_FOLLOW_UP * smooth, dt );
		vrc.bodyYaw = CG_VRC_FollowYaw( vrc.bodyYaw, yaw, dt, VRC_TURN * smooth, VRC_TURN_FREE * smooth, VRC_TURN_SETTLE * smooth );
		vrc.bodyPitch = pitch;
	}
	vrc.bodyValid = qtrue;
	VectorCopy( vrc.bodyAt, P );
	VectorSet( fwd, cosf( DEG2RAD( vrc.bodyYaw ) ), sinf( DEG2RAD( vrc.bodyYaw ) ), 0.0f );
	VectorSet( left, -fwd[1], fwd[0], 0.0f );

	// its pivot and its mount, and what it looks at - all off the rig
	switch ( mount ) {
	case VRC_BEHIND:
		VectorMA( P, VRC_BEHIND_PIVOT * s, up, pivot );
		VectorMA( P, -reach * s, fwd, want );
		VectorMA( want, VRC_BEHIND_UP * s, up, want );
		VectorMA( P, VRC_BEHIND_AIM * s, fwd, aim );
		VectorMA( aim, -VRC_BEHIND_DROP * s, up, aim );
		break;
	case VRC_CHEST:
		VectorMA( P, -VRC_CHEST_DOWN * s, up, pivot );
		VectorMA( pivot, VRC_CHEST_AHEAD * s, fwd, want );
		VectorCopy( want, aim );	// (its way: below)
		break;
	case VRC_FRONT:
		VectorMA( P, VRC_FRONT_PIVOT * s, fwd, pivot );
		VectorMA( pivot, VRC_FRONT_UP * s, up, pivot );
		VectorMA( P, reach * s, fwd, want );
		VectorMA( want, VRC_FRONT_UP * s, up, want );
		VectorCopy( P, aim );
		break;
	default:	// over the shoulder: the gun hand's
		side = ( CG_VR_GunHand() == VR_HAND_LEFT ) ? 1.0f : -1.0f;
		VectorMA( P, side * VRC_SHOULDER_SIDE * s, left, pivot );
		VectorMA( pivot, VRC_SHOULDER_UP * s, up, pivot );
		VectorMA( pivot, -reach * s, fwd, want );
		VectorMA( P, VRC_SHOULDER_AIM * s, fwd, aim );
		VectorMA( aim, -VRC_SHOULDER_DROP * s, up, aim );
		break;
	}

	// as far out as the walls let it: from your eyes to the pivot, then on to
	// the mount (in at once; back out slowly)
	lb = Distance( pivot, want );
	f = CG_VRC_Clear( eyes, pivot, VRC_WALL * s );
	out = ( f < 1.0f ) ? f : 1.0f + CG_VRC_Clear( pivot, want, VRC_WALL * s );
	if ( fresh || out < vrc.bodyOut ) {
		vrc.bodyOut = out;
	} else {
		vrc.bodyOut += ( out - vrc.bodyOut ) * CG_VRC_Ease( 0.35f, dt );
	}
	if ( vrc.bodyOut <= 1.0f || lb < 0.01f ) {
		VectorSubtract( pivot, eyes, dir );
		VectorMA( eyes, Q_min( vrc.bodyOut, 1.0f ), dir, at );
	} else {
		VectorSubtract( want, pivot, dir );
		VectorMA( pivot, vrc.bodyOut - 1.0f, dir, at );
	}

	// the way it looks
	if ( mount == VRC_CHEST ) {
		const float p = Com_Clamp( -VRC_CHEST_PITCH_MAX, VRC_CHEST_PITCH_MAX, vrc.bodyPitch * VRC_CHEST_PITCH );
		VectorSet( dir, cosf( DEG2RAD( p ) ) * fwd[0], cosf( DEG2RAD( p ) ) * fwd[1], -sinf( DEG2RAD( p ) ) );
	} else {
		VectorSubtract( aim, at, dir );
		if ( VectorNormalize( dir ) < 1.0f ) {
			VectorCopy( fwd, dir );
		}
	}
	VectorCopy( at, vrc.viewOrigin );
	CG_VRC_LookAxis( dir, vrc.bodyYaw, vrc.viewAxis );
	vrc.viewFov = Com_Clamp( 10.0f, 130.0f, cg_vrBodyCamFov.value );
	vrc.viewValid = qtrue;
}

/*
--------------------------------------------------------------------------------
Every frame
--------------------------------------------------------------------------------
*/

static void CG_VRC_Draw( const vrClientState_t *vr );

// Worked out once a frame (the first eye's: CG_VR_BodyEndFrame) - the hands on
// it, where it is, its view, and the engine told; drawn in each eye.
void CG_VRC_Frame( const vrClientState_t *vr ) {
	int mode, rate, how = 0;
	float dt;
	qboolean fresh = qfalse;
	vec3_t eyes, eyesAxis[3];

	if ( cg.vrCamPass ) {
		return;	// (its own view: it isn't in it)
	}
	if ( cg.secondEye || vrc.frameTime == cg.time ) {
		if ( vr && vrc.mode == VRC_HAND ) {
			CG_VRC_Draw( vr );	// (the second eye: as worked out)
		}
		if ( !cg.secondEye && vr && vrc.shown && CG_VR_Engine() && trap->ext.VR_SetCamera ) {
			// (the game holding still - a game on this PC stops under a menu, and
			// starts again as it shuts: the frame drawn again, the camera's picture
			// with it, not your eyes' a moment)
			trap->ext.VR_SetCamera( VR_CAM_SHOW | VR_CAM_DRAW );
		}
		return;
	}
	dt = Com_Clamp( 0.0f, 0.1f, ( cg.time - vrc.frameTime ) * 0.001f );
	if ( cg.time < vrc.frameTime ) {
		dt = 0.0f;	// (time went back: a new level)
	}
	vrc.frameTime = cg.time;

	mode = vr ? CG_VRC_Mode() : VRC_OFF;
	if ( mode != vrc.mode ) {
		fresh = qtrue;
		if ( mode == VRC_HAND && !vrc.out ) {
			CG_VRC_Out( vr );
		}
		if ( vrc.mode == VRC_HAND && vrc.hand >= 0 ) {
			CG_VRC_Rest( vr );	// (switched while it's held: put down where it is)
		}
		vrc.mode = mode;
		CG_VR_Log( "camera: %s\n", mode == VRC_HAND ? "handheld" : mode == VRC_BODY ? va( "body cam, %s", vrcMountNames[CG_VRC_Mount()] ) :
			"off - the window shows your view" );
	}
	if ( mode == VRC_OFF ) {
		if ( !cg_vrCam.integer ) {
			vrc.out = qfalse;	// (turned off: the handheld camera put away - out in front of you again next time)
		}
		vrc.zones = 0;
		vrc.zone[0] = vrc.zone[1] = 0;
		if ( vrc.hand >= 0 ) {
			CG_VRC_Rest( vr );
		}
		vrc.viewValid = vrc.bodyValid = qfalse;
		vrc.shown = qfalse;
		vrc.lastHeadValid = qfalse;
		if ( CG_VR_Engine() && trap->ext.VR_SetCamera ) {
			trap->ext.VR_SetCamera( 0 );
		}
		return;
	}

	// a jump (respawned, teleported): the views start afresh there
	if ( CG_VR_HeadPose( eyes, eyesAxis ) ) {
		if ( vrc.lastHeadValid && Distance( eyes, vrc.lastHead ) > VRC_JUMP * vr->worldScale ) {
			fresh = qtrue;
		}
		VectorCopy( eyes, vrc.lastHead );
		vrc.lastHeadValid = qtrue;
	}

	if ( mode == VRC_HAND ) {
		CG_VRC_Place( vr );
		CG_VRC_Hands( vr );
		CG_VRC_Place( vr );	// (taken or let go of just now: from there)
		CG_VRC_HandView( vr, dt, fresh );
		CG_VRC_Draw( vr );
	} else {
		vrc.zones = 0;
		vrc.zone[0] = vrc.zone[1] = 0;
		CG_VRC_BodyView( vr, dt, fresh );
	}

	// the engine: its picture in the window, drawn afresh this frame (or every
	// other one, cg_vrCamRate 2)
	rate = Com_Clampi( 1, 4, cg_vrCamRate.integer );
	if ( vrc.viewValid ) {
		how = VR_CAM_SHOW;
		if ( !vrc.shown || ( vrc.frames % rate ) == 0 ) {
			how |= VR_CAM_DRAW;
		}
		vrc.frames++;
	}
	vrc.shown = (qboolean)( how != 0 );
	trap->ext.VR_SetCamera( how );

	// (for the log: its picture's size, and the engine drawing it less often
	// while your frames come late - the headset showing one twice)
	if ( vrc.shown && vr->camPictured && ( vr->camWidth != vrc.loggedW || vr->camHeight != vrc.loggedH ) ) {
		vrc.loggedW = vr->camWidth;
		vrc.loggedH = vr->camHeight;
		CG_VR_Log( "camera: its picture %dx%d (the window's shape)\n", vr->camWidth, vr->camHeight );
	}
	if ( vrc.shown && vr->camEvery != vrc.loggedEvery && ( vrc.loggedEvery || vr->camEvery > 1 ) ) {
		if ( vr->camEvery > 1 ) {
			CG_VR_Log( "camera: drawn every %s frame - your frames were coming late\n",
				vr->camEvery == 2 ? "2nd" : vr->camEvery == 3 ? "3rd" : va( "%dth", vr->camEvery ) );
		} else {
			CG_VR_Log( "camera: drawn every frame again\n" );
		}
		vrc.loggedEvery = vr->camEvery;
	}
}

// The hands whose squeeze takes it (the engine's grabs) - and while one holds
// it, its grip holds it (VR_GRAB_HOLDS: let go of only well open).
int CG_VRC_Zones( void ) {
	return ( vrc.mode == VRC_HAND && cg.time - vrc.zoneTime >= 0 && cg.time - vrc.zoneTime <= 100 ) ? vrc.zones : 0;
}

qboolean CG_VRC_Holding( void ) {
	return (qboolean)( vrc.mode == VRC_HAND && vrc.hand >= 0 );
}

// The camera's at your head (a wall's brought the body cam in to it; the
// handheld one held up to your face): its picture would be from inside your
// head - it's left off (cg_vrbody.c), as it is off your eyes'.
qboolean CG_VRC_AtHead( void ) {
	const vrClientState_t *vr = CG_VR();
	vec3_t eyes, eyesAxis[3];

	if ( !vr || !vrc.viewValid || !CG_VR_HeadPose( eyes, eyesAxis ) ) {
		return qfalse;
	}
	return (qboolean)( Distance( vrc.viewOrigin, eyes ) < VRC_AT_HEAD * vr->worldScale );
}

// A level begun: nothing kept (the handheld camera's put away).
void CG_VRC_Init( void ) {
	memset( &vrc, 0, sizeof( vrc ) );
	vrc.hand = -1;
	vrc.mode = VRC_OFF;
	vrcScreenShader = trap->R_RegisterShader( "gfx/vr/cam_screen" );
	vrcBodyShader = trap->R_RegisterShader( "gfx/vr/cam_body" );
	vrcLightShader = trap->R_RegisterShader( "gfx/vr/cam_light" );
}

/*
--------------------------------------------------------------------------------
The camera pass: its view
--------------------------------------------------------------------------------
*/

// Its view, drawn (CG_DrawActive, in its pass): the scene from the camera
// (from your eyes, while it has none).
void CG_VRC_RenderView( void ) {
	refdef_t rd = cg.refdef;

	if ( vrc.viewValid ) {
		VectorCopy( vrc.viewOrigin, rd.vieworg );
		AxisCopy( vrc.viewAxis, rd.viewaxis );
		rd.fov_x = vrc.viewFov;
	} else {
		vec3_t eyes, eyesAxis[3];
		if ( CG_VR_HeadPose( eyes, eyesAxis ) ) {
			VectorCopy( eyes, rd.vieworg );
			AxisCopy( eyesAxis, rd.viewaxis );
		}
		rd.fov_x = Com_Clamp( 10.0f, 130.0f, cg_vrCamFov.value );
	}
	rd.fov_y = rd.fov_x;	// (the renderer makes it the picture's shape)
	trap->R_RenderScene( &rd );
}

// The sky's own view (CG_DrawSkyBoxPortal, in its pass): looking its way,
// moved as it moves - from where the camera is, not your eyes.
const float *CG_VRC_ViewFrom( const float *eyes ) {
	return ( cg.vrCamPass && vrc.viewValid ) ? vrc.viewOrigin : eyes;
}

void CG_VRC_SkyView( refdef_t *rd ) {
	if ( !cg.vrCamPass || !vrc.viewValid ) {
		return;
	}
	AxisCopy( vrc.viewAxis, rd->viewaxis );
	rd->fov_x = vrc.viewFov;
	rd->fov_y = vrc.viewFov;
}

/*
--------------------------------------------------------------------------------
The handheld camera, drawn (in your eyes only - not in its own view)
--------------------------------------------------------------------------------
*/

typedef struct {
	vec3_t	ambient, directed, dir;	// the light where it is
	qboolean	lit;
	float	bright;					// (a hand at it: a little brighter)
} vrcLight_t;

// A face of it: corners (world), its colour shaded as it faces the light.
static void CG_VRC_Face( const vrcLight_t *l, qhandle_t shader, int n, vec3_t pts[], const vec3_t normal, const byte rgb[3],
	const float st[][2] ) {
	polyVert_t v[VRC_LENS_SIDES + 2];
	vec3_t light;
	float shade;
	int i, k;

	if ( n > (int)ARRAY_LEN( v ) ) {
		return;
	}
	if ( l->lit ) {
		const float d = Q_max( 0.0f, DotProduct( normal, l->dir ) );
		for ( k = 0; k < 3; k++ ) {
			light[k] = Com_Clamp( 0.25f, 1.6f, ( l->ambient[k] + l->directed[k] * d ) / 255.0f * 1.3f );
		}
	} else {
		VectorSet( light, 1.0f, 1.0f, 1.0f );
	}
	shade = ( 0.75f + 0.25f * normal[2] ) * l->bright;	// (a little light from above, too)
	for ( i = 0; i < n; i++ ) {
		VectorCopy( pts[i], v[i].xyz );
		v[i].st[0] = st ? st[i][0] : 0.0f;
		v[i].st[1] = st ? st[i][1] : 0.0f;
		for ( k = 0; k < 3; k++ ) {
			v[i].modulate[k] = (byte)Com_Clampi( 0, 255, (int)( rgb[k] * light[k] * shade ) );
		}
		v[i].modulate[3] = 255;
	}
	trap->R_AddPolysToScene( shader, n, v, 1 );
}

// A box face of it: the side along axis a (sign sg), half-sizes h (units).
static void CG_VRC_BoxFace( const vrcLight_t *l, const vec3_t c, vec3_t ax[3], const float h[3], int a, float sg, const byte rgb[3] ) {
	const int b = ( a + 1 ) % 3, d = ( a + 2 ) % 3;
	static const float corner[4][2] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
	vec3_t pts[4], normal;
	int i;

	VectorScale( ax[a], sg, normal );
	for ( i = 0; i < 4; i++ ) {
		const int k = ( sg > 0.0f ) ? i : 3 - i;
		VectorMA( c, sg * h[a], ax[a], pts[i] );
		VectorMA( pts[i], corner[k][0] * h[b], ax[b], pts[i] );
		VectorMA( pts[i], corner[k][1] * h[d], ax[d], pts[i] );
	}
	CG_VRC_Face( l, vrcBodyShader, 4, pts, normal, rgb, NULL );
}

static void CG_VRC_Draw( const vrClientState_t *vr ) {
	static const byte bodyRgb[3] = { 58, 60, 66 }, trimRgb[3] = { 30, 30, 34 }, glassRgb[3] = { 34, 48, 72 },
		blackRgb[3] = { 6, 6, 8 };
	const float s = vr->worldScale;
	vrcLight_t l;
	vec3_t ax[3], c, lensBase, lensTip, pts[VRC_LENS_SIDES], ring[VRC_LENS_SIDES], screenC;
	float h[3], sw, sh, aspect;
	int i;

	if ( !vrc.out || !vrc.atValid || cg.vrCamPass || !vrcBodyShader ) {
		return;
	}
	memset( &l, 0, sizeof( l ) );
	l.lit = (qboolean)( trap->R_LightForPoint( vrc.at, l.ambient, l.directed, l.dir ) != 0 );
	l.bright = ( vrc.zone[0] || vrc.zone[1] || vrc.hand >= 0 ) ? 1.35f : 1.0f;	// (a hand at it, or holding it)
	AxisCopy( vrc.atAxis, ax );

	// its body: the box, centred a little behind its front
	h[0] = VRC_BODY_D * 0.5f * s;
	h[1] = VRC_BODY_W * 0.5f * s;
	h[2] = VRC_BODY_H * 0.5f * s;
	VectorCopy( vrc.at, c );
	CG_VRC_BoxFace( &l, c, ax, h, 0, -1.0f, trimRgb );	// (its back: the screen's frame)
	CG_VRC_BoxFace( &l, c, ax, h, 0, 1.0f, bodyRgb );
	CG_VRC_BoxFace( &l, c, ax, h, 1, 1.0f, bodyRgb );
	CG_VRC_BoxFace( &l, c, ax, h, 1, -1.0f, bodyRgb );
	CG_VRC_BoxFace( &l, c, ax, h, 2, 1.0f, bodyRgb );
	CG_VRC_BoxFace( &l, c, ax, h, 2, -1.0f, trimRgb );

	// its lens: round, out of its front, the glass at its end
	VectorMA( c, h[0], ax[0], lensBase );
	VectorMA( lensBase, VRC_LENS_LEN * s, ax[0], lensTip );
	for ( i = 0; i < VRC_LENS_SIDES; i++ ) {
		const float a = 2.0f * M_PI * i / VRC_LENS_SIDES;
		vec3_t off;
		VectorScale( ax[1], cosf( a ) * VRC_LENS_R * s, off );
		VectorMA( off, sinf( a ) * VRC_LENS_R * s, ax[2], off );
		VectorAdd( lensBase, off, ring[i] );
		VectorAdd( lensTip, off, pts[i] );
	}
	for ( i = 0; i < VRC_LENS_SIDES; i++ ) {
		const int j = ( i + 1 ) % VRC_LENS_SIDES;
		vec3_t quad[4], normal, mid;
		VectorCopy( ring[i], quad[0] );
		VectorCopy( ring[j], quad[1] );
		VectorCopy( pts[j], quad[2] );
		VectorCopy( pts[i], quad[3] );
		VectorAdd( ring[i], ring[j], mid );
		VectorScale( mid, 0.5f, mid );
		VectorSubtract( mid, lensBase, normal );
		VectorNormalize( normal );
		CG_VRC_Face( &l, vrcBodyShader, 4, quad, normal, trimRgb, NULL );
	}
	CG_VRC_Face( &l, vrcBodyShader, VRC_LENS_SIDES, pts, ax[0], glassRgb, NULL );	// (the glass)

	// its screen, on its back: what it sees (the window's shape) - black till
	// there's a picture
	aspect = Com_Clamp( 0.5f, 4.0f, vr->camAspect );
	sw = VRC_SCREEN_W;
	sh = sw / aspect;
	if ( sh > VRC_SCREEN_H ) {
		sh = VRC_SCREEN_H;
		sw = sh * aspect;
	}
	sw *= 0.5f * s;
	sh *= 0.5f * s;
	VectorMA( c, -h[0] - 0.002f * s, ax[0], screenC );
	{
		vec3_t quad[4], back;
		float st[4][2];
		const qboolean pictured = (qboolean)( vr->camPictured && vrcScreenShader );
		// (looked at from behind it, the way it looks: its left is yours)
		VectorMA( screenC, sw, ax[1], quad[0] );	// top left (the camera's left: y)
		VectorMA( quad[0], sh, ax[2], quad[0] );
		VectorMA( screenC, -sw, ax[1], quad[1] );	// top right
		VectorMA( quad[1], sh, ax[2], quad[1] );
		VectorMA( screenC, -sw, ax[1], quad[2] );	// bottom right
		VectorMA( quad[2], -sh, ax[2], quad[2] );
		VectorMA( screenC, sw, ax[1], quad[3] );	// bottom left
		VectorMA( quad[3], -sh, ax[2], quad[3] );
		// the picture as it sees it (its top: t1 - the picture's rows from its bottom)
		st[0][0] = vr->camTex[0];	st[0][1] = vr->camTex[3];
		st[1][0] = vr->camTex[2];	st[1][1] = vr->camTex[3];
		st[2][0] = vr->camTex[2];	st[2][1] = vr->camTex[1];
		st[3][0] = vr->camTex[0];	st[3][1] = vr->camTex[1];
		VectorScale( ax[0], -1.0f, back );
		if ( pictured ) {
			polyVert_t v[4];
			for ( i = 0; i < 4; i++ ) {
				VectorCopy( quad[i], v[i].xyz );
				v[i].st[0] = st[i][0];
				v[i].st[1] = st[i][1];
				v[i].modulate[0] = v[i].modulate[1] = v[i].modulate[2] = v[i].modulate[3] = 255;
			}
			trap->R_AddPolysToScene( vrcScreenShader, 4, v, 1 );
		} else {
			CG_VRC_Face( &l, vrcBodyShader, 4, quad, back, blackRgb, NULL );
		}
	}

	// its lamp: on top, at the front, on its right - red, breathing
	if ( vrcLightShader ) {
		const float pulse = 0.65f + 0.35f * sinf( cg.time * 0.004f );
		const float r = 0.006f * s;
		vec3_t lamp, quad[4];
		polyVert_t v[4];
		VectorMA( c, h[2] + 0.001f * s, ax[2], lamp );
		VectorMA( lamp, h[0] * 0.5f, ax[0], lamp );
		VectorMA( lamp, -h[1] * 0.7f, ax[1], lamp );
		VectorMA( lamp, -r, ax[0], quad[0] );
		VectorMA( quad[0], -r, ax[1], quad[0] );
		VectorMA( lamp, r, ax[0], quad[1] );
		VectorMA( quad[1], -r, ax[1], quad[1] );
		VectorMA( lamp, r, ax[0], quad[2] );
		VectorMA( quad[2], r, ax[1], quad[2] );
		VectorMA( lamp, -r, ax[0], quad[3] );
		VectorMA( quad[3], r, ax[1], quad[3] );
		for ( i = 0; i < 4; i++ ) {
			VectorCopy( quad[i], v[i].xyz );
			v[i].st[0] = v[i].st[1] = 0.0f;
			v[i].modulate[0] = (byte)( 255 * pulse );
			v[i].modulate[1] = (byte)( 30 * pulse );
			v[i].modulate[2] = (byte)( 20 * pulse );
			v[i].modulate[3] = 255;
		}
		trap->R_AddPolysToScene( vrcLightShader, 4, v, 1 );
	}
}

/*
--------------------------------------------------------------------------------
Asked for: the console, the wheel, the menu
--------------------------------------------------------------------------------
*/

// The wheel's and the console's: VRC_DO_*.
void CG_VRC_Do( int what ) {
	const vrClientState_t *vr = CG_VR();
	const int mode = Com_Clampi( VRC_OFF, VRC_BODY, cg_vrCam.integer );

	switch ( what ) {
	case VRC_DO_CYCLE:
		CG_VRC_SetMode( ( mode + 1 ) % VRC_MODES );
		break;
	case VRC_DO_HAND:
	case VRC_DO_HERE:
		if ( mode == VRC_HAND || what == VRC_DO_HERE ) {
			if ( vr ) {
				CG_VRC_Out( vr );	// (back in front of you)
			} else {
				vrc.out = qfalse;	// (out once it can be)
			}
		}
		CG_VRC_SetMode( VRC_HAND );
		break;
	case VRC_DO_BODY:
		if ( mode == VRC_BODY ) {
			trap->Cvar_Set( "cg_vrBodyCam", va( "%i", ( CG_VRC_Mount() + 1 ) % VRC_MOUNTS ) );
			trap->Cvar_Update( &cg_vrBodyCam );
			vrc.bodyValid = qfalse;
			CG_VR_Log( "camera: body cam, %s\n", vrcMountNames[CG_VRC_Mount()] );
		}
		CG_VRC_SetMode( VRC_BODY );
		break;
	case VRC_DO_OFF:
		CG_VRC_SetMode( VRC_OFF );
		break;
	case VRC_DO_LOOK:
		trap->Cvar_Set( "cg_vrCamLookAt", cg_vrCamLookAt.integer ? "0" : "1" );
		trap->Cvar_Update( &cg_vrCamLookAt );
		break;
	case VRC_DO_FOLLOW:
		trap->Cvar_Set( "cg_vrCamFollow", cg_vrCamFollow.integer ? "0" : "1" );
		trap->Cvar_Update( &cg_vrCamFollow );
		break;
	case VRC_DO_MENU:
		trap->SendConsoleCommand( "ui_openmenu vr_cam\n" );	// (ui/vr_cam.menu)
		break;
	}
}

// The wheel's Camera ring: what a slot reads now (cg_vrpose.c).
const char *CG_VRC_Label( int what ) {
	const int mode = Com_Clampi( VRC_OFF, VRC_BODY, cg_vrCam.integer );

	switch ( what ) {
	case VRC_DO_HAND:
		return ( mode == VRC_HAND ) ? "Camera: here" : "Handheld camera";
	case VRC_DO_BODY:
		return ( mode == VRC_BODY ) ? va( "Body cam: %s", vrcMountNames[( CG_VRC_Mount() + 1 ) % VRC_MOUNTS] ) : "Body cam";
	case VRC_DO_OFF:
		return "Camera off";
	case VRC_DO_LOOK:
		return cg_vrCamLookAt.integer ? "Stop looking at me" : "Look at me";
	case VRC_DO_FOLLOW:
		return cg_vrCamFollow.integer ? "Stay put" : "Come with me";
	case VRC_DO_MENU:
		return "Camera menu";
	default:
		return "";
	}
}

// Why a slot can't be used now (NULL: it can).
const char *CG_VRC_Why( int what ) {
	const int mode = Com_Clampi( VRC_OFF, VRC_BODY, cg_vrCam.integer );

	if ( !CG_VR_Engine() || !trap->ext.VR_SetCamera ) {
		return "Not with this engine";
	}
	if ( !CG_VR() && what != VRC_DO_MENU && what != VRC_DO_OFF ) {
		return "In the headset only";
	}
	switch ( what ) {
	case VRC_DO_OFF:
		return ( mode == VRC_OFF ) ? "It's off" : NULL;
	case VRC_DO_LOOK:
	case VRC_DO_FOLLOW:
		return ( mode == VRC_HAND ) ? NULL : "The handheld camera's";
	default:
		return NULL;
	}
}

// vrcam [hand|body|off|here|menu]
void CG_VRC_Command_f( void ) {
	const char *arg = CG_Argv( 1 );

	if ( !arg[0] ) {
		CG_VRC_Do( VRC_DO_CYCLE );
	} else if ( !Q_stricmp( arg, "hand" ) || !Q_stricmp( arg, "handheld" ) || !Q_stricmp( arg, "1" ) ) {
		CG_VRC_Do( VRC_DO_HAND );
	} else if ( !Q_stricmp( arg, "body" ) || !Q_stricmp( arg, "2" ) ) {
		CG_VRC_Do( VRC_DO_BODY );
	} else if ( !Q_stricmp( arg, "off" ) || !Q_stricmp( arg, "0" ) ) {
		CG_VRC_Do( VRC_DO_OFF );
	} else if ( !Q_stricmp( arg, "here" ) ) {
		CG_VRC_Do( VRC_DO_HERE );
	} else if ( !Q_stricmp( arg, "menu" ) ) {
		CG_VRC_Do( VRC_DO_MENU );
	} else {
		Com_Printf( "vrcam [hand|body|off|here|menu]: the stream camera - with nothing after it, the next one\n" );
		return;
	}
	if ( !CG_VR() && Q_stricmp( arg, "menu" ) ) {
		Com_Printf( "(the stream camera's for the headset: in VR, the desktop window shows what it sees)\n" );
	}
}
