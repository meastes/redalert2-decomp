class Loop_4d6750 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_4d6750& other) const; };
bool Loop_4d6750::get(const Loop_4d6750& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
