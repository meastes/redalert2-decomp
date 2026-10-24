#include "shared/wstring.hpp"
void const *__fastcall Unknown_Load_Shape_00495270(char const *filename, bool &allocated);
// @ref ??BWstring@@QBEPBDXZ=0076e730
void const *__fastcall Unknown_Load_Shape_00495310(Wstring const &filename, bool &allocated)
{
    return Unknown_Load_Shape_00495270((char const *)filename, allocated);
}
