// 0x0075ca60 cMultiBlender::UpdateBlend, best version (f6). Target: src/game/SPEngine/SPGraphicsMultiBlender.cpp, in place of its "// @ 0x0075ca60" region.
// Flags: /O2 /MD /Gy /EHsc /TP /arch:SSE /fp:fast /GS-
// ALSO NEEDED in the file: the global `struct cMultiBlender` (stand-in at the top) must give FrameAt a visible body instead of the declaration:
//     __declspec(noinline) unsigned char* FrameAt(unsigned int index)    // 0x011fda50
//     {
//         const unsigned char* const self = (const unsigned char*)this;
//         return *(unsigned char* const*)(self + 8) + *(const unsigned int*)(self + 0x10) * index;
//     }
// (without it cl moves the FrameAt calls in front of the other arguments; recheck the file's matched functions after that change)
struct BlendQuat { float x, y, z, w; };
struct __declspec(align(16)) BlendVec {
    float x, y, z;
    __forceinline BlendVec() {}
    __forceinline BlendVec(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
static __forceinline BlendVec Cross(const BlendVec& a, const BlendVec& b)
{
    return BlendVec(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
static __forceinline BlendVec Scale(const BlendVec& a, const float& s) { return BlendVec(a.x * s, a.y * s, a.z * s); }
static __forceinline BlendVec Sum(const BlendVec& a, const BlendVec& b) { return BlendVec(b.x + a.x, b.y + a.y, b.z + a.z); }
static __forceinline float Dot(const BlendVec& a, const BlendVec& b) { return a.z * b.z + a.y * b.y + a.x * b.x; }
static __forceinline BlendVec Imag(const float* q) { return BlendVec(q[0], q[1], q[2]); }
static __forceinline BlendVec NegImag(const float* q) { return BlendVec(-q[0], -q[1], -q[2]); }

// @ 0x0075ca60
void cMultiBlender::UpdateBlend() {
    int firstBlend = mFirstBlend;
    const unsigned numNodes = m_numNodes;
    float baseWeight = 0.0f;
    bool started = false;
    if (firstBlend != mMaxAnims) {
        if (mTotalWeight >= 1.0f) {
            baseWeight = mWeights[firstBlend];
            const unsigned size = m_maxNodeSize * numNodes;
            memcpy(OutputBuf(), InterpNode(firstBlend, 0), size);
            firstBlend++;
            started = true;
        } else {
            baseWeight = 1.0f - mTotalWeight;
        }
    }
    if (!started) {
        if (mPoseKeys)
            memcpy(OutputBuf(), mPoseKeys, m_maxNodeSize * numNodes);
        else
            SetIdentityNodes(OutputBuf(), &m_outputFormat, numNodes, m_maxNodeSize);
    }

    Pose* dst = (Pose*)OutputBuf();
    for (unsigned n = 0; n < numNodes; n++) {
        float total = baseWeight;
        for (int a = firstBlend; a < mNumAnims; a++) {
            if (mBlending[a]) {
                float w = mWeights[a];
                total = w + total;
                if (0.0f < w)
                    BlendNodes(dst, dst, InterpNode(a, (int)n), *(const unsigned*)&m_outputFormat, w / total);
            }
        }
        const int numAll = mNumAnims;
        for (int a = mFirstAdd; a < numAll; a++) {
            if (!mBlending[a]) {
                Pose* key = (Pose*)(m_maxNodeSize * n + mPoseKeys);
                Pose* pose = InterpNode(a, (int)n);
                BlendVec delta;
                float deltaW;
                {
                    const BlendVec av = NegImag(key->q);
                    const BlendVec bv = Imag(pose->q);
                    delta = Sum(Sum(Scale(bv, key->q[3]), Scale(av, pose->q[3])), Cross(av, bv));
                    deltaW = pose->q[3] * key->q[3] - Dot(av, bv);
                }
                dst->p[0] = dst->p[0] + (pose->p[0] - key->p[0]);
                dst->p[1] = dst->p[1] + (pose->p[1] - key->p[1]);
                dst->p[2] = dst->p[2] + (pose->p[2] - key->p[2]);
                {
                    const BlendVec av = Imag(dst->q);
                    const BlendVec sum = Sum(Sum(Scale(delta, dst->q[3]), Scale(av, deltaW)), Cross(av, delta));
                    BlendQuat out;
                    out.x = sum.x; out.y = sum.y; out.z = sum.z;
                    out.w = deltaW * dst->q[3] - Dot(av, delta);
                    *(BlendQuat*)dst->q = out;
                }
            }
        }
        dst = (Pose*)((char*)dst + m_maxNodeSize);
    }
}
