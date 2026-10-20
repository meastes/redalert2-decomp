class Loop_6eaa70 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_6eaa70& other) const; };
bool Loop_6eaa70::get(const Loop_6eaa70& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
