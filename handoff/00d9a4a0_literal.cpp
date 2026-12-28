// Handoff: the literal sweep draft of FUN_00d9a4a0, the closest one by the tool (see c5.md). Not tidy; 00d9a4a0.cpp is the readable version of the same logic.
// Target file: src/game/SPGonzago/SPCommonBehaviorTreeUtil.cpp, in place of the old body behind the marker 0x00d9a4a0.
// Flags: /O2 /MD /Gy /EHsc /TP /arch:SSE /fp:fast /Isrc/game/include. Same open points as named at the top of 00d9a4a0.cpp.
typedef SP::cSpatialObject Spat;
typedef Vector3 PlainV;
__forceinline cSPVector3& cSPVector3::operator=(const Vector3& v) { x = v.x; y = v.y; z = v.z; return *this; }
struct cBody { char pad00[0xc0]; float mLoco; };
namespace SP {
inline __declspec(noinline) Vector3* normalized_safe_v(Vector3* out, const Vector3* v)
{
    const float inverse = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z + 1e-08f);
    out->x = v->x * inverse; out->y = v->y * inverse; out->z = v->z * inverse;
    return out;
}
}
typedef cSPVector3 (__cdecl* NormalizeFunction)(const Vector3& v);
#define NORMALIZEDV(v) ((NormalizeFunction)&SP::normalized_safe_v)(v)
#define NORMALIZED(v) ((NormalizeFunction)&SP::normalized_safe)(v)
typedef bool (__thiscall* PickFunction)(void*, void*, const Vector3*, const Vector3*, Vector3*);
bool __stdcall PickSegment(struct Thing* obj, Vec3* a, Vec3* b, Vec3* out);
static __forceinline PlainV SumF_(const PlainV& a, const PlainV& b) { PlainV r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
static __forceinline PlainV SumL_(const PlainV& a, const PlainV& b) { PlainV r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
static __forceinline PlainV Dif_(const PlainV& a, const PlainV& b) { PlainV r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
static __forceinline PlainV Mul_(const PlainV& v, float f) { PlainV r; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; return r; }
static __forceinline PlainV MulL_(const PlainV& v, float f) { PlainV r; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; return r; }
static __forceinline PlainV SumP_(const PlainV& a, const PlainV& b) { PlainV r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
static __forceinline PlainV Center1_(const cSPBoundingBox& b) { return Mul_(SumP_(b.mMax, b.mMin), 0.5f); }
static __forceinline PlainV Center2_(const cSPBoundingBox& b) { PlainV r; r.x = (b.mMax.x + b.mMin.x) * 0.5f; r.y = (b.mMax.y + b.mMin.y) * 0.5f; r.z = (b.mMax.z + b.mMin.z) * 0.5f; return r; }
static __forceinline PlainV Center3_(const cSPBoundingBox& b) { PlainV r; r.x = (b.mMin.x + b.mMax.x) * 0.5f; r.y = (b.mMin.y + b.mMax.y) * 0.5f; r.z = (b.mMin.z + b.mMax.z) * 0.5f; return r; }
static __forceinline PlainV Center4_(const cSPBoundingBox& b) { PlainV r; r.x = (b.mMax.x + b.mMin.x) * 0.5f; r.y = (b.mMax.y + b.mMin.y) * 0.5f; r.z = (b.mMax.z + b.mMin.z) * 0.5f; return r; }
struct Tr_ {
    unsigned short mFlags, mModificationCount; cSPVector3 mTranslation; float mScale; Matrix33 mRot;
    __forceinline Tr_() : mFlags(0), mModificationCount(0), mTranslation(gStimulusDefaultVec), mScale(1.0f) { }
};
static __forceinline void TransformPoint_(const cSPTransform& t, Vector3& p)
{
    const cSPMatrix3& m = t.mRotation;
    if (t.mFlags & 2) {
        cSPVector3 r; r.x = p.x * m.xAxis.x + p.y * m.yAxis.x + p.z * m.zAxis.x; r.y = p.x * m.xAxis.y + p.y * m.yAxis.y + p.z * m.zAxis.y; r.z = p.x * m.xAxis.z + p.y * m.yAxis.z + p.z * m.zAxis.z; p.x = r.x; p.y = r.y; p.z = r.z;
    }
    p.x = t.mScale * p.x + t.mTranslation.x; p.y = t.mScale * p.y + t.mTranslation.y; p.z = t.mScale * p.z + t.mTranslation.z;
}
static __forceinline PlainV DifQ_(const Vector3& a, const Vector3& b) { PlainV r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
static __forceinline PlainV MulQ_(const Vector3& a, float f) { PlainV r; r.x = f * a.x; r.y = f * a.y; r.z = f * a.z; return r; }
static __forceinline PlainV SumQ_(const Vector3& a, const Vector3& b) { PlainV r; r.x = a.x; r.y = a.y; r.z = a.z; r.x += b.x; r.y += b.y; r.z += b.z; return r; }
static __forceinline void AddTo_(Vector3& a, Vector3 b) { cSPVector3 r(a); r.x += b.x; r.y += b.y; r.z += b.z; (cSPVector3&)a = r; }
Vector3f* FUN_00d9a4a0(Vector3f* out, void* creature, void* object)
{
    Spat* const target = (Spat*)object;
    bool isOnSurface = false; *(cSPVector3*)out = Center1_(target->GetWorldExtents());
    if (!(*((uint8_t*)target + 0x50) & 0x10)) {
        Spat& body = *(Spat*)((char*)creature + 0xc0);
        if (body.GetIsPlayerOwned() || ((PFN_Test)(*(void***)target)[0x48 / 4])(target) || ((PFN_Test)(*(void***)&body)[0x48 / 4])(&body)) {
            const cSPVector3 from(Center2_(body.GetWorldExtents()));
            const cSPVector3 to(*out);
            isOnSurface = ((PickFunction)&PickSegment)(SP::GameViewManager(), target, &from, &to, out);
        }
    }
    if (((PFN_Test)(*(void***)target)[0x48 / 4])(target) && !isOnSurface) {
        Tr_ transform;
        transform.mRot.Assign(DAT_0169f300);
        ((SpatialObjS_s00b308f0*)target)->LocalToWorldTransform((Transform*)&transform);
        const cSPBoundingBox& box = target->GetLocalExtents();
        Spat& body = *(Spat*)((char*)creature + 0xc0);
        cSPVector3 from(Center3_(body.GetWorldExtents()));
        cSPVector3 to(*out);
        ((cSPTransform&)transform).BackTransformPoint(from);
        ((cSPTransform&)transform).BackTransformPoint(to);
        float t = 0.0f;
        if (SP::LineIntersectsBox(from, to, box, &t)) {
            *(cSPVector3*)out = SumF_(from, Mul_(Dif_(to, from), t));
            TransformPoint_((cSPTransform&)transform, *out);
            return out;
        }
        const float radius = target->SpatialSlot29();
        const PlainV& step = MulQ_(NORMALIZEDV((const cSPVector3&)cSPVector3(Dif_(Center4_(body.GetWorldExtents()), *out))), radius); *(cSPVector3*)out = SumQ_(*out, step);
    }
    return out;
}
