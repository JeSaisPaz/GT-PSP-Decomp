/* GT PSP EBOOT 0x0019ebac - member-function dispatch through a pmf descriptor. */
#include "c2r3_rest.h"

void r8u_fn_0019ebac(R3PmfObject *self, const R3PmfTarget *target, u32 arg)
{
    u32 adjust = target->adjust_08;
    R3PmfObject *receiver = r3_pmf_adjust(self, adjust);
    R3PmfDispatchFn fn = r3_pmf_dispatch_fn(receiver, target->function_04, adjust);

    fn(receiver, arg, arg);
}