// SPDX-License-Identifier: GPL-3.0-or-later
#include "assets/MovementData.hpp"
#include <openssl/evp.h>
#include <bit>
#include <iomanip>
#include <sstream>

namespace ra2 {
std::shared_ptr<const DriveData> readDriveData(const Data& exe) {
    unsigned char digest[EVP_MAX_MD_SIZE];unsigned int count=0;
    if(!EVP_Digest(exe.ptr(),exe.size,digest,&count,EVP_sha256(),nullptr))
        throw std::runtime_error("Cannot fingerprint original drive data");
    std::ostringstream hash;
    for(unsigned i=0;i<count;++i) hash<<std::hex<<std::setw(2)<<std::setfill('0')<<unsigned(digest[i]);
    if(hash.str()!="135a57a026aebd62d80ed71a896ad9b5ab56ada781cdf80be99727849db64743")
        throw std::runtime_error("Unsupported GAME.EXE hash: drive tables require the verified base RA2 Allied-disc build");
    const auto pe=exe.u32(0x3c);
    const auto sections=exe.u16(pe+6),optional=exe.u16(pe+20);
    if(exe.u32(pe)!=0x4550||exe.u16(pe+4)!=0x14c||exe.u32(pe+52)!=0x400000)
        throw std::runtime_error("Unexpected PE layout");
    auto at=[&](std::uint32_t va,std::size_t bytes) {
        const auto rva=va-0x400000;
        for(unsigned i=0;i<sections;++i) {
            const auto p=pe+24+optional+40*i;
            const auto start=exe.u32(p+12),rawSize=exe.u32(p+16),offset=exe.u32(p+20);
            if(rva>=start && rva-start<=rawSize && bytes<=rawSize-(rva-start))
                return exe.slice(offset+rva-start,bytes);
        }
        throw std::runtime_error("Drive table outside PE section");
    };
    auto data=std::make_shared<DriveData>();
    for(int d=0;d<8;++d) {
        const auto entry=at(0x78b188+12*(d*9),12);
        data->directions[d]={entry.u8(0),entry.i32(8)};
        if((entry.u8(0)!=1&&entry.u8(0)!=2)||(entry.i32(8)&~7))
            throw std::runtime_error("Unexpected straight drive descriptor");
    }
    for(int t=0;t<2;++t) {
        const auto address=at(0x78b0a8+16*(t+1),16).u32(0);
        for(unsigned i=0;i<128;++i) {
            const auto entry=at(address+12*i,12);
            const TrackPoint point{entry.i32(0),entry.i32(4),entry.i32(8)};
            data->tracks[t].points.push_back(point);
            if(i>0&&point.x==0&&point.y==0) break;
            if(i==127) throw std::runtime_error("Unterminated original drive track");
        }
    }
    const auto stop=at(0x789a50,8);
    data->stopScale=std::bit_cast<double>(std::uint64_t(stop.u32(0))|(std::uint64_t(stop.u32(4))<<32));
    return data;
}
}
