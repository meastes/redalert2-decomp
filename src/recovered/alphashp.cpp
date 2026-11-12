// alphashp.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/alphashp.json carries the addresses and the rows that
// stay in their own files.


// Header-static dynamic initializers of the unit at 0x0041E970 and the
// unit's AlphaShapeClass list; the other drafts of this plan are emitted by this file.
#include "shared/shape_file.hpp"
#include "shared/unknown_geometry.hpp"
#ifndef VECTOR_IMPLEMENT_ALL
#define VECTOR_IMPLEMENT_ALL
#endif
#include "shared/vector_class.hpp"

class AlphaShapeClass;

// The unit's list of AlphaShapeClass objects (0x0083C648; name is a hypothesis).
DynamicVectorClass<AlphaShapeClass *> unknown_AlphaShapeClass_list_0083c648;


// Dynamic initializer (0x0041E990, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041E9C0, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041E9E0, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EA00, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EA20, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EA40, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EA60, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EAA0, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EAD0, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EB00, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EB30, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EB40, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EB60, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// Dynamic initializer (0x0041EBA0, _$E) emitted by HeaderStatics_empty_rect_init_0041e970.cpp; no source of its own.


// AlphaShapeClass::AlphaShapeClass(ObjectClass *object, int x, int y) (0x0041EBE0)
// The owner type's alpha image placed at x, y; joins both lists.
#include "shared/alpha_shape.hpp"
#include "shared/object.hpp"
#include "shared/object_type.hpp"
#include "shared/object_lists.hpp"

AlphaShapeClass::AlphaShapeClass(ObjectClass *object, int x, int y) :
    Owner(object),
    Image(0),
    unknown_3c(false)
{
    ShapeFileStruct *image = (ShapeFileStruct *)object->Class_Of()->unknown_ac;
    Image = image;
    Bounds = Rect(x, y, image->Get_Width(), image->Get_Height());
    unknown_AlphaShapeClass_list_0083c648.Add(this);
    unknown_AbstractClass_list_00ac0d60.Add(this);
    if (!unknown_alpha_table_ready_84c684) {
        Init_Alpha_Table();
    }
}


// AlphaShapeClass::AlphaShapeClass() (0x0041ED70)
// An empty shape for the loader; joins both lists.

AlphaShapeClass::AlphaShapeClass() :
    Owner(0),
    Bounds(0, 0, 0, 0),
    Image(0),
    unknown_3c(false)
{
    unknown_AlphaShapeClass_list_0083c648.Add(this);
    unknown_AbstractClass_list_00ac0d60.Add(this);
    if (!unknown_alpha_table_ready_84c684) {
        Init_Alpha_Table();
    }
}


// AlphaShapeClass::AlphaShapeClass(NoInitClass const &noinit) (0x0041EED0)

AlphaShapeClass::AlphaShapeClass(NoInitClass const &noinit) :
    AbstractClass(noinit)
{
}


// AlphaShapeClass::~AlphaShapeClass() (0x0041EF00)
// Leaves both lists.

AlphaShapeClass::~AlphaShapeClass()
{
    unknown_AlphaShapeClass_list_0083c648.Delete(this);
    unknown_AbstractClass_list_00ac0d60.Delete(this);
}


// HRESULT AlphaShapeClass::GetClassID(GUID *clsid) (0x0041EFC0, slot 3)

HRESULT __stdcall AlphaShapeClass::GetClassID(GUID *clsid)
{
    if (!clsid) {
        return E_POINTER;
    }
    *clsid = CLSID_AlphaShapeClass;
    return S_OK;
}


// int AlphaShapeClass::Kind_Of() const (0x0041F000, slot 11)

int AlphaShapeClass::Kind_Of() const
{
    return 0x3E;
}


// int AlphaShapeClass::Size_Of() const (0x0041F010, slot 12)

int AlphaShapeClass::Size_Of() const
{
    return sizeof(AlphaShapeClass);
}


// void AlphaShapeClass::Compute_CRC(WWCRCEngine &crc) const (0x0041F020, slot 13)

void AlphaShapeClass::Compute_CRC(WWCRCEngine &crc) const
{
    AbstractClass::Compute_CRC(crc);
    crc((long)Bounds.X);
    crc((long)Bounds.Y);
    crc((long)Bounds.Width);
    crc((long)Bounds.Height);
}


