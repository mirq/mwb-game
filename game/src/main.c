/* This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#include <ace/managers/viewport/simplebuffer.h>
#include <ace/managers/system.h>
#include <ace/managers/game.h>
#include <ace/managers/key.h>
#include <ace/managers/blit.h>
#include <ace/utils/font.h>

static tView *s_pView;
static tVPort *s_pVPort;
static tSimpleBufferManager *s_pBuffer;
static tFont *s_pFont;
static tTextBitMap *s_pTextBitMap;

#define GENERIC_MAIN_LOOP_CONDITION gameIsRunning()
#include <ace/generic/main.h>

void genericCreate(void) {
	keyCreate();
	
	// Create view
	s_pView = viewCreate(0, TAG_DONE);
	
	// Create viewport with 1 bitplane (2 colors: black and white)
	s_pVPort = vPortCreate(0,
		TAG_VPORT_VIEW, s_pView,
		TAG_VPORT_BPP, 1,
		TAG_DONE
	);
	
	// Create simple buffer
	s_pBuffer = simpleBufferCreate(0,
		TAG_SIMPLEBUFFER_VPORT, s_pVPort,
		TAG_SIMPLEBUFFER_BITMAP_FLAGS, BMF_CLEAR,
		TAG_DONE
	);
	
	// Set up palette - black background, white text
	s_pVPort->pPalette[0] = 0xFFF; // White background
	s_pVPort->pPalette[1] = 0x000; // Black text
	
	// Load font
	s_pFont = fontCreateFromPath("data/fonts/silkscreen.fnt");
	if(s_pFont) {
		s_pTextBitMap = fontCreateTextBitMap(320, s_pFont->uwHeight);
		
		// Draw "Hello World" in the center of the screen
		fontDrawStr(
			s_pFont, s_pBuffer->pBack,
			160, 128, // Center position
			"Hello World", 1,
			FONT_CENTER | FONT_COOKIE,
			s_pTextBitMap
		);
	}
	
	// Load the view
	viewLoad(s_pView);
	systemUnuse();
}

void genericProcess(void) {
	keyProcess();
	
	// Exit on ESC key
	if(keyUse(KEY_ESCAPE)) {
		gameExit();
	}
}

void genericDestroy(void) {
	systemUse();
	
	if(s_pFont) {
		fontDestroyTextBitMap(s_pTextBitMap);
		fontDestroy(s_pFont);
	}
	
	viewDestroy(s_pView);
	keyDestroy();
}
