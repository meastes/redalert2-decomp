class Loop_4d8c70 { unsigned int reserved; unsigned int* items; int count; public: bool get(const Loop_4d8c70& other) const; };
bool Loop_4d8c70::get(const Loop_4d8c70& other) const { if(count == other.count) { for(int index=0;index<count;++index) if(items[index] != other.items[index]) return false; return true; } return false; }
