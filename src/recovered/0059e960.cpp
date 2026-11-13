// 0x0059e960: function not yet identified
//
// Body: 101 bytes (frozen inventory bound).
// Referenced from 1 site (unconditional call).
// Ghidra prototype: char Map_Character_0059e960(char param_1)
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_0059e960 {

char __stdcall Map_Character_0059e960(char character)
{
    if (character == '\n') {
        return ' ';
    }
    if (character == -0x4d) {
        return '|';
    }
    if (character == -0x3c) {
        return '-';
    }
    if (character == -0x33) {
        return '=';
    }
    if (((((character == -0x26) || (character == -0x3e)) || (character == -0x41)) ||
            ((((character == -0x3a || (character == -0x3d)) ||
                ((character == -0x2f || ((character == -0x3b || (character == -0x28)))))) || (character == -0x4b))))
          || ((((character == -0x40 || (character == -0x3f)) || (character == -0x27)) ||
                  ((character == -0x2b || (character == -0x4c)))))) {
        character = (char)('+');
    }
    return character;
}

}  // namespace seed_0059e960
