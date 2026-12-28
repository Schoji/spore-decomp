// HANDOFF h6, 0x00f46020 Scenario9::f46020, unfinished: 997 bytes against 997, one instruction in another place
// target file: src/game/SPTerrain/_at_00f40000.cpp (replaces the body there); flags: /O2 /MD /Gy /EHsc /TP
// also change, in the ns_f455e0 part of that file (all three affect the unmatched neighbour 0x00f45c30 too):
//   struct Elem: `uint32_t f4bc, f4c0, f4c4` -> `int f4bc, f4c0, f4c4`
//   struct HashA { char pad00[0x20]; __declspec(noalias) uint32_t* FUN_00b474c0(Obj** pp); };
//   struct HashB { char pad00[4]; RefPtr* FUN_00b6ff20(uint32_t* key); };
//   struct Scenario9: `uint32_t* mpAvatarId; HashA mTabA; HashB mTabB;` (the char pad94[] between them goes)
//   declarations `void f46020(int mode, int ia, int ib, char c4, bool c5);` and `void f455e0(int id);`
//   FUN_00ed29b0 needs a body cl can see instead of the declaration:
//     inline __declspec(noinline) Slot* __cdecl FUN_00ed29b0(Slot* first, Slot* last, int* id, uint8_t)
//     {
//         int count = (int)(last - first);
//         while (count > 0) {
//             Slot* it = first;
//             const int half = count >> 1;
//             it += half;
//             if (it->mId < *id) { first = ++it; count -= half + 1; } else { count = half; }
//         }
//         return first;
//     }
static __forceinline bool IsHidden(const InfoBase* info) { return (info->mFlags & 0x2000) != 0x2000; }
static __forceinline IdObj* GetPart(Obj* o)
{
    if (o) {
        char* const part = (char*)o->QueryInterface(0x175cdc9);
        if (part) return (IdObj*)(part + 0x34);
    }
    return 0;
}
static __forceinline Obj* RegisterVariant(Scenario9* self, PoolNode* node, Slot* slot, int idx)
{
    ns_f40d00::NounItem* const item = (ns_f40d00::NounItem*)&node->mId;
    Obj* const o = (Obj*)ns_f40d00::FUN_00f3fa20(self, item, slot, idx);
    Obj* key = o;
    item->m_index = (int)(node - (PoolNode*)self->mpManager->pool.mBase);
    *self->mTabA.FUN_00b474c0(&key) = item->m_index;
    RefPtr* const rp = self->mTabB.FUN_00b6ff20((uint32_t*)&item->m_index);
    IRef* const old = rp->p;
    if (o != old) {
        if (o) o->AddRef();
        rp->p = o;
        if (old) old->Release();
    }
    return o;
}
static __forceinline Obj* RegisterVariantCall(Scenario9* self, PoolNode* node, Slot* slot, int idx)
{
    ns_f40d00::NounItem* const item = (ns_f40d00::NounItem*)&node->mId;
    Obj* const o = (Obj*)ns_f40d00::FUN_00f3fa20(self, item, slot, idx);
    Obj* key = o;
    item->m_index = self->mpManager->pool.IndexOf(node);
    *self->mTabA.FUN_00b474c0(&key) = item->m_index;
    self->mTabB.FUN_00b6ff20((uint32_t*)&item->m_index)->assign(o);
    return o;
}

// @ 0x00f46020
void Scenario9::f46020(int mode, int ia, int ib, char c4, bool c5)
{
    ns_f43a10::ItemIterator it((ns_f43a10::WorldItem*)PoolStart(mpManager));
    for (ns_f43a10::WorldItem* const end = (ns_f43a10::WorldItem*)mpManager->pool.mEnd; end != it.m_current; it.Next()) {
        int* const pId = (int*)&it.m_current->mField04;
        State* const state = mpManager;
        Slot* const slot = state->slots.Find(pId);
        const uint8_t b0 = slot->mElems[ib].b0;
        const uint8_t a2 = slot->mElems[ia].b2;
        const uint8_t b2 = slot->mElems[ib].b2;
        if (slot->mElems[ia].b0 != b0) {
            switch (mode) {
            case 1:
                if (!c4) {
                    InfoBase* const info = FUN_00b18e00((Obj*)FUN_00f3d780((int)pId));
                    if (info) info->m78 = b0 == 0;
                }
                break;
            case 2:
                if (b0) {
                    Obj* o;
                    if (c4) o = RegisterVariant(this, (PoolNode*)it.m_current, slot, ib);
                    else o = (Obj*)FUN_00f3d780((int)pId);
                    if (o) {
                        if (IsHidden(FUN_00b18e00(o)) ^ c5) {
                            FUN_00f3da90((char*)pId, 0);
                            FUN_00f3c610(o);
                        }
                    }
                } else if (c4) {
                    if (slot->FUN_00f25ed0())
                        FUN_00f20d80(GetPart((Obj*)FUN_00f3d780((int)pId)));
                    FUN_00f3fd90((uint32_t*)pId);
                }
                break;
            }
        } else if (mode == 2 && b0) {
            Obj* o;
            if (!slot->FUN_00f25ed0() && ((b2 && slot->FUN_00f25360()) || (a2 && !b2 && !slot->FUN_00f25360()))) {
                o = (Obj*)FUN_00f3d780((int)pId);
                bool replace = true;
                if (o) {
                    TypeA* const creature = (TypeA*)o->QueryInterface(0xd0036e08);
                    if (!o->IsX() && (!creature || !creature->b63)) replace = false;
                    else if (creature && creature->e78 == 1) replace = false;
                }
                if (replace) {
                    if (c4) o = RegisterVariantCall(this, (PoolNode*)it.m_current, slot, ib);
                    if (o) {
                        if (IsHidden(FUN_00b18e00(o)) ^ c5) {
                            FUN_00f3da90((char*)pId, 0);
                            FUN_00f3c610(o);
                        }
                    }
                }
            } else {
                o = (Obj*)FUN_00f3d780((int)pId);
                if (!c4) FUN_00f3c610(o);
            }
            if (o) {
                TypeC* const q = (TypeC*)o->QueryInterface(0xce9f6639);
                if (q) q->e68 = 0;
            }
        }
    }
}
