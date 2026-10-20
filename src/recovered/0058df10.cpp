class Loop_58df10 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_58df10& other) const; };
bool Loop_58df10::get(const Loop_58df10& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
