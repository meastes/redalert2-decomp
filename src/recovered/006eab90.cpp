class Loop_6eab90 { unsigned int reserved; unsigned int* items; int count; unsigned char valid; public: int get(const unsigned int& value) const; };
int Loop_6eab90::get(const unsigned int& value) const { if(!valid) return 0; for(int index=0;index<count;++index) if(items[index] == value) return index; return -1; }
