/* GT PSP EBOOT 0x003fb4e0 - r8_ptmf_chain_003fb4e0 */
#include "r8_ptmf_chain.h"

void r8_ptmf_chain_003fb4e0(R8PtcSelf *self, R8PtcObject *object, u32 flag, u32 call_arg)
{
    u32 adjust = self->first_adjust;
    u32 function = self->first_function;
    R8PtcObject *receiver = r8_ptc_adjust(object, adjust);
    R8PtcCalleeFn callee = r8_ptc_callee(receiver, function, adjust);
    R8PtcObject *result = callee(receiver, object, function, call_arg);
    u32 second_adjust = self->second_adjust;
    u32 second_function = self->second_function;
    R8PtcObject *receiver_next = r8_ptc_adjust(result, second_adjust);
    R8PtcTailFn target = r8_ptc_tail(receiver_next, second_function, second_adjust);
    target(receiver_next, flag & 0xffu);
}
