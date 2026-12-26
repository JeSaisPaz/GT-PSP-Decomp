/* GT PSP EBOOT 0x0040f2e8 - r8_ptmf_tail_arg_0040f2e8 */
#include "r8_ptmf_tail_arg.h"

void r8_ptmf_tail_arg_0040f2e8(R8PtaSelf *self, R8PtaObject *object, u32 extra, u32 call_arg)
{
    u32 adjust = self->first_adjust;
    u32 function = self->first_function;
    R8PtaObject *receiver = r8_pta_adjust(object, adjust);
    R8PtaCalleeFn callee = r8_pta_callee(receiver, function, adjust);
    R8PtaObject *result = callee(receiver, object, function, call_arg);
    u32 second_adjust = self->second_adjust;
    u32 second_function = self->second_function;
    R8PtaObject *receiver_next = r8_pta_adjust(result, second_adjust);
    R8PtaTailFn target = r8_pta_tail(receiver_next, second_function, second_adjust);
    target(receiver_next, extra);
}
