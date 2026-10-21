// Random3Class: a small additive pseudo-random generator (Westwood's
// Random3Class), eight bytes of state. The constructor (0x00638950) and
// operator() (0x00638970) are in Random.cpp and are not recovered here.
#ifndef RA2_SHARED_RANDOM3_HPP
#define RA2_SHARED_RANDOM3_HPP

class Random3Class {
public:
    Random3Class(unsigned seed1 = 0, unsigned seed2 = 0);  // 0x00638950
    int operator()();                                       // 0x00638970

    int Seed;       // +0x00
    int Index;      // +0x04
};

#endif
