// int __fastcall unknown_update_and_get_08(UnknownUpdated_00409230 *) -- 0x00409230
// Purpose: refreshes the object (0x004090E0, __fastcall with a zero second
// argument) and returns its field +0x08. No direct callers. Types not
// identified.
// @ref ?unknown_update_4090e0@@YIXPAUUnknownUpdated_00409230@@H@Z=004090e0

struct UnknownUpdated_00409230 {
    int unknown_00[2];
    int unknown_08;
};

void __fastcall unknown_update_4090e0(UnknownUpdated_00409230 *object, int unknown);

int __fastcall unknown_update_and_get_08_00409230(UnknownUpdated_00409230 *object)
{
    unknown_update_4090e0(object, 0);
    return object->unknown_08;
}
