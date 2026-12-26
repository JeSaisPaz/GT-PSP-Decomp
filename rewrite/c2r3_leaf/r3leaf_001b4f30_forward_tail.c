/* GT PSP EBOOT 0x001b4f30 - tail call with zero third argument. */
#include "c2r3_leaf.h"
void r3leaf_001b4f30_forward_tail(const void *self, const void *arg)
{
    fn_001b4c6c(self, arg, 0u);
}
