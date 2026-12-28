// 0x00d11f80 cCommunityEditor_s00d1_1730::UpdateBuildingLinkEffects -- NOT a match yet (see b5.md)
// Target file: src/game/SPGonzago/SPCommunityEditor.cpp   Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast
// Four pieces, each goes to the place named above it; nothing else in the file or in a header changes.

// ==== PIECE 1: directly before `struct LinkMapNode {`
namespace eastl { struct rbtree_node_base; void RBTreeErase(rbtree_node_base* pNode, rbtree_node_base* pNodeAnchor); }   // 0x00921880

// ==== PIECE 2: directly before `struct LinkMap {`
static __forceinline void DestroyLinkEffect(tBuildingLinkEffect* effect)
{
    if (IVisualEffect* icon = effect->mIconEffect.p)
        icon->Release();
    if (IVisualEffect* link = effect->mLinkEffect.p)
        link->Release();
}

// ==== PIECE 3: last member of `struct LinkMap`, after Begin()
    __forceinline LinkMapNode* Erase(LinkMapNode* node)                     // eastl's erase of one element, returns the next
    {
        LinkMapNode* const erased = node;
        --mCount;
        node = (LinkMapNode*)::RBTreeIncrement((RBNode*)node);
        eastl::RBTreeErase((eastl::rbtree_node_base*)erased, (eastl::rbtree_node_base*)&mpAnchorParent);
        DestroyLinkEffect(&erased->value);
        operator delete[](erased);
        return node;
    }

// ==== PIECE 4: replaces the old function, from its `// @ 0x00d11f80` marker to its closing brace
// The parts of the community, its slots and its buildings the link effects use.
struct LinkNoun {
    virtual void s00(); virtual void s04(); virtual void s08();
    virtual void* Cast(uint32_t nID);                               // +0x0c
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c(); virtual void s20(); virtual void s24();
    virtual void s28(); virtual void s2c(); virtual void s30(); virtual void s34();
    virtual uint32_t GetNounID();                                   // +0x38
    virtual void s3c(); virtual void s40(); virtual void s44(); virtual void s48(); virtual void s4c(); virtual void s50();
    virtual void s54(); virtual void s58(); virtual void s5c(); virtual void s60(); virtual void s64(); virtual void s68();
    virtual struct LinkLayout* GetLayout();                         // +0x6c
    uint8_t mPad04[0x289 - 4];
    bool    mbPlaced;                                               // +0x289
};
struct LinkLayout {
    uint8_t mPad00[0x274];
    bool    mLinked[14][14];                                        // +0x274, slot by slot
};
struct LinkSlot {
    uint8_t mPad00[0x0c];
    Vec3c   mPosition;                                              // +0x0c
    Vec3c GetPosition() { return mPosition; }
    LinkNoun* GetOccupant() { return (LinkNoun*)((cEapdMessage_s00fc_c210*)this)->GetType(); }   // 0x00fcc210
};
struct LinkCircle {
    LinkSlot* SlotAt(const uint32_t& i) { return (LinkSlot*)((IActionCircle*)this)->SlotAt(i); }
};
struct LinkRoute { uint32_t mFrom, mTo; uint8_t mPad08[0x50 - 8]; };
struct LinkRouteVector {
    LinkRoute* mpBegin;
    LinkRoute* mpEnd;
    uint32_t size() const { return (uint32_t)(mpEnd - mpBegin); }
    LinkRoute& operator[](uint32_t n) { return *(mpBegin + n); }
};
static __forceinline LinkNoun* BuildingInSlot(LinkSlot* pSlot)
{
    LinkNoun* pOccupant = pSlot->GetOccupant();
    return pOccupant ? (LinkNoun*)pOccupant->Cast(0xe9cb8ba) : 0;
}
static __forceinline int GetLinkKind(LinkNoun* pFrom, LinkNoun* pTo)
{
    if (pFrom->GetNounID() == 0x1007ae63 || pFrom->GetNounID() == 0x0ff10521) {
        if (pTo->GetNounID() == 0x0ecade42)
            return 4;
        return pTo->GetNounID() == 0x01a55e4d ? 2 : 1;
    }
    if (pFrom->GetNounID() == 0x0ecade42) {
        if (pTo->GetNounID() == 0x1007ae63 || pTo->GetNounID() == 0x0ff10521)
            return 4;
        return pTo->GetNounID() == 0x01a55e4d ? 3 : 1;
    }
    if (pTo->GetNounID() == 0x1007ae63 || pTo->GetNounID() == 0x0ff10521)
        return 2;
    return pTo->GetNounID() == 0x0ecade42 ? 3 : 1;
}
typedef void (cCommunityEditor_s00d1_1730::*RefreshLinkEffect)(LinkMap*, int, int, Vec3c, Vec3c, int);

