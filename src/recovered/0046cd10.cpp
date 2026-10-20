class WordOffset_46cd10 { unsigned int reserved0; unsigned int base_word; unsigned int reserved8; unsigned char guard; public: unsigned int get(unsigned int address) const; };
unsigned int WordOffset_46cd10::get(unsigned int address) const { if(!guard) return 0; return (address-base_word) >> 2; }
