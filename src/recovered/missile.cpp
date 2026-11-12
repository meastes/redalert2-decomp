// missile.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/missile.json carries the addresses and the rows that
// stay in their own files.


#define RA2_DIR_MISSILE_ANGLES
#include "shared/shape_file.hpp"
#include "shared/unknown_geometry.hpp"
#define RA2_DIR_MISSILE_MEMBERS
#include "shared/dir_type.hpp"
#include "shared/crt_memory.hpp"
#define RA2_BULLET_MISSILE_VELOCITY
#define RA2_BULLET_MISSILE_SET_PITCH_SOURCE
#include "shared/bullet_velocity.hpp"


// Header-static dynamic initializers of the unit at 0x00593680: the shape_file.hpp empty rect and the
// shared/unknown_geometry.hpp constants (0x00593680-0x00593861); the other
// drafts of this plan are emitted by these includes.


// Dynamic initializer (0x005936A0, _$E) of diagonal from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x005936D0, _$E) of b from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x005936F0, _$E) of c from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x00593710, _$E) of angle45 from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x00593730, _$E) of angle60 from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x00593750, _$E) of angle90 from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x00593770, _$E) of g from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x005937B0, _$E) of h from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x005937E0, _$E) of i from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x00593810, _$E) of j from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x00593840, _$E) of k from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


// Dynamic initializer (0x00593850, _$E) of l from the header(s) included
// by HeaderStatics_empty_rect_init_00593680.cpp; no source of its own.


DirType DirType::operator+(DirType const &other) const
{
    return DirType(Facing + other.Facing);
}


DirType DirType::operator-(DirType const &other) const
{
    return DirType(Facing - other.Facing);
}


DirType DirType::operator/(int divisor) const
{
    return DirType(Facing / divisor);
}


#pragma intrinsic(abs)

bool DirType::Is_Complete_Turn(DirType const &towards, DirType const &by)
{
    DirType difference(*this - towards);
    if (abs(by.Facing) >= abs(difference.Facing)) {
        return true;
    }
    return false;
}


#pragma intrinsic(abs)

bool DirType::Turn(DirType const &towards, DirType const &by)
{
    if (Is_Complete_Turn(towards, by)) {
        Facing = towards.Facing;
        return true;
    }
    DirType difference(towards - *this);
    if (difference.Facing < 0) {
        *this -= by;
    } else {
        *this += by;
    }
    return false;
}


void TVelocity3D<double>::Set_Pitch(DirType const &pitch)
{
    double current_pitch = Get_Pitch().As_Radian();
    double speed = Speed();
    if (current_pitch != 0) {
        X /= Fast_Cos(current_pitch);
        Y /= Fast_Cos(current_pitch);
    }
    X *= Fast_Cos(pitch.As_Radian());
    Y *= Fast_Cos(pitch.As_Radian());
    Z = speed * Fast_Sin(pitch.As_Radian());
}
