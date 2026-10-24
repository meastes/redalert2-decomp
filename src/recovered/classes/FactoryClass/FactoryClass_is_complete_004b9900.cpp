bool FactoryClass::Is_Complete_004B9900() const
{
    if (Object && Value == 54) return true;
    if (unknown_64 != -1 && Value == 54) return true;
    return false;
}
