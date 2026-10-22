// int __fastcall unknown_table_entry(int index) -- 0x00616D50
// Purpose: entry `index` (0..7) of the table at 0x00A76684, 0 outside it.
// Assumptions: what the eight entries hold is unknown.
// @ref ?unknown_table_a76684@@3PAHA=00a76684

extern int unknown_table_a76684[8];

int __fastcall unknown_table_entry(int index)
{
    bool valid;
    if (index < 0 || index >= 8) {
        valid = false;
    } else {
        valid = true;
    }
    int value = 0;
    if (valid) {
        value = unknown_table_a76684[index];
    }
    return value;
}
