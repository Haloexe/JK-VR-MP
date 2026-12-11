/*
===========================================================================
OpenJK VR (multiplayer) - driving an AT-ST from its cockpit in VR, and
riding a swoop or a tauntaun from its seat: the server's side (what both
sides go by: bg_vrwalker.h, bg_vrride.h; the rider's game: cg_vrwalker.c,
cg_vrride.c).

- "vrWalker 1" in the serverinfo: g_vrWalker on. 0 with it off, and as the
  game goes (G_ShutdownGame). A VR driver's game of this build sits them
  in the cockpit only on a server saying so - one that drives the AT-ST by
  their yoke, as their own game does (WalkerNPC.c: it predicts it so).
- A command from an AT-ST's driver saying their yoke drives it
  (BUTTON_VR_YOKE) goes by as it is - its twist turns it, their view only
  aims (WalkerNPC.c, g_weapon.c) - if their game says it goes by these
  rules ("vrw 1" in their userinfo: every game of this build, whose engine
  sends the yoke from its VR input alone, never from a key). From anyone
  else riding something - a passenger, a bot, the driver of anything but an
  AT-ST, a player of another build (the bit a key bound to its spare
  button: +button15), anyone on a server with it off - the yoke's taken out
  of the command: they drive it as the game has it. (On foot the same bit's
  a hand on a wall: g_vrwall.c.)
- "vrRide 1" in the serverinfo: g_vrRide on (0 off, and as the game goes).
  The same bit from the rider of a swoop or a tauntaun (bg_vrride.h: a
  speeder or an animal) is their hands on its bars or reins - they turn it,
  their view only looks (SpeederNPC.c, AnimalNPC.c, bg_pmove.c) - if their
  game says it goes by these rules ("vrr 1" in their userinfo); taken out of
  anyone else's, as the AT-ST's yoke is: they ride it as the game has it.

This file is part of the OpenJK source code and is licensed under the GNU
General Public License version 2, like the rest of OpenJK.
===========================================================================
*/

#include "g_local.h"
#include "bg_vrwalker.h"
#include "bg_vrride.h"

static qboolean	vrWalkerRule[MAX_CLIENTS];	// their game goes by these rules ("vrw": G_VRWalkerUserinfo)...
static qboolean	vrRideRule[MAX_CLIENTS];	// ...and by the seat's ("vrr")

void G_VRWalkerInit( void ) {
	trap->Cvar_Register( NULL, "vrWalker", "0", CVAR_SERVERINFO | CVAR_ROM );
	trap->Cvar_Register( NULL, "vrRide", "0", CVAR_SERVERINFO | CVAR_ROM );
	G_VRWalkerPublish();
}

// "vrWalker" in the serverinfo follows g_vrWalker, "vrRide" g_vrRide.
void G_VRWalkerPublish( void ) {
	trap->Cvar_Set( "vrWalker", ( g_vrWalker.integer > 0 ) ? XSTRING( VR_WALKER_RULE ) : "0" );
	trap->Cvar_Set( "vrRide", ( g_vrRide.integer > 0 ) ? XSTRING( VR_RIDE_RULE ) : "0" );
}

// The game going (a map's end, the server's): none said till it's back.
void G_VRWalkerShutdown( void ) {
	trap->Cvar_Set( "vrWalker", "0" );
	trap->Cvar_Set( "vrRide", "0" );
}

// Whether a player's game goes by these rules ("vrw" and "vrr" in their
// userinfo: ClientUserinfoChanged) - a game of this build, in VR or not (out
// of VR it never sends the yoke); none of another build's.
void G_VRWalkerUserinfo( gentity_t *ent, const char *userinfo ) {
	if ( ent->s.number >= 0 && ent->s.number < MAX_CLIENTS ) {
		vrWalkerRule[ent->s.number] = (qboolean)( atoi( Info_ValueForKey( userinfo, "vrw" ) ) == VR_WALKER_RULE );
		vrRideRule[ent->s.number] = (qboolean)( atoi( Info_ValueForKey( userinfo, "vrr" ) ) == VR_RIDE_RULE );
	}
}

// Whether a rider's yoke drives their vehicle: they drive it, they're no bot,
// and it's an AT-ST (their yoke) or a swoop or a tauntaun (their bars or
// reins: bg_vrride.h) - their game going by those rules, the server letting
// them.
qboolean G_VRWalkerYoke( gentity_t *ent ) {
	const vehicleInfo_t *info;
	gentity_t *veh;
	int n = ent->s.number;

	if ( !ent->client || ( ent->r.svFlags & SVF_BOT ) || n < 0 || n >= MAX_CLIENTS ) {
		return qfalse;
	}
	if ( ent->client->ps.m_iVehicleNum <= 0 || ent->client->ps.m_iVehicleNum >= ENTITYNUM_WORLD ) {
		return qfalse;
	}
	veh = &g_entities[ent->client->ps.m_iVehicleNum];
	if ( !veh->inuse || !veh->client || !veh->m_pVehicle || veh->m_pVehicle->m_pPilot != (bgEntity_t *)ent ) {
		return qfalse;
	}
	info = veh->m_pVehicle->m_pVehicleInfo;
	if ( BG_VRWalkerCockpit( info ) ) {
		return (qboolean)( g_vrWalker.integer > 0 && vrWalkerRule[n] );
	}
	return (qboolean)( BG_VRRideSeat( info ) && g_vrRide.integer > 0 && vrRideRule[n] );
}

// A rider's command as this server takes it (G_VRWallCmd: ClientThink_real,
// before it goes to their vehicle): the yoke only from one whose yoke drives
// it.
void G_VRWalkerCmd( gentity_t *ent, usercmd_t *ucmd ) {
	if ( ( ucmd->buttons & BUTTON_VR_YOKE ) && !G_VRWalkerYoke( ent ) ) {
		ucmd->buttons &= ~BUTTON_VR_YOKE;
	}
}
