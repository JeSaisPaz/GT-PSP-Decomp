/* GT PSP EBOOT 0x00430248 - select the facade's target handler for the held element; return self. */
#include "c2_chains.h"

C2Facade *c2_chain_call_return_self_00430248(C2Facade *self, const C2Holder *element)
{
    c2_facade_apply_element_002a6cf4(self, element);
    return self;
}
