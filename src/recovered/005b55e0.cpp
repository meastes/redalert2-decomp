
class Leaf_5b55e0 { public: unsigned int Get_Edit_Buf_005b55e0(); };
unsigned int Leaf_5b55e0::Get_Edit_Buf_005b55e0() { unsigned int message_list_address = (unsigned int)this; unsigned int buffer_value; unsigned int unused_value; buffer_value = *(unsigned int*)(message_list_address + 0x2b4); buffer_value = message_list_address + buffer_value*2 + 0x28; return buffer_value; }
