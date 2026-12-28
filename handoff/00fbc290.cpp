// HANDOFF h6, 0x00fbc290 cTerrainStateMgr_00fbc130::ComputeLightColors, unfinished: 1248 bytes against 1247
// target file: src/game/SPTerrain/SPTerrainStateMgr.cpp (replaces the body there); flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast
// needs the ColorRGB operators, Lerp_00fbc290, RGBToHSLFn_00fbc290 and FUN_0067fe30 that stand above UpdateLightColors
// (0x00fbc770, matched) in this branch: move them above this function
// `int n = 1; colors[n].w` is only a lever (a store through an index that is not a literal), not a proposal for the final text
struct Quad_00fbc290 {
    float x, y, z, w;
    Quad_00fbc290& operator*=(float s) { x *= s; y *= s; z *= s; w *= s; return *this; }
};
struct Tint_00fbc290 { float alpha, a, b, pad; };
// @ 0x00fbc290
void cTerrainStateMgr_00fbc130::ComputeLightColors(float* out, bool flag)
{
    const float v = (float)((double)(gLightCountA_00fbc770 - 1) * (double)gLightBlend_00fbc770);
    const int blend = SseTruncToInt(v);
    const float frac = v - (float)(unsigned)blend;
    CloudImage_00fbc130* const img = mpImageMain;
    const unsigned w = img->mnWidth;
    const unsigned lines = img->mnHeight;
    const int row = SseFloorToInt((1.0f - gLightBlend_00fbc770) * (float)(lines - 1));
    const int col = SseFloorToInt((float)(w - 1) * m030);

    Quad_00fbc290* const colors = (Quad_00fbc290*)out;
    int n = 1;
    if (!m264 && (SP::App_00fbc770()->GetActiveMode() != (IGameMode_00fbc770*)kScenarioMode || flag)) {
        const uint8_t* const pixel = img->mpData + (row * w + col) * 4;
        colors[0].z = (float)pixel[0] * 0.003921569f;
        colors[0].y = (float)pixel[1] * 0.003921569f;
        colors[0].x = (float)pixel[2] * 0.003921569f;
    } else {
        s00fb84e0::ColorRGB color;
        color.r = m28c;
        color.g = m290;
        color.b = m294;
        const float t = 1.0f - gLightBlend_00fbc770;
        float h, s, l;
        reinterpret_cast<RGBToHSLFn_00fbc290>(&FUN_0067ff30)(color, &h, &s, &l);
        s00fb84e0::ColorRGB pale;
        FUN_0067fe30(&pale.r, h, s * 0.5f, l);
        const s00fb84e0::ColorRGB mixed = (pale - color) * t + color;
        colors[0].x = mixed.r;
        colors[0].y = mixed.g;
        colors[0].z = mixed.b;
    }
    colors[0].w = 1.0f;
    const int offset = (row * w + col) * 4;
    const uint8_t* const pixelA = mpImageA->mpData + offset;
    colors[1].z = (float)pixelA[0] * 0.003921569f;
    colors[1].y = (float)pixelA[1] * 0.003921569f;
    colors[1].x = (float)pixelA[2] * 0.003921569f;
    colors[n].w = 1.0f;
    const uint8_t* const pixelB = mpImageB->mpData + offset;
    colors[2].z = (float)pixelB[0] * 0.003921569f;
    colors[2].y = (float)pixelB[1] * 0.003921569f;
    colors[2].x = (float)pixelB[2] * 0.003921569f;
    colors[2].w = 1.0f;

    const int rowC = SseTruncToInt((float)(lines - 1) * gLightBlend_00fbc770);
    const int colC = SseTruncToInt(m02c * (float)(w - 1));
    const float scale = (float)mpImageC->mpData[(rowC * w + colC) * 4] * 0.003921569f;

    Tint_00fbc290 blends[3];
    blends[0].alpha = Lerp_00fbc290(m21c[blend], m21c[blend + 1], frac);
    blends[1].alpha = Lerp_00fbc290(m21c[blend + 6], m21c[blend + 7], frac);
    blends[2].alpha = Lerp_00fbc290(m21c[blend + 12], m21c[blend + 13], frac);
    blends[0].b = Lerp_00fbc290(m21c[blend + 3], m21c[blend + 4], frac);
    blends[1].b = Lerp_00fbc290(m21c[blend + 9], m21c[blend + 10], frac);
    blends[2].b = Lerp_00fbc290(m21c[blend + 15], m21c[blend + 16], frac);
    blends[0].a = m200 * scale;
    blends[1].a = *(float*)&m204 * scale;
    blends[2].a = *(float*)&m208 * scale;
    colors[0] *= blends[0].a * blends[0].b;
    colors[0].w = blends[0].alpha;
    colors[1] *= blends[1].a * blends[1].b;
    colors[1].w = blends[1].alpha;
    colors[2] *= blends[2].a * blends[2].b;
    colors[2].w = blends[2].alpha;
}
