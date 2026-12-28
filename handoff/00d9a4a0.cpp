// Handoff draft for FUN_00d9a4a0, NOT a match yet (see c5.md).
// Target file: src/game/SPGonzago/SPCommonBehaviorTreeUtil.cpp. Replace the body behind the marker 0x00d9a4a0; everything here goes in its place.
// Flags: /O2 /MD /Gy /EHsc /TP /arch:SSE /fp:fast /Isrc/game/include (as for the matched neighbours).
// Open points besides the bytes:
//  - VisibleNormalizedSafe is a stand-in for SP::normalized_safe with a visible body (needed for the shared stack slot). For the final
//    version give SP::normalized_safe itself the visible body, as SPCreaturePersonality.cpp does, or the call goes to a wrong name.
//  - PickSegment is defined in SPEditors/_at_00f00000.cpp with `struct Vec3`, but in this file `Vec3` is a typedef of ObstaclePoint, so the
//    declaration below gives another mangled name than the definition. Must be fixed for name_check (the call is cast to its real thiscall form).
namespace {
typedef SP::cSpatialObject PickedObject;
typedef bool (__thiscall* PickFunction)(void*, void*, const Vector3*, const Vector3*, Vector3*);
typedef cSPVector3 (__cdecl* NormalizeFunction)(const Vector3& v);
}
bool __stdcall PickSegment(struct Thing* obj, Vec3* a, Vec3* b, Vec3* out);
__forceinline cSPVector3& cSPVector3::operator=(const Vector3& v) { x = v.x; y = v.y; z = v.z; return *this; }

inline __declspec(noinline) Vector3* VisibleNormalizedSafe(Vector3* out, const Vector3* v)
{
    const float inverse = 1.0f / sqrtf(v->x * v->x + v->y * v->y + v->z * v->z + 1e-08f);
    out->x = v->x * inverse; out->y = v->y * inverse; out->z = v->z * inverse;
    return out;
}

static __forceinline Vector3 SumOf(const Vector3& a, const Vector3& b) { Vector3 r; r.x = a.x + b.x; r.y = a.y + b.y; r.z = a.z + b.z; return r; }
static __forceinline Vector3 DifferenceOf(const Vector3& a, const Vector3& b) { Vector3 r; r.x = a.x - b.x; r.y = a.y - b.y; r.z = a.z - b.z; return r; }
static __forceinline Vector3 ScaledBy(const Vector3& v, float f) { Vector3 r; r.x = v.x * f; r.y = v.y * f; r.z = v.z * f; return r; }
static __forceinline Vector3 TimesFactor(const Vector3& v, float f) { Vector3 r; r.x = f * v.x; r.y = f * v.y; r.z = f * v.z; return r; }
static __forceinline Vector3 Moved(const Vector3& a, const Vector3& b) { Vector3 r; r.x = a.x; r.y = a.y; r.z = a.z; r.x += b.x; r.y += b.y; r.z += b.z; return r; }

// The centre of a box, in the three spellings the four uses need.
static __forceinline Vector3 CenterOf(const cSPBoundingBox& b) { return ScaledBy(SumOf(b.mMax, b.mMin), 0.5f); }
static __forceinline Vector3 CenterFromMax(const cSPBoundingBox& b) { Vector3 r; r.x = (b.mMax.x + b.mMin.x) * 0.5f; r.y = (b.mMax.y + b.mMin.y) * 0.5f; r.z = (b.mMax.z + b.mMin.z) * 0.5f; return r; }
static __forceinline Vector3 CenterFromMin(const cSPBoundingBox& b) { Vector3 r; r.x = (b.mMin.x + b.mMax.x) * 0.5f; r.y = (b.mMin.y + b.mMax.y) * 0.5f; r.z = (b.mMin.z + b.mMax.z) * 0.5f; return r; }

// cSPTransform with its default constructor written inline.
struct IdentityTransform {
    unsigned short mFlags, mModificationCount; cSPVector3 mTranslation; float mScale; Matrix33 mRotation;
    __forceinline IdentityTransform() : mFlags(0), mModificationCount(0), mTranslation(gStimulusDefaultVec), mScale(1.0f) { mRotation.Assign(DAT_0169f300); }
};

static __forceinline void ToWorld(const cSPTransform& t, Vector3& p)
{
    const cSPMatrix3& m = t.mRotation;
    if (t.mFlags & 2) {
        cSPVector3 r;
        r.x = p.x * m.xAxis.x + p.y * m.yAxis.x + p.z * m.zAxis.x;
        r.y = p.x * m.xAxis.y + p.y * m.yAxis.y + p.z * m.zAxis.y;
        r.z = p.x * m.xAxis.z + p.y * m.yAxis.z + p.z * m.zAxis.z;
        p.x = r.x; p.y = r.y; p.z = r.z;
    }
    p.x = t.mScale * p.x + t.mTranslation.x;
    p.y = t.mScale * p.y + t.mTranslation.y;
    p.z = t.mScale * p.z + t.mTranslation.z;
}

static __forceinline bool HasSolidBounds(PickedObject* object) { return ((PFN_Test)(*(void***)object)[0x48 / 4])(object); }

// The point on the surface of `object` that faces the creature; the centre of its bounds if there is no better one.
Vector3f* FUN_00d9a4a0(Vector3f* out, void* creature, void* object)
{
    PickedObject* const target = (PickedObject*)object;
    bool isOnSurface = false;
    *(cSPVector3*)out = CenterOf(target->GetWorldExtents());

    if (!(*((uint8_t*)target + 0x50) & 0x10)) {
        PickedObject& body = *(PickedObject*)((char*)creature + 0xc0);
        if (body.GetIsPlayerOwned() || HasSolidBounds(target) || HasSolidBounds(&body)) {
            const cSPVector3 from(CenterFromMax(body.GetWorldExtents()));
            const cSPVector3 to(*out);
            isOnSurface = ((PickFunction)&PickSegment)(SP::GameViewManager(), target, &from, &to, out);
        }
    }

    if (HasSolidBounds(target) && !isOnSurface) {
        IdentityTransform transform;
        ((SpatialObjS_s00b308f0*)target)->LocalToWorldTransform((Transform*)&transform);
        const cSPBoundingBox& box = target->GetLocalExtents();
        PickedObject& body = *(PickedObject*)((char*)creature + 0xc0);
        cSPVector3 from(CenterFromMin(body.GetWorldExtents()));
        cSPVector3 to(*out);
        ((cSPTransform&)transform).BackTransformPoint(from);
        ((cSPTransform&)transform).BackTransformPoint(to);
        float t = 0.0f;
        if (SP::LineIntersectsBox(from, to, box, &t)) {
            *(cSPVector3*)out = SumOf(from, ScaledBy(DifferenceOf(to, from), t));
            ToWorld((cSPTransform&)transform, *out);
            return out;
        }
        const float radius = target->SpatialSlot29();
        // One full expression: only then the temporary box and the normalized vector get different stack slots.
        const Vector3& step = TimesFactor(((NormalizeFunction)&VisibleNormalizedSafe)(
            (const cSPVector3&)cSPVector3(DifferenceOf(CenterFromMin(body.GetWorldExtents()), *out))), radius);
        *(cSPVector3*)out = Moved(*out, step);
    }
    return out;
}
