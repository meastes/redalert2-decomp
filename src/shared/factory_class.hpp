#ifndef RA2_FACTORY_CLASS_HPP
#define RA2_FACTORY_CLASS_HPP
#include "shared/abstract.hpp"
#include "shared/stage.hpp"
#include "shared/techno.hpp"
// FactoryClass: RTTI AbstractClass at +0 and StageClass at +0x24.
// The existing shared UnknownStage represents that 0x18-byte StageClass.
// Partial layout: only fields read by 0x004B9EB0 are named here.
class FactoryClass : public AbstractClass, public UnknownStage {
public:
 static void __fastcall Update_Rates(HouseClass *owner); // 004b9eb0
 char unknown_3c[0x54-0x3c];
 TechnoClass *Object; // +54
 char unknown_58[0x68-0x58];
 HouseClass *Owner; // +68
};
extern DynamicVectorClass<FactoryClass *> Factories; // 00a35e90
#endif
