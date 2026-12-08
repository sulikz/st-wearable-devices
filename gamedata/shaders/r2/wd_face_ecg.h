#ifndef WD_FACE_ECG_H
#define WD_FACE_ECG_H

#include "wd_face_arc.h"
#undef WD_CRT_SAMPLE

// The sweep shows WD_ECG_WINDOW seconds of trace in WD_ECG_SAMPLES steps, with a gap of WD_ECG_GAP steps ahead of the head
#define WD_ECG_SAMPLES		160.0
#define WD_ECG_WINDOW		2.6
#define WD_ECG_GAP			12.0
// Where it sits on the dial in degrees and in pixels of a 512 wide face, line and head sizes in the same pixels
#define WD_ECG_FACE			512.0
#define WD_ECG_FROM			130.0
#define WD_ECG_SPAN			-80.0
#define WD_ECG_BASE			178.0
#define WD_ECG_GAIN			-24.0
#define WD_ECG_HALF_WIDTH	1.6
#define WD_ECG_HEAD			4.5
// P wave lead before the R peak and the QT interval at 60 bpm, both in seconds
#define WD_ECG_P_LEAD		0.13
#define WD_ECG_QTC			0.4

float get_ecg_bump ( float t, float centre, float width, float height )
{
	float z	= (t - centre) / width;
	return height * exp( -z * z );
}

// One PQRST beat timed in seconds around the R peak on the beat
// P and QRS keep their widths at any rate, QT follows Bazett, so a fast rate mostly closes the gap after T
float get_ecg_wave ( float beat, float period )
{
	float after	= frac( beat ) * period;
	float before	= period - after;
	float qt	= WD_ECG_QTC * sqrt( period );
	return get_ecg_bump( after, 0.0, 0.018, 1.0 ) + get_ecg_bump( before, 0.0, 0.018, 1.0 )
		+ get_ecg_bump( before, 0.029, 0.012, -0.16 ) + get_ecg_bump( after, 0.033, 0.013, -0.3 )
		+ get_ecg_bump( before, WD_ECG_P_LEAD, 0.025, 0.12 ) + get_ecg_bump( after, 0.62 * qt, 0.12 * qt, 0.26 );
}

float2 get_ecg_point ( float index, float value )
{
	float angle	= radians( WD_ECG_FROM + WD_ECG_SPAN * index / (WD_ECG_SAMPLES - 1.0) );
	return (WD_ECG_BASE + WD_ECG_GAIN * value) * float2( cos( angle ), sin( angle ) );
}

float get_segment_distance ( float2 p, float2 a, float2 b )
{
	float2 ab	= b - a;
	float t		= saturate( dot( p - a, ab ) / max( dot( ab, ab ), 1e-6 ) );
	return length( p - a - ab * t );
}

// A monitor sweep where the head rewrites one sample per tick and older samples fade toward the gap ahead of it
// The colour carries the beat phase offset to the shader clock in r, the beat rate in bpm in g and the tone in b
float4 wd_ecg_sample ( float2 panel, float4 c )
{
	float2 face	= (panel - (PANEL_ORIGIN + 0.5 * PANEL_SIZE)) / PANEL_SIZE * WD_ECG_FACE;
	float2 reach	= fwidth( face );
	float aa	= max( max( reach.x, reach.y ), 1e-3 );
	if ( abs( length( face ) - WD_ECG_BASE ) > abs( WD_ECG_GAIN ) * 1.3 + WD_ECG_HEAD + 2.0 * aa )
		return float4( 0.0, 0.0, 0.0, 0.0 );
	float hz	= max( round( c.g * 255.0 ), 30.0 ) / 60.0;
	float period	= 1.0 / hz;
	float tick	= WD_ECG_WINDOW / WD_ECG_SAMPLES;
	float clock	= timers.x / tick;
	float head	= fmod( floor( clock ), WD_ECG_SAMPLES );
	float since	= frac( clock );
	float beat	= timers.x * hz + c.r;
	float angle	= degrees( atan2( face.y, face.x ) );
	angle		+= angle < 0.0 ? 360.0 : 0.0;
	float nearest	= floor( (angle - WD_ECG_FROM) / WD_ECG_SPAN * (WD_ECG_SAMPLES - 1.0) );
	float cover	= 0.0;
	[unroll]
	for ( int k = -2; k <= 2; ++k )
	{
		float index	= nearest + k;
		float back	= fmod( head - index + WD_ECG_SAMPLES, WD_ECG_SAMPLES );
		if ( index < 0.0 || index > WD_ECG_SAMPLES - 2.0 || back < 1.0 || back > WD_ECG_SAMPLES - WD_ECG_GAP - 1.0 )
			continue;
		float2 a	= get_ecg_point( index, get_ecg_wave( beat - (since + back) * tick * hz, period ) );
		float2 b	= get_ecg_point( index + 1.0, get_ecg_wave( beat - (since + back - 1.0) * tick * hz, period ) );
		float fade	= 1.0 - back / (WD_ECG_SAMPLES - WD_ECG_GAP);
		float stroke	= saturate( (WD_ECG_HALF_WIDTH - get_segment_distance( face, a, b )) / aa + 0.5 );
		cover		= max( cover, stroke * (0.1 + 0.9 * fade * fade) );
	}
	float2 tip	= get_ecg_point( head, get_ecg_wave( beat - since * tick * hz, period ) );
	cover		= max( cover, saturate( (WD_ECG_HEAD - length( face - tip )) / aa + 0.5 ) );
	return float4( get_arc_tone( c ) * c.a, cover );
}

#define WD_CRT_SAMPLE(I) (wd_ecg_sample( I.panel, I.c ) + min( tex2D( s_base, I.tc0 ).a, 0.0 ))

#endif
