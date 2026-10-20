class Loop_5cd8d0 { unsigned int reserved; unsigned int* items; unsigned char pad8[8]; int count; public: int get(const unsigned int& value) const; };
int Loop_5cd8d0::get(const unsigned int& value) const { for(int index=0;index<count;++index) if(items[index] == value) return index; return -1; }
