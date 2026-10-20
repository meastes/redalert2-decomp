class Loop_4fa910 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_4fa910& other) const; };
bool Loop_4fa910::get(const Loop_4fa910& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
