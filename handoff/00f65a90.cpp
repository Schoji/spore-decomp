// HANDOFF h6, 0x00f65a90 cDistGrid::UpdateTypes, unfinished: 1031 bytes against 1064
// target file: src/game/SPTerrain/SPTerrainDistributeEffect.cpp (replaces the body there); flags: see the notes file h6.md
// also change: in cDistGrid `cDistGrid* UpdateTypes();` -> `void UpdateTypes();` (both callers ignore the result);
//   in cTerrainDistributeInfo_s::cTypeInfo `uint32_t mUnknown38[2];` -> `uint32_t mModCount; uint32_t mUnknown3c;`
static __forceinline int Swizzle_00f65a90(uint8_t x, uint8_t y)
{
    int t = g_swizzle[y >> 4] << 1 | g_swizzle[x >> 4];
    t = t << 7 | g_swizzle[y & 0xf];
    return t << 1 | g_swizzle[x & 0xf];
}
// @ 0x00f65a90
void cDistGrid::UpdateTypes()
{
    if (!mDistInfo)
        return;
    const int size = mDistInfo->mLevelSize;
    if (!size)
        return;
    const int block = size / 16;
    uint16_t changed = 0;
    for (int i = 0; i < 9; i++) {
        if (mTypeMods[i] != mDistInfo->mTypeInfo[i].mModCount) {
            mTypeMods[i] = mDistInfo->mTypeInfo[i].mModCount;
            changed |= 1 << i;
        }
    }
    if (block > 0) {
        for (int face = 0; face < 6; face++) {
            uint16_t* types = mDistInfo->mpTypes + face * size * size;
            cCell* const cells = mCellData + (mFaceSize * face + mLevelOffsets[4]);
            for (int y = 0; y < 16; y++) {
                uint16_t* line = types + y * block * size;
                for (int x = 0; x < 16; x++) {
                    cCell& cell = cells[Swizzle_00f65a90(x, y)];
                    cell.mTypeMask = 0;
                    uint16_t* row = line + x * block;
                    for (int j = 0; j < block; j++) {
                        for (int i = 0; i < block; i++) {
                            uint16_t& type = row[i];
                            cell.mTypeMask |= type;
                            type &= 0x7fff;
                        }
                        row += size;
                    }
                    if (cell.mTypeMask & changed)
                        cell.mTypeMask |= 0x8000;
                }
            }
            UpdateTypesUp(3, face, 0, 0, 16, 16);
        }
    } else {
        const int scale = 16 / size;
        for (int face = 0; face < 6; face++) {
            uint16_t* types = mDistInfo->mpTypes + face * size * size;
            cCell* const cells = mCellData + (mFaceSize * face + mLevelOffsets[4]);
            for (int y = 0; y < size; y++) {
                for (int x = 0; x < size; x++) {
                    uint16_t& type = types[y * size + x];
                    for (int j = 0; j < scale; j++) {
                        for (int i = 0; i < scale; i++) {
                            cCell& cell = cells[Swizzle_00f65a90(x * scale + i, y * scale + j)];
                            cell.mTypeMask = type;
                            if (cell.mTypeMask & changed)
                                cell.mTypeMask |= 0x8000;
                        }
                    }
                    type &= 0x7fff;
                }
            }
            UpdateTypesUp(3, face, 0, 0, 16, 16);
        }
    }
    mTypeMapModCount = mDistInfo->mModCount;
}