// HRESULT AlphaShapeClass::Load(IStream *stream) (0x0041F060, slot 5)
// The image is reloaded from the owner when drawn.

HRESULT __stdcall AlphaShapeClass::Load(IStream *stream)
{
    HRESULT result = AbstractClass::Load(stream);
    if (SUCCEEDED(result)) {
        new (this) AlphaShapeClass(NoInitClass());
        Swizzle_Pointer(Owner);
        Image = 0;
    }
    return result;
}


// HRESULT AlphaShapeClass::Save(IStream *stream, BOOL clear_dirty) (0x0041F0C0, slot 6)

HRESULT __stdcall AlphaShapeClass::Save(IStream *stream, BOOL clear_dirty)
{
    HRESULT result = AbstractClass::Save(stream, clear_dirty);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}


// void AlphaShapeClass::Detach(AbstractClass *target, bool all) (0x0041F0F0, slot 10)

void AlphaShapeClass::Detach(AbstractClass *target, bool all)
{
    if (target == (AbstractClass *)Owner) {
        unknown_3c = true;
    }
}


// void AlphaShapeClass::Update_All() (0x0041F110)
// Builds the alpha table once and deletes the shapes whose owner went away.

void AlphaShapeClass::Update_All()
{
    if (!unknown_alpha_table_ready_84c684) {
        Init_Alpha_Table();
    }
    for (int i = unknown_AlphaShapeClass_list_0083c648.Count() - 1; i >= 0; i--) {
        if (unknown_AlphaShapeClass_list_0083c648[i]->unknown_3c) {
            delete unknown_AlphaShapeClass_list_0083c648[i];
        }
    }
}


// void AlphaShapeClass::Init_Alpha_Table() (0x0041F950)
// Each entry is the product of its two index bytes over 127, clamped to a byte.

#define ALPHA_MIN(a, b) ((a) < (b) ? (a) : (b))
#define ALPHA_MAX(a, b) ((a) > (b) ? (a) : (b))

void AlphaShapeClass::Init_Alpha_Table()
{
    unknown_alpha_table_ready_84c684 = true;
    for (int i = 0; i < 256 * 256; i++) {
        int low = i % 256;
        int high = i / 256;
        int value = ALPHA_MAX(0, ALPHA_MIN(255, low * high / 127));
        unknown_alpha_table_83c670[i] = value;
    }
}


// void *AlphaShapeClass::`scalar deleting destructor'(unsigned int flags) (0x0041F9C0)
// Compiler-generated with the vtable (the destructor inlined). No source of its own.


extern "C" unsigned char vtable_41fd50[]; extern "C" void __cdecl release_buffer_41fd50(void*); extern "C" void __cdecl release_object_41fd50(void*);
class Leaf_41fd50 { public: void* get(unsigned int flags); };
void* Leaf_41fd50::get(unsigned int flags) { unsigned int pointer = *(unsigned int*)((char*)this + 4); *(unsigned int*)this=(unsigned int)vtable_41fd50; if(pointer && *(unsigned char*)((char*)this + 13)){ release_buffer_41fd50((void*)pointer); *(unsigned int*)((char*)this + 4)=0; } *(unsigned char*)((char*)this + 13)=0; *(unsigned int*)((char*)this + 8)=0; if(flags & 1) release_object_41fd50(this); return this; }


extern "C" unsigned char vtable_41fda0[]; extern "C" void __cdecl release_buffer_41fda0(void*); extern "C" void __cdecl release_object_41fda0(void*);
class Leaf_41fda0 { public: void* get(unsigned int flags); };
void* Leaf_41fda0::get(unsigned int flags) { unsigned int pointer = *(unsigned int*)((char*)this + 4); *(unsigned int*)this=(unsigned int)vtable_41fda0; if(pointer && *(unsigned char*)((char*)this + 13)){ release_buffer_41fda0((void*)pointer); *(unsigned int*)((char*)this + 4)=0; } *(unsigned char*)((char*)this + 13)=0; *(unsigned int*)((char*)this + 8)=0; if(flags & 1) release_object_41fda0(this); return this; }
