class WordOffset_56ad70 { unsigned int reserved0; unsigned int base_word; unsigned int reserved8; unsigned char guard; public: unsigned int get(unsigned int address) const; };
unsigned int WordOffset_56ad70::get(unsigned int address) const { if(!guard) return 0; return (address-base_word) >> 3; }
