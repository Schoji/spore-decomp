// HANDOFF h6, 0x00f455e0 Scenario9::f455e0, unfinished: 896 bytes against 912
// target file: src/game/SPTerrain/_at_00f40000.cpp (replaces the body there); flags: /O2 /MD /Gy /TP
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
struct ElemVector { Elem* mpBegin; Elem* mpEnd; };
struct SlotRange {
    Slot* first; Slot* second;
    SlotRange(Slot* a, Slot* b) : first(a), second(b) {}
};
static __forceinline SlotRange EqualRange(const SlotVec& slots, const int& id)
{
    Slot* const it = FUN_00ed29b0(slots.b, slots.e, (int*)&id, slots.mFlag);
    if (it == slots.e || id < it->mId) return SlotRange(it, it);
    return SlotRange(it, it + 1);
}
static __forceinline Slot* FindSlot(const SlotVec& slots, const int& id)
{
    const SlotRange range(EqualRange(slots, id));
    if (range.first != range.second) return range.first;
    return slots.e;
}
struct NounHashIterator {
    HashNode* mpNode; HashNode** mpBucket;
    NounHashIterator(HashNode* node, HashNode** bucket) : mpNode(node), mpBucket(bucket) {}
    explicit NounHashIterator(HashNode** bucket) : mpNode(*bucket), mpBucket(bucket) {}
};
struct NounTable {
    int m_00; HashNode** mpBuckets; uint32_t mBucketCount;
    NounHashIterator end() const { return NounHashIterator(mpBuckets + mBucketCount); }
    static HashNode* FindNode(HashNode* node, const uint32_t& key)
    {
        for (; node; node = node->next)
            if (key == node->key) return node;
        return 0;
    }
    NounHashIterator find(const uint32_t& key) const
    {
        const uint32_t n = key % mBucketCount;
        HashNode* const node = FindNode(mpBuckets[n], key);
        return node ? NounHashIterator(node, mpBuckets + n) : NounHashIterator(mpBuckets + mBucketCount);
    }
};
struct NounList : Vec3W {
    uint32_t mAlloc[2];
    NounList() { p = 0; b = 0; c = 0; }
    ~NounList() { FUN_00eef4b0(this); if (p && p[-1] != 0) operator delete[](p); }
};
static __forceinline uint32_t FindNoun(Scenario9* self, const int* item)
{
    if ((const uint32_t*)item == self->mpAvatarId) return (uint32_t)((SP::cGameNounManager*)SP::NounManager())->GetAvatar();
    uint32_t result = 0;
    const NounHashIterator it(((const NounTable*)&self->mTabB)->find(((const PoolNode*)(item - 1))->mKey));
    if (self->mBuckets[self->mBucketCount] != it.mpNode) result = it.mpNode->val;
    return result;
}
static __forceinline void DestroyElems(Elem* first, Elem* last) { for (; first < last; ++first) ((Huge*)first)->Destroy(); }
static __forceinline void DestroySlot(Slot* slot)
{
    ((S2790*)slot->sub2790)->FUN_00f280f0();
    DestroyElems(slot->mVecBegin, slot->mVecEnd);
    if (slot->mVecBegin && ((int*)slot->mVecBegin)[-1] != 0) operator delete[](slot->mVecBegin);
}
static __forceinline void EraseSlot(SlotVec& slots, Slot* position)
{
    Slot* const next = position + 1;
    if (next < slots.e) FUN_00dff2f0(next, slots.e, position);
    --slots.e;
    DestroySlot(slots.e);
}
// @ 0x00f455e0
void Scenario9::f455e0(int id)
{
    Slot* const found = FindSlot(mpManager->slots, id);
    if (mpManager->slots.e == found) return;
    FUN_00f3bc20(id);
    for (Slot* slot = mpManager->slots.b, * const last = mpManager->slots.e; slot != last; ++slot) {
        ElemVector& acts = *(ElemVector*)&slot->mVecBegin;
        for (uint32_t i = 0, n = acts.mpEnd - acts.mpBegin; i < n; ++i) {
            Elem& act = acts.mpBegin[i];
            if (act.f4bc == id) act.f4bc = -1;
            if (act.f4c0 == id) act.f4c0 = -1;
            if (act.f4c4 == id) act.f4c4 = -1;
        }
    }
    ns_f43a10::ItemIterator it((ns_f43a10::WorldItem*)PoolStart(mpManager));
    while ((ns_f43a10::WorldItem*)mpManager->pool.mEnd != it.m_current) {
        const ns_f43a10::ItemIterator previous(it);
        it.Next();
        int* const item = (int*)&previous.m_current->mField04;
        if (*item == id) {
            NounList nouns;
            FUN_00eef570(FindNoun(this, item), &nouns);
            const int itemId = *item;
            FUN_00f3fd90((uint32_t*)item);
            if (itemId == -2)
                *(ns_f447f0::V3u*)&mpManager->f150 = ns_f447f0::g16c87f8;
            else
                mpManager->pool.FUN_00f410f0(((ns_f40d00::NounItem*)item)->m_index);
            GetServer()->Post(0x7311ff7, itemId, 0);
            f_00eec940((int**)&nouns, 0);
        }
    }
    ns_f43a10::ActionRec* const record = (ns_f43a10::ActionRec*)&found->pad04[4];
    switch (record->mMode24) {
    case 0:
    case 1:
        ((Big*)SP::GonzagoPhysics())->M_b52020(record);
        break;
    case 2:
        ((Big*)SP::GonzagoPhysics())->M_b52020(&record->mSub28);
        break;
    }
    if (record->mMode48 == 2) ((Big*)SP::GonzagoPhysics())->M_b52020(&record->mSub50);
    EraseSlot(mpManager->slots, found);
    FUN_00f414b0();
    ::g15ad328.FUN_00efc6c0(id);
    FUN_00f427c0();
}
