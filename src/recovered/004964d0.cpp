class Loop_4964d0 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_4964d0& other) const; };
bool Loop_4964d0::get(const Loop_4964d0& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
