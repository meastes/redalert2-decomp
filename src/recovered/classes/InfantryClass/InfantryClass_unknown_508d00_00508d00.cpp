// bool InfantryClass::unknown_508d00() (0x00508D00)
// True for a JumpJet infantry type whose locomotor's class ID is
// JumpjetLocomotionClass (asked through IPersist::GetClassID).
#include "shared/infantry.hpp"
#include "shared/com_ptr.hpp"
// @ref _CLSID_JumpjetLocomotionClass=007a2000
// @ref _unknown_uuid_IPersist_7cf208=007cf208
// @ref ?Release_Held@UnknownPersistPtr@@QAEXXZ=004a4d00
// @ref ?_com_issue_error@@YGXJ@Z=00795940

extern "C" GUID const CLSID_JumpjetLocomotionClass;    // 0x007A2000

// An IPersist pointer queried from the locomotor (the compiler's
// _com_ptr_t<IPersist> as comip.h expands it: Attach(NULL) on failure,
// Attach(pointer) on success, the release out of line, 0x004A4D00).
class UnknownPersistPtr {
public:
    UnknownPersistPtr(ILocomotion *other) : Pointer(0)
    {
        HRESULT result = Query(other);
        if (FAILED(result) && result != E_NOINTERFACE) {
            _com_issue_error(result);
        }
    }
    ~UnknownPersistPtr()
    {
        if (Pointer != 0) {
            Pointer->Release();
        }
    }
    HRESULT Query(ILocomotion *other)
    {
        HRESULT result;
        if (other != 0) {
            IPersist *pointer;
            result = other->QueryInterface(unknown_uuid_IPersist_7cf208, (void **)&pointer);
            if (FAILED(result)) {
                Attach(0);
                return result;
            }
            Attach(pointer);
        } else {
            result = E_NOINTERFACE;
        }
        return result;
    }
    void Attach(IPersist *pointer)
    {
        Release_Held();
        Pointer = pointer;
    }
    void Release_Held();
    IPersist *operator->() const
    {
        if (Pointer == 0) {
            _com_issue_error(E_POINTER);
        }
        return Pointer;
    }
    IPersist *Pointer;
};

bool InfantryClass::unknown_508d00()
{
    if (!Type->JumpJet) {
        return false;
    }
    UnknownPersistPtr persist(Locomotor.Pointer);
    GUID clsid;
    persist->GetClassID(&clsid);
    return memcmp(&clsid, &CLSID_JumpjetLocomotionClass, sizeof(GUID)) == 0;
}
