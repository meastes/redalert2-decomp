// void UnknownFreeable_00407440::unknown_free_self() -- 0x00407440
// Purpose: returns the object's memory with operator delete (no destructor
// work). Called on non-null members from 0x00401AC7, 0x00401AD3,
// 0x00401B8D, 0x00401B99, 0x004040F6 and 0x0071492A. Owner type not
// identified; bound by linear sweep to the ret.
// @ref ??3@YAXPAX@Z=00781d3b

struct UnknownFreeable_00407440 {
    void unknown_free_self_00407440();
};

void UnknownFreeable_00407440::unknown_free_self_00407440()
{
    operator delete(this);
}
