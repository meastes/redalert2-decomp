// MapStage *MapSelect::Find_Stage_04(Wstring const &name) const (0x005B08A0)
// As Find_Stage, matching the stage's second name (unknown_04).
#include "shared/ms_choice.hpp"
// @ref ?To_Lower@Wstring@@QAEXXZ=0076ee20

MapStage *MapSelect::Find_Stage_04(Wstring const &name) const
{
    if (name != 0) {
        for (int index = 0; index < Stages.Count(); index++) {
            Wstring wanted(name);
            wanted.To_Lower();
            Wstring stage(Stages[index]->unknown_04);
            stage.To_Lower();
            if (wanted == stage) {
                return Stages[index];
            }
        }
    }
    return 0;
}
