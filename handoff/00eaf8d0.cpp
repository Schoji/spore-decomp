// 0x00eaf8d0 PlayerMusic::MoveNote -- STARTED, best version by similarity: 1079 bytes (retail 1051)
// target file: src/game/SPGonzago/SPAudioPlayerCityMusic.cpp; flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast
// This is a STANDALONE draft that compiles by itself (small local types instead of the file's). The same logic written with the
// types of the target file is 00eaf8d0.patch (1083 bytes); the body now in src/game is the original one and its logic is wrong.
#include <string.h>
#include <new>
typedef unsigned int u32; typedef unsigned int uint32_t;
namespace SP { namespace Audio { struct SoundVector { unsigned int* mBegin; unsigned int* mEnd; unsigned int* mCap; void VectorInsert(unsigned int* pos, const unsigned int* value); }; }}
struct StarRecordVector { float* mpBegin; void DoInsertValueEnd(float* pos, const float* pValue); };
extern "C" void* GetSystemAT();
struct SysAT { virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c(); virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c(); virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2c(); virtual void s30(); virtual void s34();
 virtual void Slot38(u32); virtual void Slot3c(u32, float); virtual void Slot40(u32, u32); virtual void s44(); virtual void s48(); virtual void s4c(); virtual void s50(); virtual void s54(); virtual void Slot58(); };
template <class T> static __forceinline const T& Larger_(const T& a, const T& b) { return a < b ? b : a; }
template <class T> static __forceinline const T& Smaller_(const T& a, const T& b) { return b < a ? b : a; }
template <class T> static __forceinline void CopyV(const T* first, const T* last, T* out) { memcpy(out, first, (u32)((const char*)last - (const char*)first)); }

template <class T> struct NV {
    T* mpBegin; T* mpEnd; T* mpCapacity;
    __forceinline u32 size() const { return (u32)(mpEnd - mpBegin); }
    __forceinline T& operator[](u32 i) { return mpBegin[i]; }
    __forceinline void erase(T* const position)
    {
        T* const next = position + 1; if (next < mpEnd) memcpy(position, next, (u32)((char*)mpEnd - (char*)next));
        --mpEnd;
        
    }
    static __forceinline T* CopyN(const T* first, const T* last, T* out) { return (T*)memcpy(out, first, (u32)((const char*)last - (const char*)first)) + (last - first); }
    __forceinline void insert(T*  position, const T& value)
    {
        
        if (position == mpEnd && mpEnd != mpCapacity)
            { T* p = mpEnd; mpEnd = p + 1; if (p != 0) *p = value; }
        else
            Grow(position, value);
        
    }
    void Grow(T* position, const T& value);
};
template <> __forceinline void NV<uint32_t>::Grow(uint32_t* position, const uint32_t& value) { ((SP::Audio::SoundVector*)this)->VectorInsert(position, &value); }
template <> __forceinline void NV<float>::Grow(float* position, const float& value) { ((StarRecordVector*)this)->DoInsertValueEnd(position, &value); }
static __forceinline void Send(uint32_t name, float value)
{
    if (SysAT* const audio = (SysAT*)GetSystemAT()) {
        audio->Slot38(0x3cdd1a9);
        audio->Slot40(0x34753a7, name);
        audio->Slot3c(0x34753aa, value);
        audio->Slot58();
    }
}
struct PM {
    char pad000[0x68]; u32 m68; char pad6c[0x94 - 0x6c]; u32* mSuggestions[7]; char padb0[0x128 - 0xb0];
    NV<uint32_t> mStates; char pad134[8]; NV<uint32_t> mSteps; char pad148[0x1cc - 0x148]; NV<uint32_t> mPitches; char pad1d8[8]; NV<float> mDurations;
    __forceinline int State(const u32 note) 
    {
        if (mSteps.mpBegin[note] == (u32)-1) return 2; if (note == 0) return 0; return mSuggestions[mSteps.mpBegin[note - 1]][mSteps.mpBegin[note]] == 0;
    }
    __forceinline void UpdateState(u32 note) { mStates.mpBegin[note] = State(note); }
    void MoveNote(u32 from, u32 to);
};
void PM::MoveNote(u32 from, u32 to_)
{
    u32 to = to_;
    
    u32 pitch = mPitches.mpBegin[from];
    const u32 degree = mSteps[from];
    float duration = mDurations.mpBegin[from];
    u32 state = mStates.mpBegin[from];

    mPitches.erase(mPitches.mpBegin + from);
    mSteps.erase(mSteps.mpBegin + from);
    mDurations.erase(mDurations.mpBegin + from);
    mStates.erase(mStates.mpBegin + from);
    mPitches.insert(mPitches.mpBegin + to, pitch);
    mSteps.insert(mSteps.mpBegin + to, degree);
    mDurations.insert(mDurations.mpBegin + to, duration);
    mStates.insert(mStates.mpBegin + to, state);
    
    u32 note = Smaller_(from, to); const u32 last = Larger_(from, to); for (; note <= last; ++note)
    {
        Send(0xe7b72656, (float)note);
        Send(0xfe31e5d9, (float)mPitches.mpBegin[note]);
        Send(0xc309bcc9, mDurations.mpBegin[note]);
    }
    mStates.mpBegin[to] = State(to);
    if (to + 1 < mStates.size())
        mStates.mpBegin[to + 1] = State(to + 1);
    if (from < to)
        --from;
    if (from + 1 < mStates.size())
        mStates.mpBegin[from + 1] = State(from + 1);
}

