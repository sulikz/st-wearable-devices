static const float WD_GRADE_BRIGHTNESS = 0.17f;
static const float WD_GRADE_CONTRAST = 1.30f;

float3 wd_grade(float3 base)
{
	return saturate((base - 0.5f) * WD_GRADE_CONTRAST + 0.5f + WD_GRADE_BRIGHTNESS);
}
