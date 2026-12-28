// 0x006e0030 ChartSet::BuildSpans, best version (agent e6). STARTED, not a match.
// Target file: src/game/SPEngine/SPGraphicsChartPacker.cpp (row in SPGraphicsChartPacker/nonmatching.txt)
// Flags: /O2 /MD /Gy /EHsc /TP /arch:SSE /fp:fast
// To put it in place:
//   1. add  #include "sse_helpers.h"  after  #include <math.h>  (match/include, reviewed helpers SseFloorToInt / SseCeilToInt)
//   2. replace the file's struct SpanVector by the one below and add VertVector after it
//   3. replace the body of ChartSet::BuildSpans by the one below
// Everything else it uses (Cluster, ChartSet, ClusterVec2, vector_s0047_3e40, gGridResolution) is in the file already.
// Result: 1177 bytes, original 1176. Same instructions apart from the numbers of the float registers and one product.

// ---- part 1: helpers ----
struct SpanVector {
    int* mpBegin;
    int* mpEnd;
    int size() const { return (int)(mpEnd - mpBegin); }
    int& operator[](int n) { return mpBegin[n]; }
    void clear()
    {
        int* const first = mpBegin;
        int* const last = mpEnd;
        memcpy(first, last, (char*)mpEnd - (char*)last);
        mpEnd -= last - first;
    }
    void resize(unsigned n, const int& value) { ((vector_s0047_3e40<unsigned int, 4>*)this)->resize(n, *(const unsigned int*)&value); }   // 0x004746c0
};

struct VertVector { ClusterVec2* mpBegin; ClusterVec2* mpEnd; int size() const { return (int)(mpEnd - mpBegin); } ClusterVec2& operator[](int n) { return mpBegin[n]; } };
// ---- part 2: the function ----
// Retail takes the cluster on the stack with the chart set in ECX (which it does not use) and returns true.
// @ 0x006e0030
bool ChartSet::BuildSpans(Cluster* cluster)
{
    const int lastColumn = SseFloorToInt(gGridResolution * cluster->mWidth);
    SseCeilToInt(gGridResolution * cluster->mHeight);   // retail computes the height as well and does not use it

    SpanVector& minSpans = (SpanVector&)cluster->mMinSpansBegin;
    minSpans.clear();
    SpanVector& maxSpans = (SpanVector&)cluster->mMaxSpansBegin;
    maxSpans.clear();
    minSpans.resize(lastColumn + 1, gGridResolution);
    maxSpans.resize(lastColumn + 1, 0);
    cluster->mMaxSpanHeight = 0;

    VertVector& verts = (VertVector&)cluster->mVertBegin;
    const int count = verts.size();
    for (int i = 0; i < count; ++i) {
        ClusterVec2 a = verts[i];
        ClusterVec2 b = verts[(i + 1) % count];
        float maxX = b.x;
        if (!(maxX > a.x)) {
            const ClusterVec2 temp = a;
            a = b;
            b = temp;
            maxX = b.x;
        }
        const bool isRising = b.y > a.y;
        int first = SseFloorToInt(gGridResolution * a.x);
        int last = SseFloorToInt(gGridResolution * maxX);
        if (first < 0)
            first = 0;
        if (last >= lastColumn)
            last = lastColumn;
        const float width = maxX - a.x;
        if (fabsf(width) < 0.0001f) {
            for (int k = first; k <= last; ++k) {
                int low, high;
                if (isRising) {
                    low = SseFloorToInt(gGridResolution * a.y);
                    high = SseCeilToInt(gGridResolution * b.y);
                } else {
                    low = SseFloorToInt(gGridResolution * b.y);
                    high = SseCeilToInt(gGridResolution * a.y);
                }
                if (maxSpans[k] < high)
                    maxSpans[k] = high;
                if (minSpans[k] > low)
                    minSpans[k] = low;
            }
        } else {
            const float slope = (b.y - a.y) / width;
            const float intercept = (a.y - slope * a.x) * gGridResolution;
            for (int k = first; k <= last; ++k) {
                const float left = k == first ? gGridResolution * a.y : k * slope + intercept;
                const float right = k == last ? gGridResolution * b.y : (k + 1) * slope + intercept;
                int low, high;
                if (isRising) {
                    low = SseFloorToInt(left);
                    high = SseCeilToInt(right);
                } else {
                    low = SseFloorToInt(right);
                    high = SseCeilToInt(left);
                }
                if (maxSpans[k] < high)
                    maxSpans[k] = high;
                if (minSpans[k] > low)
                    minSpans[k] = low;
            }
        }
    }

    const int columns = maxSpans.size();
    for (int k = 0; k < columns; ++k) {
        if (cluster->mMaxSpanHeight < maxSpans[k])
            cluster->mMaxSpanHeight = maxSpans[k];
        if (minSpans[k] == gGridResolution)
            minSpans[k] = 0;
    }
    return true;
}
