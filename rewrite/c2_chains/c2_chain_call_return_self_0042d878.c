/* GT PSP EBOOT 0x0042d878 - write float `value` through the facade's target object; return self. */
#include "c2_chains.h"

C2Facade *c2_chain_call_return_self_0042d878(C2Facade *self, float value)
{
    c2_facade_write_float_002a5070(self, value);
    return self;
}
