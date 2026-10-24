bool FactoryClass::Release_Completed_004B9970()
{
    if (Object && Value == 54) {
        Object = 0;
        unknown_6c = true;
        unknown_59 = true;
        Value = 0;
        Set_Rate(0);
        return true;
    }
    if (unknown_64 && Value == 54) {
        unknown_64 = -1;
        unknown_6c = true;
        unknown_59 = true;
        Value = 0;
        Set_Rate(0);
        return true;
    }
    return false;
}
