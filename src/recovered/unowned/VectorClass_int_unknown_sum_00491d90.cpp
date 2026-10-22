// int VectorClass<int>::unknown_sum() const -- 0x00491D90
// Purpose: adds up every element of an int vector (all VectorMax slots).
// Called from 16 sites. Owner hypothesis: a non-virtual VectorClass<int>
// helper or an inline expanded out of line (vptr +0x00, Vector +0x04,
// VectorMax +0x08); the layout is the shared VectorClass layout.
struct UnknownIntVector_00491d90 {
    void *vtable_00;
    int *Vector;
    int VectorMax;
    int unknown_sum_00491d90() const;
};

int UnknownIntVector_00491d90::unknown_sum_00491d90() const
{
    int total = 0;
    for (int index = 0; index < VectorMax; index++) {
        total += Vector[index];
    }
    return total;
}
