/*
===========================================================================
Copyright (C) 1999 - 2005, Id Software, Inc.
Copyright (C) 2000 - 2013, Raven Software, Inc.
Copyright (C) 2001 - 2013, Activision, Inc.
Copyright (C) 2013 - 2015, OpenJK contributors

This file is part of the OpenJK source code.

OpenJK is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License version 2 as
published by the Free Software Foundation.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, see <http://www.gnu.org/licenses/>.
===========================================================================
*/

#include "qcommon/q_version.h"

#if defined(XCVAR_PROTO)
	#define XCVAR_DEF( name, defVal, update, flags, announce ) extern vmCvar_t name;
#elif defined(XCVAR_DECL)
	#define XCVAR_DEF( name, defVal, update, flags, announce ) vmCvar_t name;
#elif defined(XCVAR_LIST)
	#define XCVAR_DEF( name, defVal, update, flags, announce ) { & name , #name , defVal , update , flags , announce },
#else
	#warning "missing XCVAR expansion def"
	#define XCVAR_DEF( ... )
#endif

XCVAR_DEF( bg_fighterAltControl,		"0",			NULL,						CVAR_SYSTEMINFO,								qtrue )
XCVAR_DEF( bot_acceptDuels,				"1",			NULL,						CVAR_ARCHIVE,									qtrue )	// OpenJK VR: bots take up private duel challenges
XCVAR_DEF( capturelimit,				"8",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE|CVAR_NORESTART,	qtrue )
XCVAR_DEF( com_optvehtrace,				"0",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( d_altRoutes,					"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_asynchronousGroupAI,		"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_break,						"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_JediAI,					"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_noGroupAI,					"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_noroam,					"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_npcai,						"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_npcaiming,					"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_npcfreeze,					"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_noIntermissionWait,		"0",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( d_patched,					"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_perPlayerGhoul2,			"0",			NULL,						CVAR_CHEAT,										qtrue )
XCVAR_DEF( d_powerDuelPrint,			"0",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( d_projectileGhoul2Collision,	"1",			NULL,						CVAR_CHEAT,										qtrue )
XCVAR_DEF( d_saberAlwaysBoxTrace,		"0",			NULL,						CVAR_CHEAT,										qtrue )
XCVAR_DEF( d_saberBoxTraceSize,			"0",			NULL,						CVAR_CHEAT,										qtrue )
XCVAR_DEF( d_saberCombat,				"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( d_saberGhoul2Collision,		"1",			NULL,						CVAR_CHEAT,										qtrue )
XCVAR_DEF( d_saberInterpolate,			"0",			NULL,						CVAR_CHEAT,										qtrue )
XCVAR_DEF( d_saberKickTweak,			"1",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( d_saberSPStyleDamage,		"1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( d_saberStanceDebug,			"0",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( d_siegeSeekerNPC,			"0",			NULL,						CVAR_CHEAT,										qtrue )
XCVAR_DEF( dedicated,					"0",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( developer,					"0",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( dmflags,						"0",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE,					qtrue )
XCVAR_DEF( duel_fraglimit,				"10",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE|CVAR_NORESTART,	qtrue )
XCVAR_DEF( fraglimit,					"20",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE|CVAR_NORESTART,	qtrue )
XCVAR_DEF( g_adaptRespawn,				"1",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_allowDuelSuicide,			"1",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_allowHighPingDuelist,		"1",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_allowNPC,					"1",			NULL,						CVAR_CHEAT,										qtrue )
XCVAR_DEF( g_allowTeamVote,				"1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_allowVote,					"-1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_antiFakePlayer,			"1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_armBreakage,				"0",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_austrian,					"0",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_autoMapCycle,				"0",			NULL,						CVAR_ARCHIVE|CVAR_NORESTART,					qtrue )
XCVAR_DEF( g_banIPs,					"",				NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_charRestrictRGB,			"1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_duelWeaponDisable,			"1",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE|CVAR_LATCH,		qtrue )
XCVAR_DEF( g_debugAlloc,				"0",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_debugDamage,				"0",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_debugMelee,				"0",			NULL,						CVAR_SERVERINFO,								qtrue )
XCVAR_DEF( g_debugMove,					"0",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_debugSaberLocks,			"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( g_debugServerSkel,			"0",			NULL,						CVAR_CHEAT,										qfalse )
#ifdef _DEBUG
XCVAR_DEF( g_disableServerG2,			"0",			NULL,						CVAR_NONE,										qtrue )
#endif
XCVAR_DEF( g_dismember,					"0",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_doWarmup,					"0",			NULL,						CVAR_NONE,										qtrue )
//XCVAR_DEF( g_engineModifications,		"1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_ff_objectives,				"0",			NULL,						CVAR_CHEAT|CVAR_NORESTART,						qtrue )
XCVAR_DEF( g_filterBan,					"1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_fixSaberDisarmBonus,		"1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_fixSaberMoveData,			"1",			CVU_FixSaberMoveData,		CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_fixRunWalkAnims,			"1",			CVU_FixRunWalkAnims,		CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_fixWeaponAttackAnim,		"1",			CVU_FixWeaponAttackAnim,	CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_forceBasedTeams,			"0",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE|CVAR_LATCH,		qfalse )
XCVAR_DEF( g_forceClientUpdateRate,		"250",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_forceDodge,				"1",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_forcePowerDisable,			"0",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE|CVAR_LATCH,		qtrue )
XCVAR_DEF( g_forceRegenTime,			"200",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_forceRespawn,				"60",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_fraglimitVoteCorrection,	"1",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_friendlyFire,				"0",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_friendlySaber,				"0",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_g2TraceLod,				"3",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_gametype,					"0",			NULL,						CVAR_SERVERINFO|CVAR_LATCH,						qfalse )
XCVAR_DEF( g_gravity,					"800",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_inactivity,				"0",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_jediVmerc,					"0",			NULL,						CVAR_SERVERINFO|CVAR_LATCH|CVAR_ARCHIVE,		qtrue )
XCVAR_DEF( g_knockback,					"1000",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_locationBasedDamage,		"1",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_log,						"games.log",	NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_logClientInfo,				"0",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_logSync,					"0",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_maxConnPerIP,				"3",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_maxForceRank,				"7",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE|CVAR_LATCH,		qfalse )
XCVAR_DEF( g_maxGameClients,			"0",			NULL,						CVAR_SERVERINFO|CVAR_LATCH|CVAR_ARCHIVE,		qfalse )
XCVAR_DEF( g_maxHolocronCarry,			"3",			NULL,						CVAR_LATCH,										qfalse )
XCVAR_DEF( g_motd,						"",				NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_needpass,					"0",			NULL,						CVAR_SERVERINFO|CVAR_ROM,						qfalse )
XCVAR_DEF( g_noSpecMove,				"0",			NULL,						CVAR_SERVERINFO,								qtrue )
XCVAR_DEF( g_npcspskill,				"0",			NULL,						CVAR_ARCHIVE|CVAR_INTERNAL,						qfalse )
XCVAR_DEF( g_password,					"",				NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_powerDuelEndHealth,		"90",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_powerDuelStartHealth,		"150",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_rp,						"0",			CVU_RP,						CVAR_ARCHIVE,									qtrue )	// OpenJK VR: roleplay mode (g_vrrp.c)
XCVAR_DEF( g_rpCharacters,				"5",			CVU_RPSettings,				CVAR_ARCHIVE,									qtrue )	// (the serverinfo "vrRP" says these: the Roleplay menu's Server page shows them, g_vrrp.c)
XCVAR_DEF( g_rpDowned,					"1",			CVU_RPSettings,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: roleplay - down, not dead (g_vrdown.c)
XCVAR_DEF( g_rpTalkRange,				"510",			CVU_RPSettings,				CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_rpCompanions,				"2",			CVU_RPSettings,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: roleplay - companions each player has out, 0 to 2 (0: none; g_vrcomp.c)
XCVAR_DEF( g_rpCompanionsMax,			"16",			CVU_RPSettings,				CVAR_ARCHIVE,									qtrue )	// (out on the whole server at once)
XCVAR_DEF( g_rpCompanionModels,		"1",			CVU_RPSettings,				CVAR_ARCHIVE,									qtrue )	// (1: they may look like any player model the server has; 0: only as their type comes)
XCVAR_DEF( g_rpForceMaster,				"0",			CVU_RPSettings,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: roleplay - Force Masters: 1, characters an admin made one; 0, none (g_vrrp.c)
XCVAR_DEF( g_rpGrey,					"0",			CVU_RPSettings,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: roleplay - Grey Jedi: 1, any character; 2, those an admin made one; 0, none
XCVAR_DEF( g_privateDuel,				"1",			CVU_PrivateDuel,			CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_randFix,					"1",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_restarted,					"0",			NULL,						CVAR_ROM,										qfalse )
XCVAR_DEF( g_saberBladeFaces,			"1",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_saberDamageScale,			"1",			NULL,						CVAR_ARCHIVE,									qtrue )
#ifdef DEBUG_SABER_BOX
XCVAR_DEF( g_saberDebugBox,				"0",			NULL,						CVAR_CHEAT,										qfalse )
#endif
#ifndef FINAL_BUILD
XCVAR_DEF( g_saberDebugPrint,			"0",			NULL,						CVAR_CHEAT,										qfalse )
#endif
XCVAR_DEF( g_saberDmgDelay_Idle,		"350",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_saberDmgDelay_Wound,		"0",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_saberDmgVelocityScale,		"0",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_saberLockFactor,			"2",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_saberLocking,				"1",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_saberLockRandomNess,		"2",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_saberRealisticCombat,		"0",			NULL,						CVAR_CHEAT,										qfalse )
XCVAR_DEF( g_saberRestrictForce,		"0",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_saberTraceSaberFirst,		"0",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_saberWallDamageScale,		"0.4",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_securityLog,				"1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_showDuelHealths,			"0",			NULL,						CVAR_SERVERINFO,								qfalse )
XCVAR_DEF( g_siegeRespawn,				"20",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_siegeTeam1,				"none",			NULL,						CVAR_ARCHIVE|CVAR_SERVERINFO,					qfalse )
XCVAR_DEF( g_siegeTeam2,				"none",			NULL,						CVAR_ARCHIVE|CVAR_SERVERINFO,					qfalse )
XCVAR_DEF( g_siegeTeamSwitch,			"1",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE,					qfalse )
XCVAR_DEF( g_slowmoDuelEnd,				"0",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_smoothClients,				"1",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_spawnInvulnerability,		"3000",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_speed,						"250",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_statLog,					"0",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_statLogFile,				"statlog.log",	NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_stepSlideFix,				"1",			NULL,						CVAR_SERVERINFO,								qtrue )
XCVAR_DEF( g_synchronousClients,		"0",			NULL,						CVAR_SYSTEMINFO,								qfalse )
XCVAR_DEF( g_teamAutoJoin,				"0",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_teamForceBalance,			"0",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_timeouttospec,				"70",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_userinfoValidate,			"25165823",		NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_useWhileThrowing,			"1",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( g_voteDelay,					"3000",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_vrArmsForAll,				"1",			NULL,						CVAR_ARCHIVE|CVAR_SERVERINFO,					qtrue )	// OpenJK VR: players without the VR build see VR players' arms and sabers where they are (g_vrarms.c); 0: in the game's stance, as before
XCVAR_DEF( g_vrForce,					"1",			CVU_VRForce,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: VR players' Force from their Force hand (g_vrforce.c); 0: where they look
XCVAR_DEF( g_vrGripMove,				"1",			NULL,						CVAR_ARCHIVE,									qtrue )	// OpenJK VR: whom a VR player's Grip holds moves with their hand (g_vrforce.c); 0: as the game has it
XCVAR_DEF( g_vrGunBarrel,				"1",			CVU_VRGunBarrel,			CVAR_ARCHIVE,									qtrue )	// OpenJK VR: VR players' shots leave their gun's barrel (g_vrgun.c); 0: their eye, as before
XCVAR_DEF( g_vrHolsters,				"1",			CVU_VRHolsters,				CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_vrSaber,					"1",			CVU_VRSaber,				CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_vrSaberRGB,				"1",			CVU_VRSaberRGB,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: saber colours of players' own and black cores passed on (g_vrcolor.c)
XCVAR_DEF( g_vrSaberDamageScale,		"1",			NULL,						CVAR_ARCHIVE_ND,								qtrue )
XCVAR_DEF( g_vrSaberDebug,				"0",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( g_vrSaberDrop,				"1",			CVU_VRSaberDrop,			CVAR_ARCHIVE,									qtrue )	// OpenJK VR: a VR player's saber let go of drops, to be taken up or called (g_vrsaberdrop.c); 0: back in its holster, as before
XCVAR_DEF( g_vrSaberBolts,				"1",			NULL,						CVAR_ARCHIVE,									qtrue )	// OpenJK VR: VR players' blades deflect bolts; 0: blocked for them automatically, as before (g_vrsaber.c)
XCVAR_DEF( g_vrSaberBotGuard,			"1",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_vrSaberHeavy,				"3.2 8.8 55 300",	CVU_VRSaberWeights,	CVAR_ARCHIVE_ND,								qtrue )
XCVAR_DEF( g_vrSaberKnockdown,			"1.5",			NULL,						CVAR_ARCHIVE_ND,								qtrue )	// OpenJK VR: a VR player's heavy blow this many times its full-damage speed knocks someone without VR down (five sixths of it with both hands on a red blade; g_vrsaber.c); 0: never
XCVAR_DEF( g_vrSaberLight,				"1.8 5.3 25 150",	CVU_VRSaberWeights,	CVAR_ARCHIVE_ND,								qtrue )
XCVAR_DEF( g_vrSaberLog,					"1",			NULL,						CVAR_ARCHIVE,									qfalse )
XCVAR_DEF( g_vrSaberMedium,				"2.5 7.1 40 220",	CVU_VRSaberWeights,	CVAR_ARCHIVE_ND,								qtrue )
XCVAR_DEF( g_vrSaberRealistic,			"0",			CVU_VRSaber,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: realistic sabers - blades solid to each other: no blow breaks a guard, one is blocked if the blades met as either player saw them, and nobody's blade is drawn through another ("vrSaber 2" in the serverinfo: g_vrsaber.c, cg_vrbody.c); 0: as before
XCVAR_DEF( g_vrSaberSpeedScale,			"1",			NULL,						CVAR_ARCHIVE_ND,								qtrue )
XCVAR_DEF( g_vrSaberThrow,				"1",			NULL,						CVAR_ARCHIVE,									qtrue )	// OpenJK VR: a VR player's saber let go of lit mid-swing is thrown, and comes back (g_vrsaberdrop.c); 0: dropped, as any let go of
XCVAR_DEF( g_vrSaberUnlag,				"1",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_vrWalker,					"1",			CVU_VRWalker,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: VR players drive an AT-ST from its cockpit, by its yoke - their view only aims (g_vrwalker.c); 0: as the game has it
XCVAR_DEF( g_vrRide,					"1",			CVU_VRWalker,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: VR players ride swoops and tauntauns from the seat, steering by the bars or reins - their view only looks (g_vrwalker.c, bg_vrride.h); 0: as the game has it
XCVAR_DEF( g_vrWallGrip,				"1",			CVU_VRWallGrip,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: VR players hang on to walls they grip in mid-air (g_vrwall.c); 0: they don't
XCVAR_DEF( g_vrClimb,					"1",			CVU_VRWallGrip,				CVAR_ARCHIVE,									qtrue )	// OpenJK VR: with g_vrWallGrip, VR players climb anything they grip - their hands move them (g_vrwall.c); 0: they only hang on to walls
XCVAR_DEF( g_warmup,					"20",			NULL,						CVAR_ARCHIVE,									qtrue )
XCVAR_DEF( g_weaponDisable,				"0",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE|CVAR_LATCH,		qtrue )
XCVAR_DEF( g_weaponRespawn,				"5",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( gamedate,					SOURCE_DATE,	NULL,						CVAR_ROM,										qfalse )
XCVAR_DEF( gamename,					JK_VERSION,		NULL,						CVAR_SERVERINFO|CVAR_ROM,						qfalse )
XCVAR_DEF( pmove_fixed,					"0",			NULL,						CVAR_SYSTEMINFO|CVAR_ARCHIVE,					qtrue )
XCVAR_DEF( pmove_float,					"0",			NULL,						CVAR_SYSTEMINFO|CVAR_ARCHIVE,					qtrue )
XCVAR_DEF( pmove_msec,					"8",			NULL,						CVAR_SYSTEMINFO|CVAR_ARCHIVE,					qtrue )
XCVAR_DEF( RMG,							"0",			NULL,						CVAR_NONE,										qtrue )
XCVAR_DEF( sv_cheats,					"1",			NULL,						CVAR_NONE,										qfalse )
XCVAR_DEF( sv_fps,						"40",			NULL,						CVAR_ARCHIVE|CVAR_SERVERINFO,					qtrue )
XCVAR_DEF( sv_maxclients,				"8",			NULL,						CVAR_SERVERINFO|CVAR_LATCH|CVAR_ARCHIVE,		qfalse )
XCVAR_DEF( timelimit,					"0",			NULL,						CVAR_SERVERINFO|CVAR_ARCHIVE|CVAR_NORESTART,	qtrue )

#undef XCVAR_DEF
