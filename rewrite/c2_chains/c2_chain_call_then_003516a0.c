/* GT PSP EBOOT 0x003516a0 - pack six bit fields into the hardware state word and store it; return the stored word. */
#include "c2_chains.h"

void c2_chain_call_then_003516a0(u32 field0, u32 field1, u32 field2, u32 field3, u32 field4, u32 field5)
{
    c2_store_state_word_00351678(
        c2_pack_state_word_00351630(field0, field1, field2, field3, field4, field5));
    return;
}
