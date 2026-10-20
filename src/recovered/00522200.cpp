class Loop_522200 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_522200& other) const; };
bool Loop_522200::get(const Loop_522200& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
