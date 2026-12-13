/*
===========================================================================
OpenJK VR (multiplayer) - the stream camera's screen, built into the
renderer (the camera itself: the cgame's cg_vrcam.c).

The engine draws the camera's view into a picture of its own each frame it's
wanted (client/cl_vr.cpp, VR_DrawCamera) and says which texture that is
(vrRenderState_t.camTexture). The image "*vrcam" stands for it: bound, it's
that texture (GL_Bind - its own, a little black square, while there's none),
so the camera's screen in the headset shows what the camera sees (a frame
behind). Its shaders' text goes before the shader files' (as the sabers' and
the AT-ST cockpit's do: there on every server, a pure one too):

  gfx/vr/cam_screen     the screen: the picture as it is (the cgame's poly
                        says which part of it, the strip the window's shape)
  gfx/vr/cam_body       the camera's body: white, shaded by the poly's
                        colours (rgbGen vertex)
  gfx/vr/cam_light      its lamp: added on (rgbGen vertex)

This file is part of the OpenJK source code and is licensed under the GNU
General Public License version 2, like the rest of OpenJK.
===========================================================================
*/

#include "tr_local.h"

#define VRCAM_SIZE		8	// its own picture, while the engine has none: this square, black

image_t *tr_vrCamImage = NULL;

// Among the renderer's own images (R_CreateBuiltinImages).
void R_VR_CreateCamImages( void ) {
	byte black[VRCAM_SIZE * VRCAM_SIZE * 4];
	int i;

	for ( i = 0; i < VRCAM_SIZE * VRCAM_SIZE; i++ ) {
		black[i * 4 + 0] = black[i * 4 + 1] = black[i * 4 + 2] = 0;
		black[i * 4 + 3] = 255;
	}
	tr_vrCamImage = R_CreateImage( "*vrcam", black, VRCAM_SIZE, VRCAM_SIZE, GL_RGBA, qfalse, qfalse, qfalse, GL_CLAMP );
}

// The texture the image "*vrcam" is, bound: the camera's last picture (while
// the engine has one), else its own.
GLuint R_VR_CamTexnum( const image_t *image ) {
	if ( ri.VR_GetRenderState ) {
		const vrRenderState_t *vrs = ri.VR_GetRenderState();
		if ( vrs && vrs->camTexture ) {
			return (GLuint)vrs->camTexture;
		}
	}
	return image->texnum;
}

// ScanAndLoadShaderFiles: the shaders' text, before the files'.
const char *R_VR_CamShaderText( void ) {
	return
		"gfx/vr/cam_screen\n"
		"{\n"
		"	nopicmip\n"
		"	nomipmaps\n"
		"	cull none\n"
		"	{\n"
		"		clampmap *vrcam\n"
		"		rgbGen identity\n"
		"	}\n"
		"}\n"
		"gfx/vr/cam_body\n"
		"{\n"
		"	nopicmip\n"
		"	cull none\n"
		"	{\n"
		"		map $whiteimage\n"
		"		rgbGen vertex\n"
		"	}\n"
		"}\n"
		"gfx/vr/cam_light\n"
		"{\n"
		"	nopicmip\n"
		"	cull none\n"
		"	{\n"
		"		map $whiteimage\n"
		"		blendFunc GL_ONE GL_ONE\n"
		"		rgbGen vertex\n"
		"	}\n"
		"}\n";
}
