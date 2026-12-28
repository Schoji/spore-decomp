// 0x0102d1b0 TryPurchaseOffer -- STARTED, best version: 1569 bytes (retail 1569); only ebx and ebp are swapped in one loop
// target file: src/game/SPGonzago/SPSpaceCommActions.cpp, in place of TryPurchaseOffer (line 1127 to its closing brace)
// flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast /GS-
// Everything below goes there; nothing else in the file has to change. The helper types are drafts: before a commit
// remove the unused ones and suffix or replace names that repeat a header class (see d5.md).
struct HVec { PaintSystemHost** b; PaintSystemHost** e; PaintSystemHost** c; __forceinline int size() const { return (int)(e - b); } };
struct Msg { void** vptr; volatile long rc; int d0; uint pad[9]; uint id; uint pad34; uint flags; uint pad3c;
    __forceinline Msg(uint id_, const uint& data) { id = id_; vptr = vtbl_UI_BehaviorMessage; _InterlockedExchange(&rc, 0); vptr = vtbl_SlotMessage; flags = 0; d0 = data; }
    __forceinline Msg(uint id_, PaintSystemHost* s) { id = id_; vptr = vtbl_UI_BehaviorMessage; _InterlockedExchange(&rc, 0); vptr = vtbl_SlotMessage; flags = 0; d0 = nounField(s, 0x70); }
    __forceinline ~Msg() { vptr = vtbl_SlotMessage; int i = 0; uint bit = 1; for (; i < 32; ++i) { if ((flags & bit) && ((IRel**)((char*)this + 8))[i * 2]) ((IRel**)((char*)this + 8))[i * 2]->Release(); bit = _rotl(bit, 1); } } };
struct ActData { char pad[0x1c]; float f1c; float f20; char pad24[0x30 - 0x24]; __forceinline ActData(const cSPVector3* p, const Quat4* q) { ((ActionTargetData*)this)->ActionTargetData::ActionTargetData(p, q); } __forceinline ~ActData() { ((CActTarget_s00ad_7ad0*)this)->Dtor(); } };
struct Spatial { virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28();
  virtual const cSPVector3& GetPosition(); virtual const Quat4& GetOrientation(); virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6c(); virtual float GetF70(); virtual float GetF74(); };
struct InvBase { virtual void b0(); char pad[0x30]; }; struct Inventory : InvBase, Spatial { __forceinline Spatial* Sp() { return (Spatial*)((char*)this + 0x34); } __forceinline Spatial& Sr() { return *(Spatial*)((char*)this + 0x34); } };
struct CommStr { char* b; char* e; char* c; int alloc;
  __forceinline void AllocateSelf(uint n) { b = (char*)operator new[](n, "Simulator", 0, 0, "c:\\BuildAgent\\allocator.h", 0xd1); e = b; c = b + n; }
  static __forceinline char* Copy(const char* first, const char* last, char* out) { memcpy(out, first, (uint)(last - first)); return out + (last - first); }
  __forceinline CommStr(const char* s, uint n) : b(0), e(0), c(0) { AllocateSelf(n + 1); e = Copy(s, s + n, b); *e = 0; }
  __forceinline ~CommStr() { if ((c - b) > 1 && b) operator delete[](b); } };
