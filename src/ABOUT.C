/* ABOUT.C - the About dialog.
   The box and button are a small GEM object tree; the scope and text are drawn over it with the VDI, on a
   virtual workstation of their own so no text/line attribute leaks into the sample display. All positions are
   in character cells, so it fits every ST resolution. */

#include <gemlib.h>
#include <osbind.h>
#include "defs.h"

#define AB_SCOPE	1
#define AB_OK		2
#define WAVE_COLS	280

static OBJECT ABOUT[] = {
/*0*/	{-1,1,2,G_BOX,0x0,0x10,(void *)0x21100,0,0,38,19},
/*1*/	{2,-1,-1,G_BOX,0x0,0x0,(void *)0x1171,1,1,36,5},
/*2*/	{0,-1,-1,G_BUTTON,0x27,0x0,"OK",14,17,10,1},
};

/* peak outline of MORTAR16.WAV, in percent of full scale */
static char wave_up[ WAVE_COLS ] = {
	  2,  2,  2,  1,  3,  3, 82, 75, 97, 98, 91, 58, 85, 87, 29, 76, 93, 80, 65, 82,
	 59, 71, 55, 68, 71,  0, 27, 94, 36, 49, 54, 35, 43, 49, 32, 73, 60, 36,  0, 34,
	 77, 36, 31, 62, 33, 65,  0, 27, 97, 87, 49, 80, 33, 83, 51, 51, 33, 60, 83, 22,
	 50, 77, 93, 49, 50, 51, 36, 60, 47, 14, 78, 62, 55, 61, 70, 33, 33, 30, 20, 48,
	 25, 25, 33, 43, 20, 39, 36, 32, 17, 10, 30, 35,  8,  1, 33, 38, 21,  6, 44, 33,
	 18, 17, 49, 12, 31, 18, 41,  9, 38, 50,  6, 43, 48, 12, 26, 27, 17, 31, 24, 20,
	 10, 12, 23, 20, 16, 24, 21,  3, 20, 14, 23, 21,  2, 13, 18,  7,  6, 16,  9, 10,
	 12, 15, 20,  6, 14, 15,  3, 15, 11, 17,  7, 22, 13, 13, 11, 18,  0, 22, 22,  1,
	 12,  5, 12, 18, 19, 12,  0, 16, 16,  5, 11, 10,  4, 14, 11,  6,  8, 14, 11,  4,
	  5,  8,  9, 10, 10, 11, 12,  3,  9,  9,  3,  5,  7,  4,  9, 10,  3, 10,  8,  0,
	  9, 14,  3,  8, 14,  8,  3,  9, 11,  4,  9, 17,  7,  2, 16, 11,  0,  6,  4, 11,
	  6,  2,  3,  7,  5,  0,  6,  6,  4,  3,  1,  6,  6,  0,  2,  4,  3,  3,  5,  6,
	  1,  2,  5,  4,  2,  1,  2,  3,  3,  3,  5,  3,  0,  3,  6,  4,  0,  4,  4,  0,
	  3,  5,  2,  1,  0,  2,  3,  2,  2,  2,  0,  3,  4,  3,  1,  3,  2,  1,  4,  3
};
static char wave_down[ WAVE_COLS ] = {
	  3,  2,  1,  3,  2,  6, 49, 63, 60, 94, 97, 60, 65, 84, 43, 47, 58, 66, 77, 87,
	 35, 68, 89, 33, 34, 21, 44, 44, 59, 96, 95, 46, 23, 28, 94, 68,  4, 25, 44, 37,
	 68, 64, 16, 39, 30, 32, 44, 40,  2, 53, 94, 11, 73, 48, 67, 63, 79, 59, 68, 65,
	 72, 54, 50, 44, 89, 33, 57, 35, 27, 30,100,  5, 88, 39, 18, 44, 37, 32, 11, 24,
	 47, 67,  7, 43, 32, 48, 12, 47, 18, 22, 39,  0, 22, 41,  5, 17, 39, 39, 22, 26,
	 38, 37,  7, 32, 10, 17, 20, 43, 18, 15, 55, 21, 11, 30, 30, 16, 27, 17, 13, 14,
	 13, 20,  6, 14, 18, 10, 19, 15, 14, 23, 23, 10, 24,  5, 11, 10, 10, 10, 10,  9,
	 12,  9, 15, 19,  6, 15, 10, 12, 10, 13, 19, 13, 17, 10, 13, 10, 20, 10, 10, 18,
	  4,  7,  8, 22,  4, 14, 17, 13,  2, 19, 10,  4, 20,  4,  6,  4, 17,  3, 11, 10,
	  4,  7,  4,  8, 11,  9, 12, 11,  6, 11,  9,  6,  4, 11, 12,  0,  8,  4,  5, 10,
	  6,  6, 14, 14,  2,  7, 13,  1,  4, 16, 15,  0, 16, 17,  0,  6, 11,  8,  6,  1,
	  3,  9,  6,  2,  4,  8,  6,  1,  4,  7,  4,  0,  3,  6,  3,  1,  5,  3,  6,  1,
	  8,  6,  3,  0,  5,  5,  6,  3,  3,  0,  1,  6,  6,  3,  0,  2,  4,  2,  3,  4,
	  2,  0,  1,  4,  3,  3,  2,  2,  2,  2,  3,  4,  0,  2,  4,  1,  4,  3,  0,  1
};

