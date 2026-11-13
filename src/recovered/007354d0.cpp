// 0x007354d0: function not yet identified
//
// Body: 317 bytes (frozen inventory bound).
// Referenced from 4 sites (unconditional call).
// Ghidra prototype: void __thiscall Process_Errors_007354d0(int param_1,uint param_2,byte param_3)
// Callees with accepted source:
//   Debug_Log_004068f0 -> src/recovered/004068f0.cpp
//
// Types and names are Ghidra placeholders;
// rename and retype as the purpose becomes known.
//

namespace seed_007354d0 {

extern void  Debug_Log_004068f0(int);
extern "C" char s_Comm_status___Character_waiting_f_007fcdd0[];
extern "C" char s_Comm_status___EOF_character_sent_007fcdf8[];
extern "C" char s_Comm_status___Tx_waiting__XOFF_c_007fce1c[];
extern "C" char s_Comm_status___Tx_waiting__XOFF_c_007fce48[];
extern "C" char s_Comm_status___Tx_waiting_for_CTS_007fced0[];
extern "C" char s_Comm_status___Tx_waiting_for_DSR_007fcea4[];
extern "C" char s_Comm_status___Tx_waiting_for_RLS_007fce78[];
extern "C" char s_Communications__Break__detected__007fcff8[];
extern "C" char s_Communications__Framing__error_d_007fd01c[];
extern "C" char s_Communications__IO__error_detect_007fcfd0[];
extern "C" char s_Communications__Parity__error_de_007fcf34[];
extern "C" char s_Communications__Receive_Overrun__007fcf9c[];
extern "C" char s_Communications__Receive_Queue_Ov_007fcf60[];
extern "C" char s_Communications__Transmit_Queue_F_007fcefc[];

struct Owner_007354d0 { void Process_Errors_007354d0(unsigned int errors, unsigned char status, int unused_2, int unused_3); };

void Owner_007354d0::Process_Errors_007354d0(unsigned int errors, unsigned char status, int unused_2, int unused_3)
{
    int self = (int)this;
    if (errors != 0) {
        if ((errors & 8) != 0) {
            Debug_Log_004068f0((int)(s_Communications__Framing__error_d_007fd01c));
            *(int *)(self + 4) = *(int *)(self + 4) + 1;
        }
        if ((errors & 0x10) != 0) {
            Debug_Log_004068f0((int)(s_Communications__Break__detected__007fcff8));
        }
        if ((errors & 0x400) != 0) {
            Debug_Log_004068f0((int)(s_Communications__IO__error_detect_007fcfd0));
            *(int *)(self + 8) = *(int *)(self + 8) + 1;
        }
        if ((errors & 2) != 0) {
            Debug_Log_004068f0((int)(s_Communications__Receive_Overrun__007fcf9c));
            *(int *)(self + 0xc) = *(int *)(self + 0xc) + 1;
        }
        if ((errors & 1) != 0) {
            Debug_Log_004068f0((int)(s_Communications__Receive_Queue_Ov_007fcf60));
            *(int *)(self + 0x10) = *(int *)(self + 0x10) + 1;
        }
        if ((errors & 4) != 0) {
            Debug_Log_004068f0((int)(s_Communications__Parity__error_de_007fcf34));
            *(int *)(self + 0x14) = *(int *)(self + 0x14) + 1;
        }
        if ((errors & 0x100) != 0) {
            Debug_Log_004068f0((int)(s_Communications__Transmit_Queue_F_007fcefc));
            *(int *)(self + 0x18) = *(int *)(self + 0x18) + 1;
        }
    }
    if ((status & 1) != 0) {
        Debug_Log_004068f0((int)(s_Comm_status___Tx_waiting_for_CTS_007fced0));
    }
    if ((status & 2) != 0) {
        Debug_Log_004068f0((int)(s_Comm_status___Tx_waiting_for_DSR_007fcea4));
    }
    if ((status & 4) != 0) {
        Debug_Log_004068f0((int)(s_Comm_status___Tx_waiting_for_RLS_007fce78));
    }
    if ((status & 8) != 0) {
        Debug_Log_004068f0((int)(s_Comm_status___Tx_waiting__XOFF_c_007fce48));
    }
    if ((status & 0x10) != 0) {
        Debug_Log_004068f0((int)(s_Comm_status___Tx_waiting__XOFF_c_007fce1c));
    }
    if ((status & 0x20) != 0) {
        Debug_Log_004068f0((int)(s_Comm_status___EOF_character_sent_007fcdf8));
    }
    if ((status & 0x40) != 0) {
        Debug_Log_004068f0((int)(s_Comm_status___Character_waiting_f_007fcdd0));
    }
    return;
}

}  // namespace seed_007354d0
