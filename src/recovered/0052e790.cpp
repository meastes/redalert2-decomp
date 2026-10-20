class Loop_52e790 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_52e790& other) const; };
bool Loop_52e790::get(const Loop_52e790& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
