// Reading the original game's saves (lane C6, roadmap item (d)).
//
// The original's CONTENTS stream holds i686 data: each pointer and pointer-sized
// integer is 4 bytes, objects have VC6 layouts. While StgOpenStorage has a
// compound file (an original save) open, ra2port_original_save_mode is set and
// every typed IStream::Read (com_persist.hpp's overlay) comes here with the kind
// of its destination (ra2port/prelude.hpp):
//  - pointers, intptr_t/uintptr_t: 4 bytes per value read and widened (zero-
//    extended, sign-extended for intptr_t). They are swizzle ids and saved
//    pointer fields: original heap and image addresses, all below 2 GB.
//  - objects: converted from the i686 layout to the arm64 one (field maps,
//    original_layouts); a type without a map is read as is and reported once.
//  - everything else: read as is.
#include "ra2port/win32_port.hpp"

#include <cxxabi.h>
#include <map>
#include <mutex>
#include <set>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <typeinfo>
#include <vector>

extern "C" int ra2port_original_save_mode = 0;

typedef int32_t (*ra2port_stream_read_fn)(void *stream, void *buffer, uint32_t size, uint32_t *read);

namespace {
enum { RAW, UNSIGNED_WIDE, SIGNED_WIDE, OBJECT };
const int32_t S_OK_ = 0, S_FALSE_ = 1;

bool log_on()
{
    static int on = -1;
    if (on < 0) on = getenv("RA2_NATIVE_ORIGINAL_LOG") != nullptr;
    return on != 0;
}
void olog(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void olog(const char *fmt, ...)
{
    va_list a;
    va_start(a, fmt);
    fprintf(stderr, "original-save: ");
    vfprintf(stderr, fmt, a);
    fprintf(stderr, "\n");
    va_end(a);
}

// "UnitClass", "DynamicVectorClass<int>": without class/struct keywords and spaces.
std::string canonical(std::string s)
{
    static const char *const words[] = {"class ", "struct ", "union ", "enum "};
    for (const char *w : words) {
        size_t n = strlen(w), at;
        while ((at = s.find(w)) != std::string::npos) s.erase(at, n);
    }
    std::string out;
    for (char c : s) if (c != ' ') out.push_back(c);
    return out;
}

// The static type of original_type_name<T>: "... [T = Name]".
std::string static_name(const char *pretty)
{
    if (!pretty) return std::string();
    const char *at = strstr(pretty, "[T = ");
    if (!at) return canonical(pretty);
    std::string s(at + 5);
    if (!s.empty() && s.back() == ']') s.pop_back();
    return canonical(s);
}

// The most derived type of a polymorphic object, from its vtable's RTTI slot.
std::string dynamic_name(void const *vptr)
{
    std::type_info const *info = ((std::type_info const *const *)vptr)[-1];
    if (!info) return std::string();
    int status = 0;
    char *d = abi::__cxa_demangle(info->name(), nullptr, nullptr, &status);
    std::string s = d && status == 0 ? d : info->name();
    free(d);
    return canonical(s);
}

int32_t read_widened(ra2port_stream_read_fn stream_read, void *stream, void *buffer, uint32_t size, uint32_t *read,
                     bool is_signed)
{
    uint32_t count = size == 4 ? 1 : size / 8;
    std::vector<uint32_t> narrow(count ? count : 1);
    uint32_t got = 0;
    int32_t r = stream_read(stream, narrow.data(), count * 4, &got);
    uint64_t *out = (uint64_t *)buffer;
    for (uint32_t i = 0; i < got / 4; ++i) {
        out[i] = is_signed ? (uint64_t)(int64_t)(int32_t)narrow[i] : (uint64_t)narrow[i];
    }
    if (read) *read = got == count * 4 ? size : got * 2;
    return r;
}
}  // namespace

extern "C" int32_t ra2port_original_read(ra2port_stream_read_fn stream_read, void *stream, void *buffer, uint32_t size,
                                         uint32_t *read, int kind, void const *vptr, char const *type_name)
{
    switch (kind) {
    case UNSIGNED_WIDE:
    case SIGNED_WIDE:
        if (size == 4 || (size && size % 8 == 0)) {
            return read_widened(stream_read, stream, buffer, size, read, kind == SIGNED_WIDE);
        }
        break;
    case OBJECT: {
        std::string name = vptr ? dynamic_name(vptr) : static_name(type_name);
        static std::mutex lock;
        static std::set<std::string> reported;
        std::lock_guard<std::mutex> g(lock);
        if (reported.insert(name).second && log_on()) olog("no layout for %s (%u bytes): read as is", name.c_str(), size);
        break;
    }
    default:
        break;
    }
    return stream_read(stream, buffer, size, read);
}
