#ifndef WD_BODY_FILL_H
#define WD_BODY_FILL_H

#include "wd_face_arc.h"
#undef WD_CRT_SAMPLE

#ifndef WD_BODY_HATCH_PITCH
#define WD_BODY_HATCH_PITCH	13.9
#endif
#ifndef WD_BODY_HATCH_LIGHT
#define WD_BODY_HATCH_LIGHT	0.505
#endif

float get_body_hatch ( float2 panel )
{
	float2 art	= (panel - PANEL_ORIGIN) / PANEL_SIZE * PANEL_ART;
	float run	= (art.x + art.y) / WD_BODY_HATCH_PITCH;
	float phase	= frac( run );
	float edge	= max( fwidth( run ), 1e-4 );
	float inside	= phase < WD_BODY_HATCH_LIGHT ? min( phase, WD_BODY_HATCH_LIGHT - phase ) : -min( phase - WD_BODY_HATCH_LIGHT, 1.0 - phase );
	return saturate( inside / edge + 0.5 );
}

#ifdef WD_BODY_MASK
#define WD_PARTS_MIN_CHROMA	0.2

Texture2D	s_parts;

float get_part_code ( float3 part )
{
	float high	= max( part.r, max( part.g, part.b ) );
	float low	= min( part.r, min( part.g, part.b ) );
	float3 bits	= step( ( high + low ) * 0.5, part );
	return high - low > WD_PARTS_MIN_CHROMA ? dot( bits, float3( 4.0, 2.0, 1.0 ) ) : -1.0;
}

float4 wd_body_sample ( float2 tc, float2 panel, float4 c )
{
	float4 art	= s_base.Sample( smp_base, tc );
	float key	= c.a * 255.0 / 32.0;
	float cover	= abs( get_part_code( s_parts.Sample( smp_nofilter, tc + float2( 0.5, 0.0 ) ).rgb ) - floor( key ) ) < 0.5 ? art.a : 0.0;
	if ( frac( key ) < 0.5 )
		cover	*= get_body_hatch( panel );
	return float4( c.rgb, cover );
}
#else
float4 wd_body_sample ( float2 tc, float2 panel, float4 c )
{
	float4 art	= s_base.Sample( smp_base, tc );
	float cover	= art.a;
	if ( c.a < 0.75 )
		cover	*= get_body_hatch( panel );
	return float4( c.rgb * art.rgb, cover );
}
#endif

#define WD_CRT_SAMPLE(I) wd_body_sample( I.tc0, I.panel, I.c )

#endif
