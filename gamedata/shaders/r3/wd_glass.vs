#include "common.h"
#include "skin.h"

struct vf
{
	float4 hpos : SV_Position;
	float2 tc0 : TEXCOORD0;
	float3 T : TEXCOORD1;
	float3 B : TEXCOORD2;
	float3 N : TEXCOORD3;
	float3 P : TEXCOORD4;
	float3 E : TEXCOORD5;
};

vf _main(v_model v)
{
	vf o;

	o.hpos = mul(m_WVP, v.P);
	o.tc0 = v.tc.xy;
	o.T = mul(m_W, v.T).xyz;
	o.B = mul(m_W, v.B).xyz;
	o.N = mul(m_W, v.N).xyz;
	o.P = mul(m_W, v.P).xyz;

	o.E = mul(mul(m_WV, v.P).xyz, (float3x3)m_V);

	return o;
}

#ifdef SKIN_NONE
vf main(v_model v) { return _main(v); }
#endif

#ifdef SKIN_0
vf main(v_model_skinned_0 v) { return _main(skinning_0(v)); }
#endif

#ifdef SKIN_1
vf main(v_model_skinned_1 v) { return _main(skinning_1(v)); }
#endif

#ifdef SKIN_2
vf main(v_model_skinned_2 v) { return _main(skinning_2(v)); }
#endif

#ifdef SKIN_3
vf main(v_model_skinned_3 v) { return _main(skinning_3(v)); }
#endif

#ifdef SKIN_4
vf main(v_model_skinned_4 v) { return _main(skinning_4(v)); }
#endif
