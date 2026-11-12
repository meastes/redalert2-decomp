// bounce.cpp: the original translation unit re-filed as one source (Route A): the accepted
// bodies of its canonical compile group in address order, under the unit's own header
// state (its switches and includes in their original order). The module map
// manifests/original_target/modules/bounce.json carries the addresses and the rows that
// stay in their own files.


#define RA2_BOUNCE_DECLARE_MEMBERS
#define RA2_VECTOR3_DECLARE_LENGTH
#define RA2_TPOINT3D_LENGTH
#define RA2_MATRIX3D_INLINE_COPY
#include "shared/shape_file.hpp"
#include "shared/unknown_geometry.hpp"
#include "shared/bounce.hpp"
#include "shared/id_source.hpp"
#include "shared/map_view.hpp"
#include "shared/cell_class.hpp"
#include "shared/building_type_class.hpp"


// Header-static dynamic initializers of the unit at 0x00436A80: the shape_file.hpp empty rect and the
// shared/unknown_geometry.hpp constants (0x00436A80-0x00436C61); the other
// drafts of this plan are emitted by these includes.


// Dynamic initializer (0x00436AA0, _$E) of diagonal from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436AD0, _$E) of b from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436AF0, _$E) of c from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436B10, _$E) of angle45 from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436B30, _$E) of angle60 from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436B50, _$E) of angle90 from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436B70, _$E) of g from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436BB0, _$E) of h from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436BE0, _$E) of i from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436C10, _$E) of j from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436C40, _$E) of k from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Dynamic initializer (0x00436C50, _$E) of l from the header(s) included
// by HeaderStatics_empty_rect_init_00436a80.cpp; no source of its own.


// Random launch velocity from the original 00436C70..00436DB4.
extern "C" double const bounce_random_scale;
extern "C" double const bounce_launch_scale;
extern "C" double const bounce_full_circle;
extern "C" double const bounce_elevation_base;
extern "C" double const bounce_elevation_scale;
inline double Bounce_Random_Double(double minimum, double maximum)
{
 return minimum+(maximum-minimum)*((double)Random_Pick(0,0x7ffffffe)*bounce_random_scale);
}
void BounceClass::Init(CoordStruct const &coord, double elasticity, double unused, double min_speed, double max_speed)
{
 Vector3 velocity;
 double speed=Bounce_Random_Double(min_speed,max_speed)*bounce_launch_scale;
 double yaw=Bounce_Random_Double(0.0,1.0)*bounce_full_circle;
 double pitch=Bounce_Random_Double(1.0,2.0)*bounce_elevation_scale;
 double cosine=unknown_cos_4ba4d0(pitch);
 velocity.X=cosine*unknown_cos_4ba4d0(yaw)*speed;
 velocity.Y=(unknown_cos_4ba4d0(pitch)*unknown_sin_4ba480(yaw)*speed);
 velocity.Z=unknown_sin_4ba480(pitch)*speed;
 Init(coord,elasticity,3.0,0.0,velocity,0.0);
}


// BounceClass (TibSun bounce.cpp, unit 0x00436A80): the bouncing motion of debris
// (AnimClass +0x108, VoxelAnimClass +0x98). void BounceClass::Init(CoordStruct const &,
// double elasticity, double gravity, double max_velocity, Vector3 const &velocity,
// double rotation) (0x00436DC0): starts the bounce with a random tumble axis.

// TibSun vector3.h's scalar division and Normalize; Length2 reads the components into
// locals (X, Z, Y: the order the stored components are reloaded), and Normalize writes
// Length out (the unit's Vector3::Length 0x00437710 is out of line).
inline Vector3 operator/(Vector3 const &a, double k)
{
    return Vector3((float)(a.X / k), (float)(a.Y / k), (float)(a.Z / k));
}

inline float Length2(Vector3 const &vec)
{
    float x = vec.X;
    float z = vec.Z;
    float y = vec.Y;
    return x * x + y * y + z * z;
}

inline Vector3 Normalize(Vector3 const &vec)
{
    float len = (float)unknown_sqrt_4ba410(Length2(vec));
    if (len != 0.0) {
        return vec / len;
    }
    return vec;
}

void BounceClass::Init(CoordStruct const &coord, double elasticity, double gravity, double max_velocity,
                       Vector3 const &velocity, double rotation)
{
    unknown_00.unknown_00 = elasticity;
    unknown_00.unknown_08 = gravity;
    unknown_00.unknown_10 = max_velocity;
    unknown_00.Position.X = coord.X;
    unknown_00.Position.Y = coord.Y;
    unknown_00.Position.Z = coord.Z;
    *(Vector3 *)unknown_00.unknown_24 = velocity;

    Vector3 rotation_axis(
        Random_Pick(-65535, 65535) * (1.0f / 65535.0f),
        Random_Pick(-65535, 65535) * (1.0f / 65535.0f),
        Random_Pick(-65535, 65535) * (1.0f / 65535.0f));

    rotation_axis = Normalize(rotation_axis);
    (Quaternion &)unknown_40 = Axis_To_Quat(rotation_axis, rotation);
    Matrix3D identity_matrix;
    identity_matrix.Make_Identity();
    (Quaternion &)unknown_30 = Build_Quaternion(identity_matrix);
}


// CoordStruct BounceClass::Coord() const -- 0x00436F80
// The bouncing object's float position (+0x18) truncated to a coordinate.

CoordStruct BounceClass::Coord() const
{
    return CoordStruct((int)unknown_00.Position.X, (int)unknown_00.Position.Y, (int)unknown_00.Position.Z);
}


// Matrix3D BounceClass::unknown_matrix_436fc0() const (0x00436FC0; TibSun Get_Matrix): the
// tumble rotation as a matrix (Matrix3D's copy constructor is inline here, RA2_MATRIX3D_INLINE_COPY).
Matrix3D BounceClass::unknown_matrix_436fc0() const
{
    return Build_Matrix3D((Quaternion const &)unknown_30);
}


// double BounceClass::Get_Remaining_Motion() const (0x00436FF0; TibSun bounce.cpp): the
// speed plus the height above the ground (or bridge deck) scaled by gravity; small means at rest.

double BounceClass::Get_Remaining_Motion() const
{
    CoordStruct coord((int)unknown_00.Position.X, (int)unknown_00.Position.Y, (int)unknown_00.Position.Z);

    int height = (int)(unknown_00.Position.Z - Map.Get_Height_GL(coord));
    if ((Map[coord].unknown_140 & 0x100) && height >= unknown_geometry_j) {
        height -= unknown_geometry_j;
    }
    Vector3 const &velocity = *(Vector3 const *)unknown_00.unknown_24;
    TPoint3D<int> point((int)velocity.X, (int)velocity.Y, (int)(height * unknown_00.unknown_08 + velocity.Z));
    return point.Length();
}
