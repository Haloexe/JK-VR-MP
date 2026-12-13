/*
===========================================================================
OpenJK VR (multiplayer) - engine side OpenXR integration.

This file is part of the OpenJK source code and is licensed under the GNU
General Public License version 2, like the rest of OpenJK.
===========================================================================
*/

#pragma once

#ifdef OPENJK_VR

#include "rd-common/tr_vr.h"
#include "qcommon/vr_public.h"

// Cvars and console commands. Safe to call more than once.
void		VR_Init( void );
// Destroys the OpenXR instance (call when the client shuts down).
void		VR_Shutdown( void );

// Called by the window code before creating the window: applies latched
// vr_* cvars and says whether a headset session should be attempted.
qboolean	VR_WantSession( void );

// Called by the window code right after the OpenGL context was created.
// Returns qtrue if a VR session is running; eye buffer size is returned so
// the renderer can render at headset resolution.
qboolean	VR_CreateSession( int *eyeWidth, int *eyeHeight );
// Called by the window code before the OpenGL context is destroyed.
void		VR_DestroySession( void );

// True while the renderer runs at eye-buffer resolution for a headset.
qboolean	VR_IsActive( void );
// True while the headset session is running.
qboolean	VR_IsRunning( void );
// True when the last frame was paced by the headset (xrWaitFrame), so the
// engine's own frame limiter must stay out of the way.
qboolean	VR_IsPacingFrames( void );

// Waits for the headset's next frame, samples the head pose and controllers,
// and puts the menu cursor where a controller points. Called at the top of
// CL_Frame, outside any module.
void		VR_BeginFrame( void );

// Reports every relative move of the UI module's cursor (UIVM_MouseEvent),
// so the engine knows where that cursor is.
void		VR_UICursorMoved( int dx, int dy );
// Called right after a UI module initialised: puts its cursor in a known spot.
void		VR_UIStarted( void );

// Renders and submits a complete VR frame. Returns qfalse if the frame must
// be drawn the normal desktop way instead (no session / headset idle).
qboolean	VR_UpdateScreen( void );

// Aim: folds the head (or right hand, for guns) orientation and thumbstick
// turning into cl.viewangles. Called from CL_CreateCmd after mouse/keyboard.
void		VR_ApplyHeadAim( void );

// Thumbstick movement, added to the usercmd in CL_CreateCmd.
void		VR_AddMovement( usercmd_t *cmd );

// Read by the cgame through cgameImport_t.ext.VR_GetClientState.
const vrClientState_t *VR_GetClientState( void );

// Read by the renderer through refimport_t.
const vrRenderState_t *VR_GetRenderState( void );

// Physical lightsaber: the cgame reports where the blades in your hands are
// (cgameImport_t.ext.VR_SetUserPose), and every new usercmd takes the latest
// report along to the server (from CL_CreateNewCommands).
void		VR_SetUserPose( const vrUserPose_t *pose );
void		VR_FillCmdPose( usercmd_t *cmd, vrUserPose_t *out );

// A short buzz in one hand (cgameImport_t.ext.VR_Haptic).
void		VR_Haptic( int hand, float seconds, float amplitude );

// Hands (bit per hand) whose grip button grabs something right now instead
// of pressing its key (cgameImport_t.ext.VR_SetGrabZones, every frame).
void		VR_SetGrabZones( int handMask );

// The hand holding your weapon (VR_HAND_*): its trigger attacks, the other
// alt-attacks (cgameImport_t.ext.VR_SetWeaponHand, every frame); -1: your
// hands are empty, the triggers press nothing; 2: a saber in each hand,
// either trigger attacks.
void		VR_SetWeaponHand( int hand );
// The hands on a saber's hilt (bit per hand): each trigger, tapped, is the
// saber's switch; held VR_SLIDE_MS, the hand slides along the hilt
// (vrClientState_t.slide) - cgameImport_t.ext.VR_SetSaberTriggers, every frame.
void		VR_SetSaberTriggers( int handMask );
// A saber in your Force hand: how it reaches out with the Force
// (VR_SABER_FORCE_*) - cgameImport_t.ext.VR_SetSaberForce, every frame.
void		VR_SetSaberForce( int how );
// You sit in a cockpit (driving an AT-ST), which way it faces and how its yoke
// drives it - cgameImport_t.ext.VR_SetCockpit, every frame (NULL: you don't).
void		VR_SetCockpit( const vrCockpit_t *cockpit );
// What the cockpit's screens show - cgameImport_t.ext.VR_SetCockpitScreens,
// every frame you sit in it (NULL: they stay as they are).
void		VR_SetCockpitScreens( const vrCockpitScreens_t *screens );
// Buttons the cgame sets on every command (BUTTON_VR_*: holsters, a hand on a
// wall; said every frame - unsaid lately, none).
void		VR_SetCmdButtons( int buttons );
// You climb: how fast your hands move you, in the moves of each command with
// your wall grip - cgameImport_t.ext.VR_SetClimb, every frame with
// VR_SetCmdButtons (NULL: you don't).
void		VR_SetClimb( const vrClimb_t *climb );
// The stream camera (VR_CAM_*): its picture in the desktop window, drawn
// afresh this frame - cgameImport_t.ext.VR_SetCamera, every frame (0: none).
void		VR_SetCamera( int how );
// A generic command for the next command that has none.
void		VR_GenericCmd( int genCmd );
// How far below standing the game's eyes are as the cgame places its camera
// (units), and VR_EYES_* (cgameImport_t.ext.VR_SetEyeDrop, every frame):
// your height - Real Crouch keeps your view at your head as they go down.
void		VR_SetEyeDrop( float drop, int flags );
// Your other hand holding the gun in your gun hand too (VR_GUN_HOLD_*), the
// line it holds it along this far from the gun hand's grip, to its left and up
// (metres): with VR_GUN_HOLD_AIM that line runs through your other hand, so
// both aim it (cgameImport_t.ext.VR_SetGunHold, every frame).
void		VR_SetGunHold( int hand, int how, float boreLeft, float boreUp );
// The HUD on your wrist (vr_hudWrist): the status is there to show this
// frame, in this strip of the 640x480 screen, top to bottom
// (cgameImport_t.ext.VR_SetWristHud, every frame it's drawn).
void		VR_SetWristHud( float top, float bottom );
// A colour the 2D puts across the whole screen this eye (rgba) - the Force's
// tints, water's, a fall's fade - which in a headset is the HUD's screen in
// front of you: drawn round that screen too, over the rest of the eye's
// picture, after any said before it (cgameImport_t.ext.VR_TintView, as the
// cgame draws it across that screen).
void		VR_TintView( const float *rgba );

// What goes over everything on the menu screen (the keyboard), drawn last
// by SCR_DrawScreenField.
void		VR_DrawOverlay( void );

// The headset's keyboard (cl_vrkeyboard.cpp): whether something takes
// typing now (the chat line, the console, a menu's field); the trigger
// pulled pointing at x, y on the menu screen (qtrue: the keyboard's, not a
// click for what's under it) and let go; every frame; drawn.
qboolean	VRK_Wanted( void );
qboolean	VRK_Press( float x, float y );
void		VRK_Release( void );
void		VRK_Frame( void );
void		VRK_Draw( float x, float y, qboolean pointing );

#else // !OPENJK_VR

static inline qboolean VR_IsRunning( void ) { return qfalse; }

#endif // OPENJK_VR
