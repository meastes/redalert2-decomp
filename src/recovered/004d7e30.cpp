class Loop_4d7e30 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_4d7e30& other) const; };
bool Loop_4d7e30::get(const Loop_4d7e30& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
