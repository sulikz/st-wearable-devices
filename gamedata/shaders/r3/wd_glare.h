#ifndef WD_GLARE_H
#define WD_GLARE_H

#define WD_GLARE_F0		0.04
#define WD_GLARE_HAZE	0.05
#define WD_GLARE_GLOSS	64.0

float get_fresnel ( float facing )
{
	return WD_GLARE_F0 + (1.0 - WD_GLARE_F0) * pow( 1.0 - saturate( facing ), 5.0 );
}

float get_glare ( float3 view, float3 n, float3 to_sun )
{
	float lit	= saturate( dot( n, to_sun ) );
	float glare	= 0.0;
	[branch] if ( lit > 0.0 )
	{
		float lobe	= pow( saturate( dot( reflect( view, n ), to_sun ) ), WD_GLARE_GLOSS ) * (WD_GLARE_GLOSS + 2.0) / 6.2831853;
		glare		= lit * (WD_GLARE_HAZE + get_fresnel( -dot( view, n ) ) * lobe);
	}
	return glare;
}

#endif
