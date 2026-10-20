class Loop_40f9d0 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_40f9d0& other) const; };
bool Loop_40f9d0::get(const Loop_40f9d0& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
