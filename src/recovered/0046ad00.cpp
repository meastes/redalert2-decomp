class Target_46ad00 { public: unsigned int target(unsigned int p0, unsigned int p1, unsigned int p2); };
class Leaf_46ad00 { public: unsigned int get(unsigned int a1, unsigned int a2, unsigned int a3); };
unsigned int Leaf_46ad00::get(unsigned int a1, unsigned int a2, unsigned int a3) { return ((Target_46ad00*)(this))->target((unsigned int)(a1), (unsigned int)(a2), (unsigned int)((unsigned int)((unsigned int)(a3) + (unsigned int)((unsigned int)(a3) + (unsigned int)(a3)*2)*4)*8 + 0x79ab68)); }
