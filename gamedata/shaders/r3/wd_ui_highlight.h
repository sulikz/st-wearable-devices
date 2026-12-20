#include "common.h"
#include "sload.h"
#include "wd_ui_grade.h"

static const float3 WD_LIT_TINT = float3(0.91f, 0.588f, 0.165f);
static const float WD_LIT_LIFT = 0.22f;
static const float WD_LIT_RIM = 0.55f;
static const float WD_LIT_RIM_POWER = 2.0f;

float3 wd_light_up(float3 base, float3 normal)
{
	float3 color = wd_grade(base);
	float rim = pow(saturate(1.0f - abs(normalize(normal).z)), WD_LIT_RIM_POWER);
	return saturate(lerp(color, WD_LIT_TINT, WD_LIT_LIFT) + WD_LIT_TINT * rim * WD_LIT_RIM);
}

float4 main(p_bumped I) : SV_TARGET
{
	float4 color = s_base.Sample(smp_base, I.tcdh.xy);
#ifdef WD_LIT_CUTOUT
	clip(color.a - 0.5f);
	color.a = 1.0f;
#endif
	return float4(wd_light_up(color.rgb, I.M3), color.a);
}
