
class Leaf_6aa5e0 { public: unsigned int get(unsigned int a1); };
unsigned int Leaf_6aa5e0::get(unsigned int a1) { unsigned int self=(unsigned int)this, value=0, word=0; unsigned char spare=0; value = *(unsigned int*)(self + 0xd90); if ((value & value) != 0) goto L6aa5f4; value = *(unsigned int*)(self + 0xd94); if ((value & value) == 0) goto L6aa609; L6aa5f4:; value = a1; word = *(unsigned int*)(value); *(unsigned int*)(self + 0xd98) = word; value = *(unsigned int*)(value + 4); *(unsigned int*)(self + 0xd9c) = value; L6aa609:; return value; }
