#ifndef WD_SCREEN_FX_H
#define WD_SCREEN_FX_H

#if defined(SHADER_BUS) && SHADER_BUS >= 7
#include "wd_hash.h"
#include "wd_glare.h"

// x interference level, y 1 with no glass over the screen, written by wd_screen_fx.script
uniform float4	bus_wd_screen_interference;
uniform float4	bus_engine_sun_los;

// roll adds the hum bar and the torn rows, which need the screen's own panel frame
float3 apply_interference ( float3 rgb, float level, float2 norm, float2 grid, bool roll )
{
	uint2 cell	= (uint2)( floor( grid ) + 8192.0 );
	uint row	= wd_hash( cell.y ^ wd_hash( (uint)( timers.x * 30.0 ) ) );
	if ( roll )
	{
		float phase	= frac( norm.y - timers.x * 0.27 ) - 0.5;
		float bar	= exp( -phase * phase * 60.0 );
		float tear	= (row >> 16u) / 65535.0 > 1.0 - 0.03 * level ? 0.45 : 1.0;
		rgb		*= (1.0 - 0.4 * level * bar) * lerp( 1.0, tear, level );
	}
	float snow	= (wd_hash( cell.x ^ row ) & 65535u) / 65535.0 - 0.5;
	return max( 0.0, rgb + snow * 0.3 * level );
}

float3 get_sun_glare ( float2 panel )
{
	float3 view	= normalize( mul( m_WV, float4( panel, 0.0, 1.0 ) ) );
	float3 n	= normalize( cross( mul( m_WV, float4( 1.0, 0.0, 0.0, 0.0 ) ), mul( m_WV, float4( 0.0, 1.0, 0.0, 0.0 ) ) ) );
	n		= dot( n, view ) > 0.0 ? -n : n;
	return L_sun_color * get_glare( view, n, -L_sun_dir_e );
}

float3 apply_screen_fx ( float3 rgb, float2 norm, float2 grid, float2 panel, bool roll )
{
	float level	= bus_wd_screen_interference.x;
	[branch] if ( level > 0.0 )
		rgb		= apply_interference( rgb, level, norm, grid, roll );
	bool has_glare	= bus_engine_sun_los.x > 0.5;
#ifdef SM_5
	has_glare	= has_glare && bus_wd_screen_interference.y > 0.5;
#endif
	[branch] if ( has_glare )
		rgb		+= get_sun_glare( panel );
	return rgb;
}
#else
float3 apply_screen_fx ( float3 rgb, float2 norm, float2 grid, float2 panel, bool roll )
{
	return rgb;
}
#endif

#endif
