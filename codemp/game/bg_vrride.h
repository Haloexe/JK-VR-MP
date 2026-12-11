/*
===========================================================================
OpenJK VR (multiplayer) - riding a swoop or a tauntaun from its seat in VR:
what the server (g_vrwalker.c, SpeederNPC.c, AnimalNPC.c, bg_pmove.c) and
the rider's own game (cg_vrride.c: the seat, the bars, the reins, the view
from there) go by alike.

A VR player riding a swoop (a speeder) or a tauntaun (an animal) sits on
it, where its rider sits, and steers it with their hands - a swoop's bars
turned, a tauntaun's reins pulled - or the sticks; their head only looks
round. On a server of this build that lets them ("vrRide 1" in its
serverinfo: g_vrRide) their commands say so (BUTTON_VR_YOKE, the bit an
AT-ST's yoke goes by: bg_vrwalker.h; how far their hands turn it, their
rightmove: + right, - left) - only ever a VR player's: their game sends it
from their hands alone, and the server takes it only from a player whose
game says it goes by these rules ("vrr 1" in their userinfo: g_vrwalker.c)
- and then:
- it turns as far as their hands turn it, never toward where they look:
  turned all the way, as fast as the game turns it toward a view far round
  at that speed (its sharpest turn: ProcessOrientCommands). A swoop doesn't
  turn standing, as in the game; a tauntaun turns on the spot, slowly
  (VR_RIDE_STAND_TURN).
- a swoop in the air or on water doesn't tip with where they look (it does
  with a mouse's view: bg_pmove.c PM_SetVehicleAngles).
Anywhere else they ride it as the game has it: it turns toward where they
look - as everyone not in VR does, always.

This file is part of the OpenJK source code and is licensed under the GNU
General Public License version 2, like the rest of OpenJK.
===========================================================================
*/

#ifndef BG_VRRIDE_H
#define BG_VRRIDE_H

#include "bg_vrwalker.h"	// (BUTTON_VR_YOKE)

// These rules, as a server and a player's game say they go by them: the
// serverinfo's "vrRide" (g_vrRide on) and the userinfo's "vrr" (every game of
// this build: in VR it rides swoops and tauntauns from the seat). Keys of
// their own, not "vrWalker" and "vrw": the games and servers before these
// rules take those as the AT-ST's alone, and as 1 exactly.
#define VR_RIDE_RULE			1

// How fast a tauntaun turns on the spot (or as it sets off) with a rein
// pulled all the way: degrees each 60th of a second (45 a second - the AT-ST's
// turning on the spot, about)
#define VR_RIDE_STAND_TURN		0.75f

// Whether a vehicle seats a VR rider: a speeder (a swoop) or an animal (a
// tauntaun) - not a fighter, nor a walker (an AT-ST has its cockpit:
// bg_vrwalker.h).
static QINLINE qboolean BG_VRRideSeat( const vehicleInfo_t *info ) {
	return (qboolean)( info && ( info->type == VH_SPEEDER || info->type == VH_ANIMAL ) );
}

// Whether a vehicle's command is a VR rider's hands steering it (the bit on a
// vehicle with a seat): its turn goes by them, their view only looks.
static QINLINE qboolean BG_VRRideSteers( const vehicleInfo_t *info, const usercmd_t *cmd ) {
	return (qboolean)( cmd && ( cmd->buttons & BUTTON_VR_YOKE ) && BG_VRRideSeat( info ) );
}

// How far the hands turn it (-1..1, + left - the way its yaw goes: their
// rightmove's - right), as the command says.
static QINLINE float BG_VRRideTurn( const usercmd_t *cmd ) {
	return Com_Clamp( -1.0f, 1.0f, -cmd->rightmove / 127.0f );	// (-128: as -127)
}

// How far it turns (degrees, + left) in a frame of 'timeMod' 60ths of a
// second, its rider's hands turning it as far as 'turn' (-1..1, + left), going
// at 'speed': turned all the way, as fast as the game turns it toward a view
// far round at this speed - ProcessOrientCommands' turn toward a view 180
// degrees round (as far as a view can be), scaled by its speed, no more than
// turningSpeed * 4 (its "magic number"), a fifth of that a 60th of a second.
// A tauntaun at least VR_RIDE_STAND_TURN, standing too.
static QINLINE float BG_VRRideYawStep( const vehicleInfo_t *info, float speed, float turn, float timeMod ) {
	const float maxDif = info->turningSpeed * 4.0f;
	float sharpest = 0.0f, rate;

	if ( info->speedMax > 0.0f ) {
		sharpest = 180.0f * fabsf( speed ) / info->speedMax;
	}
	if ( sharpest > maxDif ) {
		sharpest = maxDif;
	}
	rate = sharpest * 0.2f;
	if ( info->type == VH_ANIMAL && rate < VR_RIDE_STAND_TURN ) {
		rate = VR_RIDE_STAND_TURN;
	}
	return Com_Clamp( -1.0f, 1.0f, turn ) * rate * timeMod;
}

#endif	// BG_VRRIDE_H
