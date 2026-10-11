// SPDX-License-Identifier: GPL-3.0-or-later
#include "assets/RasterData.hpp"
#include <openssl/evp.h>
#include <iomanip>
#include <sstream>
namespace ra2 {
RasterData readRasterData(const Data& data) {
    unsigned char digest[EVP_MAX_MD_SIZE];unsigned int size=0;
    if(!EVP_Digest(data.ptr(),data.size,digest,&size,EVP_sha256(),nullptr))throw std::runtime_error("Cannot fingerprint raster data");
    std::ostringstream hash;for(unsigned i=0;i<size;++i)hash<<std::hex<<std::setw(2)<<std::setfill('0')<<unsigned(digest[i]);
    if(data.size!=41312||hash.str()!="f357f3b4d7b048b7f65d7a43f4f96a41e6c21b5974bb1340d7fd98e92abcd8a3")
        throw std::runtime_error("Invalid raster data; run tools/prepare_raster_data.py");
    RasterData result;std::size_t p=40;
    for(auto& row:result.traversal)for(auto& v:row){v=data.i32(p);p+=4;}
    for(auto& v:result.sine){v=data.f32(p);p+=4;}
    result.sineScale=data.f32(p);result.cosineScale=data.f32(p+4);p+=8;
    auto number=[&](std::size_t at){return std::bit_cast<double>(std::uint64_t(data.u32(at))|(std::uint64_t(data.u32(at+4))<<32));};
    result.headingStep=number(p);result.degrees=number(p+8);return result;
}
}
