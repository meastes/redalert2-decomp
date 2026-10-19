// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include "render/SurfaceFill.hpp"
namespace ra2 {
// Borrowed ordinary BSurface fields. The allocation and geometry association
// are supplied; width can be the very same field used by refresh/marks.
struct SurfacePixelView {
    const std::int32_t& width4;
    std::int32_t& lockC;
    const std::int32_t& bytes10;
    const std::uint32_t& bufferOffset14;
    std::span<std::uint8_t> storage;
    std::span<std::uint16_t> words;
    bool allocationPresent=true;
};
inline SurfacePixelView surfacePixelView(FillSurface& s){
    return {s.width,s.lockLevel,s.bytesPerPixel,s.bufferOffset,s.storage,s.words,true};
}
using PixelLockTrace=std::function<void(std::int32_t)>;
// Complete774220 on ordinary411370/4113B0/4113C0/4112F0 stock children.
// width7C may compose the actual refresh getter on the same stable receiver.
// Trace callbacks are observers, not gameplay queries or mutations.
inline bool setSurfacePixel(SurfacePixelView s,std::int32_t x,std::int32_t y,
        std::uint32_t color,const FillStoreTrace& trace={},
        const std::function<std::int32_t()>& width7C={},const PixelLockTrace& locks={}){
    if(!s.storage.empty()&&!s.words.empty())throw std::invalid_argument("Ambiguous pixel backing");
    s.lockC=fillAdd(s.lockC,1);if(locks)locks(s.lockC);
    const auto savedBuffer=s.bufferOffset14;
    const auto xBytes=std::uint32_t(s.bytes10)*std::uint32_t(x);
    const auto width=width7C?width7C():s.width4;
    const auto pitch=std::uint32_t(width)*std::uint32_t(s.bytes10);
    const auto at=savedBuffer+xBytes+pitch*std::uint32_t(y);
    if(!s.allocationPresent){
        if(at==0)return false; // Original null return skips bpp/store/unlock.
        throw std::invalid_argument("Pixel null-base nonzero address unsupported");
    }
    const auto n=s.bytes10==2?2u:1u;
    const auto count=s.words.empty()?std::uint64_t(s.storage.size()):std::uint64_t(s.words.size())*2;
    if(std::uint64_t(at)+n>count)throw std::invalid_argument("Pixel outside backing");
    const auto value=color&(n==2?65535u:255u);
    for(unsigned i=0;i<n;++i){
        const auto byte=std::uint8_t(value>>(8*i));const auto p=at+i;
        if(s.words.empty())s.storage[p]=byte;
        else {const auto shift=(p&1)*8;auto& word=s.words[p/2];word=std::uint16_t((word&~(255u<<shift))|(std::uint32_t(byte)<<shift));}
    }
    if(trace)trace(at,n,value);
    s.lockC=fillSub(s.lockC,1);if(locks)locks(s.lockC);
    return true;
}
}