static __forceinline void PostStr(const char* s, uint n) { ((Ns00ae9490::SpaceTool*)SP::GetCommManager())->AssignString((Ns00ae9490::String64*)&(const CommStr&)CommStr(s, n)); }
static __forceinline void SendStarEvent(int key, PaintSystemHost* emp, int v) { Z3 a, b, c, d; FUN_00e39ab0(key, emp, (int*)&d, (uint32_t*)&c, v, 0, (uint32_t*)&b, (int*)&a); }
static __forceinline float LenSq(const cSPVector3& d) { return d.z * d.z + d.y * d.y + d.x * d.x; }
static __forceinline cSPVector3 Diff(const cSPVector3& a, const cSPVector3& b) { return cSPVector3(a.x - b.x, a.y - b.y, a.z - b.z); }
static __forceinline float LenSqA(const cSPVector3& d) { return d.y * d.y + d.z * d.z + d.x * d.x; }
static __forceinline float LenSqV(cSPVector3 d) { return d.y * d.y + d.z * d.z + d.x * d.x; }
static __forceinline cSPVector3 DiffA(const cSPVector3& a, const cSPVector3& b) { cSPVector3 r(a); r.x -= b.x; r.y -= b.y; r.z -= b.z; return r; }
static __forceinline float DistSq(const cSPVector3& a, const cSPVector3& b) { return LenSqV(DiffA(a, b)); }
static __forceinline const cSPVector3& PosOf(Spatial* s) { return s->GetPosition(); }
struct StarRec { int p[4]; HVec mPlanets; };
struct Inv3 { char pad[0x34]; Spatial mSpatial; __forceinline Spatial* GetSp() { return &mSpatial; } __forceinline Spatial& GetSr() { return mSpatial; } __forceinline const cSPVector3& GetPosition() { return mSpatial.GetPosition(); } };
struct SpatialP { virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24(); virtual void v28(); virtual const cSPVector3* GetPosition(); };
struct Inv4 { char pad[0x34]; SpatialP mSpatial; };
struct NounV { virtual void v00(); char pad[0x30]; }; struct Inv5 : NounV, SpatialP { int x; };
static __forceinline cSPVector3 PosCopy(Spatial* s) { return s->GetPosition(); }
static __forceinline cSPVector3 PosCopyR(Spatial& s) { return s.GetPosition(); }
struct SpaceToolS { __forceinline void Assign(const CommStr& s) { ((Ns00ae9490::SpaceTool*)this)->AssignString((Ns00ae9490::String64*)&s); } };
static __forceinline void CopyPos(cSPVector3& o, Spatial& s) { o = s.GetPosition(); }
struct Avatar : Spatial { __forceinline const cSPVector3& Pos() { return GetPosition(); } };
struct Avatar2 { __forceinline const cSPVector3& Pos() { return ((Spatial*)this)->GetPosition(); } };
struct Inv2 { char pad[0x34]; Avatar2 mAvatar; __forceinline Avatar2& Get() { return mAvatar; } __forceinline Avatar2* GetP() { return &mAvatar; } __forceinline const cSPVector3& Pos() { return mAvatar.Pos(); } };
#define INV ((SP::cSPSimulatorSpaceGame*)SP::GetUFOSimulator())->GetPlayerInventory()
static __forceinline Spatial* FindNearest(StarRec* star)
{
    HVec* const list = &star->mPlanets;
    Spatial* best = 0;
    const cSPVector3 P = ((Inv3*)INV)->mSpatial.GetPosition();
    const int& n = list->size();
    for (int i = 0; i < n; i++) {
        if (((::cPlanet_s00c8_30f0*)list->b[i])->GetTechLevel() == 5) {
            if (DistSq(P, ((Spatial*)list->b[i])->GetPosition()) < 3.40282346e+38f)
                best = (Spatial*)list->b[i];
        }
    }
    return best;
}
void TryPurchaseOffer(int arg, PaintSystemHost* sort, int price)
{
    int basePrice = sort->m_bba990();
    uint key = 0x92a95b57;
    bool exact = false;
    if (price == ((cSPSpaceEconomyTuning*)GetSpaceEconomyTuning())->GetTradeCaptureOfferPrice(4)) {
        key = 0x57c98667;
        exact = true;
    }
    int delta = price - basePrice;
    bool capture;
    if (delta > GetSpaceEconomyTuning()->m_102ffc0()) {
        ((SP::cRelationshipManager*)SP::RelationshipManager())->RecordEvent(arg, SP::GetPlayerEmpireID(), (SP::eRelationshipEvents)0x55901b3, 1.0f);
        key = 0xe8a568ec;
        capture = true;
    } else if (delta > GetSpaceEconomyTuning()->m_102ff40()) {
        key = 0x57c98667;
        capture = true;
    } else if (exact) {
        capture = true;
    } else {
        if (delta > GetSpaceEconomyTuning()->m_102ff80()) {
            key = 0x81034ee0;
        } else {
            ((SP::cRelationshipManager*)SP::RelationshipManager())->RecordEvent(arg, SP::GetPlayerEmpireID(), (SP::eRelationshipEvents)0x5590199, 1.0f);
            key = 0x92a95b57;
        }
        capture = false;
    }
    if (capture) {
        SendStarEvent(0xfdd30461, EmpireHost(arg), (int)nounField(sort, 0x70));
        FUN_00c8ce40(sort, GetSpaceEconomyTuning()->m_1030560(), 1, GetSpaceEconomyTuning()->m_10305b0(), 1,
                    GetSpaceEconomyTuning()->m_1030600(), 0);
        ((cSpaceTradeRouteManager*)((cStarManager_s00ba_6490*)SP::StarManager())->GetTradeInfo())->RemoveAllTradeRoutesFromSystem(sort);
        int count = *(unsigned char*)((char*)sort + 0xac);
        for (int i = 0; i < count; i++) {
            PaintSystemHost* p = sort->m_bbaa60(i);
            if (((SimCivObject_c7_s00b8_dab0*)p)->GetRecordType() == 5) {
                PaintSystemHost* planet;
                ((n00bb59b0::cStarManager*)SP::StarManager())->GetOrActivatePlanet((n00bb59b0::cPlanetRecord_s00bb59b0*)p, (n00bb59b0::cPlanet**)&planet);
                if (!planet->m_c70c00()) planet->m_c71e70();
                SimCivObject_Func705c0((SimCivObject_c7*)p, 0x7fffffff);
            }
        }
        const uint starID = nounField(sort, 0x70); ((PaintSystemHost*)SP::GetCommManager())->m_ae9140((int)starID);
        switch (GetUniverseContext()) {
        case 0:
            SP::FUN_01044640();
            ((MsgServer*)SP::MessageServer())->Post(0x678a3ef, 0, 0);
            ((Ns00ae9490::SpaceTool*)SP::GetCommManager())->AssignString((Ns00ae9490::String64*)&(const CommStr&)CommStr("SPG_SystemSurrender_Diplomatic_Planet", 0x25));
            break;
        case 1: {
            Spatial* const best = FindNearest((StarRec*)((::S_00c8b770*)ActiveStarHost())->Get());
            if (best) {
                const cSPVector3 pos = best->GetPosition();
                const Quat4 Q = best->GetOrientation();
                ActData ev(&pos, &Q);
                ev.f20 = best->GetF70();
                ev.f1c = best->GetF74();
                ((Ns00ae08b0::cTriggerMgr*)SP::TribeRelationshipManager())->PostAction(0x5f848353, (int)&ev, 0);
                ((Ns00ae9490::SpaceTool*)SP::GetCommManager())->AssignString((Ns00ae9490::String64*)&(const CommStr&)CommStr("SPG_SystemSurrender_Diplomatic_Solar", 0x24));
            }
            break;
        }
        }
        ((SP::cAchievementsController*)GetController_00675250())->AutoTest(0xd3f14a26, 1);
        ((SP::cSPBadgeManager*)((SP::cGameNounManager*)SpaceGameGet())->GetPlayerTribe())->FUN_00fe5430(0x1a, 1);
        ((PaintSystemHost*)SP::GetPlayerEmpire())->m_c31a00(-price);
        Msg m(0xf46092d2, sort);
        ((MsgServer*)SP::MessageServer())->Post(m.id, (UIMessage*)&m, 0);
    } else {
        const uint systemID = nounField(sort, 0x70);
        ((cSpaceTradeRouteManager*)((cStarManager_s00ba_6490*)SP::StarManager())->GetTradeInfo())->GetPlayerProgressOnTradeRoute(systemID, arg);
    }
    ::cStarRecordRef_s00ce_6950* const ref = (::cStarRecordRef_s00ce_6950*)((HostPlanet*)SP::GetActivePlanet())->emp;
    ((SpaceTool*)SP::GetCommManager())->FUN_00aeb720(arg, (int)ref->GetCommContext(), 0xc8fbf7d7, (int)key, 0, 0);
}
