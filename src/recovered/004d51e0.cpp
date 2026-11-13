
class Leaf_4d51e0 { public: unsigned int get(unsigned int index); };
unsigned int Leaf_4d51e0::get(unsigned int index) { unsigned int owner_or_index = (unsigned int)this; unsigned int storage_or_element; unsigned int unused_value; storage_or_element = *(unsigned int*)(owner_or_index + 4); owner_or_index = index; storage_or_element = *(unsigned int*)(storage_or_element + owner_or_index*4); return storage_or_element; }
