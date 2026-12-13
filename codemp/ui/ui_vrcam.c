/*
===========================================================================
OpenJK VR (multiplayer) - the Camera menu (ui/vr_cam.menu): the stream
camera's settings (the camera itself: cgame/cg_vrcam.c). Read in with the
other menus; opened from the wheel's Camera ring or the console (vrcam menu,
ui_openmenu vr_cam). Its settings are the game's cvars as they are; Close (or
Escape) goes back to the game.

This file is part of the OpenJK source code and is licensed under the GNU
General Public License version 2, like the rest of OpenJK.
===========================================================================
*/

#include "ui_local.h"

void UI_ParseMenu( const char *menuFile );

#define VRCAM_FILE		"ui/vr_cam.menu"
#define VRCAM_MENU		"vr_cam"

void UI_VRCam_AddMenus( void ) {
	if ( !Menus_FindByName( VRCAM_MENU ) ) {
		UI_ParseMenu( VRCAM_FILE );
		if ( !Menus_FindByName( VRCAM_MENU ) ) {
			Com_Printf( S_COLOR_YELLOW "%s not found: no Camera menu (the camera's settings still work from the console)\n", VRCAM_FILE );
		}
	}
}

// uiScript vrCam close: back to the game (or to the in-game bar, if it's up).
qboolean UI_VRCam_Script( const char *name, char **args ) {
	const char *what;
	const menuDef_t *bar;

	if ( Q_stricmp( name, "vrCam" ) ) {
		return qfalse;
	}
	if ( !String_Parse( args, &what ) ) {
		return qtrue;
	}
	if ( !Q_stricmp( what, "close" ) ) {
		bar = Menus_FindByName( "ingame" );
		if ( bar && ( bar->window.flags & WINDOW_VISIBLE ) ) {
			Menus_CloseByName( VRCAM_MENU );
			return qtrue;
		}
		trap->Key_SetCatcher( trap->Key_GetCatcher() & ~KEYCATCH_UI );
		trap->Key_ClearStates();
		trap->Cvar_Set( "cl_paused", "0" );
		Menus_CloseAll();
	}
	return qtrue;
}