static void
draw_scope( short vh, short colours, GRECT *r )
{
	short i, x, y, mid, half, xy[4];

	mid = r->g_y + r->g_h / 2;
	half = r->g_h / 2 - 3;
	x = r->g_x + ( r->g_w - WAVE_COLS ) / 2;

	vsl_color( vh, WHITE );
	for( i = 1; i < 8; i++ ) {						/* graticule: columns of dots */
		xy[0] = xy[2] = r->g_x + ( r->g_w * i ) / 8;
		for( y = r->g_y + 3; y < r->g_y + r->g_h - 2; y += 4 ) {
			xy[1] = xy[3] = y;
			v_pline( vh, 2, xy );
		}
	}

	if( colours > 3 ) vsl_color( vh, GREEN );
	for( i = 0; i < WAVE_COLS; i++ ) {
		xy[0] = xy[2] = x + i;
		xy[1] = mid - ( half * wave_up[ i ] ) / 100;
		xy[3] = mid + ( half * wave_down[ i ] ) / 100;
		v_pline( vh, 2, xy );
	}
}

void
hndl_about( void )
{
	static short fixed = 0;
	short vh, work_in[11], work_out[57], i, d, cx;
	GRECT r, scope;

	if( !fixed ) {									/* character cells -> pixels, once only */
		for( i = 0; i < 3; i++ ) rsrc_obfix( ABOUT, i );
		fixed = 1;
	}

	form_center( ABOUT, ELTX(&r) );
	form_dial( FMD_START, 0, 0, 0, 0, ELTS(r) );
	objc_draw( ABOUT, ROOT, MAX_DEPTH, ELTS(r) );

	for( i = 0; i < 10; i++ ) work_in[ i ] = 1;
	work_in[ 10 ] = 2;
	vh = graf_handle( &d, &d, &d, &d );
	v_opnvwk( work_in, &vh, work_out );
	if( vh ) {
		short top = ABOUT[ ROOT ].ob_y;

		cx = ABOUT[ ROOT ].ob_x + ABOUT[ ROOT ].ob_width / 2;
		objc_xywh( ABOUT, AB_SCOPE, &scope );

		graf_mouse( M_OFF, 0L );
		draw_scope( vh, work_out[ 13 ], &scope );

		vswr_mode( vh, MD_TRANS );
		vst_alignment( vh, 1, 5, &d, &d );			/* centred, y = top of the cell */
		v_gtext( vh, cx, top + ( hchar * 37 ) / 4, "MIDI Sample Editor for the Atari ST" );
		v_gtext( vh, cx, top + hchar * 11, "Version 1.61" );
		v_gtext( vh, cx, top + ( hchar * 49 ) / 4, "\275 1993-2026 braveness23" );
		v_gtext( vh, cx, top + ( hchar * 27 ) / 2, "Free software, MIT License" );
		v_gtext( vh, cx, top + ( hchar * 59 ) / 4, "github.com/braveness23/CyberSample" );
		vst_height( vh, hchar >= 16 ? 26 : 12, &d, &d, &d, &d );	/* system font, doubled */
		v_gtext( vh, cx, top + ( hchar * 27 ) / 4, "CyberSample" );
		graf_mouse( M_ON, 0L );
		v_clsvwk( vh );
	}

	i = form_do( ABOUT, 0 ) & 0x7fff;
	form_dial( FMD_FINISH, 0, 0, 0, 0, ELTS(r) );
	ABOUT[ i ].ob_state &= ~SELECTED;
}