// @ 0x00d11f80
void cCommunityEditor_s00d1_1730::UpdateBuildingLinkEffects(LinkMap* map, int nMode, void* pArg)
{
    IEditorObj* const pSelection = mpSelection;
    if (!pSelection)
        return;
    LinkNoun* const pCommunity = (LinkNoun*)pSelection->GetObject(0xee9b2232);
    if (!pCommunity)
        return;
    LinkCircle* const pCircle = (LinkCircle*)FUN_00bd7f40((void*)pCommunity);

    for (LinkMapNode* pNode = map->Begin(); pNode != map->End(); pNode = RBTreeIncrement(pNode)) {
        tBuildingLinkEffect* pLink = &pNode->value;
        if (pLink)
            pLink->mTicked = false;
    }

    if (mpPalette && mpPalette->GetCurrentCategoryIndex() == 0) {
        switch (nMode) {
        case 0: {
            LinkRouteVector& routes = *(LinkRouteVector*)((City_s00bd_8230*)pCommunity)->GetRoutes();
            int nRoutes = routes.size();
            for (int i = 0; i < nRoutes; ++i) {
                LinkRoute& route = routes[i];
                Vec3c from = pCircle->SlotAt(route.mFrom)->GetPosition();
                Vec3c to = pCircle->SlotAt(route.mTo)->GetPosition();
                LinkNoun* pFrom = BuildingInSlot(pCircle->SlotAt(route.mFrom));
                LinkNoun* pTo = BuildingInSlot(pCircle->SlotAt(route.mTo));
                if (pFrom->mbPlaced && pTo->mbPlaced)
                    (this->*(RefreshLinkEffect)&cCommunityEditor_s00d1_1730::RefreshOrCreateBuildingLinkEffect)(
                        map, route.mFrom, route.mTo, from, to, GetLinkKind(pFrom, pTo));
            }
            break;
        }
        case 1:
            if (IEditorObj* const pVehicle = mPlacementVehicle.p) {
                LinkNoun* pBuilding = (LinkNoun*)pVehicle->FindEditorObject(0xe9cb8ba);
                if (pBuilding) {
                    for (uint32_t i = 0; i < 14; ++i) {
                        for (uint32_t j = 0; j < 14; ++j) {
                            if (((cNoun_s00c3_f540*)pBuilding)->IsSpecial() && i != mCurrentSlot && j != mCurrentSlot)
                                continue;
                            const LinkLayout* const pLayout = pCommunity->GetLayout();
                            if (!pLayout->mLinked[i][j])
                                continue;
                            LinkSlot* pSlotI = pCircle->SlotAt(i);
                            LinkSlot* pSlotJ = pCircle->SlotAt(j);
                            if (pSlotI && pSlotJ) {
                                LinkNoun* pFrom = BuildingInSlot(pSlotI);
                                LinkNoun* pTo = BuildingInSlot(pSlotJ);
                                Vec3c from = pSlotI->mPosition;
                                Vec3c to = pSlotJ->mPosition;
                                if ((pFrom && pFrom->mbPlaced) || (pTo && pTo->mbPlaced)) {
                                    if ((pFrom && !pTo) || (!pFrom && pTo)) {
                                        if (pFrom == pBuilding || pTo == pBuilding)
                                            continue;
                                    }
                                    (this->*(RefreshLinkEffect)&cCommunityEditor_s00d1_1730::RefreshOrCreateBuildingLinkEffect)(
                                        map, i, j, from, to, 0);
                                }
                            }
                        }
                    }
                }
            }
            break;
        }
    }

    LinkMapNode* pNode = map->Begin();
    while (pNode != map->End()) {
        tBuildingLinkEffect* pLink = &pNode->value;
        UpdateBuildingLinkEffect((unsigned int)pArg, pLink);
        if (pLink) {
            if (!pLink->mTicked && pLink->mState != 2 && pLink->mState != 3)
                pLink->mState = 2;
            if (pLink->mState == 3) {
                if (pLink->mLinkEffect.p)
                    pLink->mLinkEffect->Stop(0);
                if (pLink->mIconEffect.p)
                    pLink->mIconEffect->Stop(0);
                pNode = map->Erase(pNode);
                continue;
            }
        }
        pNode = RBTreeIncrement(pNode);
    }
}
