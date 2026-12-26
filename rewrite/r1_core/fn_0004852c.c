/* GT PSP EBOOT 0x0004852c - initialise an event node with the 0x004b9348 vtable. */
#include "r1_core.h"

void core_event_init_0004852c(GtObjectPrefix *self, u32 a1, u32 arg_a2, u32 arg_a3, u32 arg_t0_word)
{
    u16 arg_t0 = (u16) arg_t0_word;
    GtEventNode *node = (GtEventNode *)self;

    (void)a1;
    core_base_ctor_00272acc(self);
    GT_STORE_P(node->header.vtbl , core_vtable_004b9348);
    node->arg_a2 = arg_a2;
    node->arg_a3 = arg_a3;
    node->arg_t0 = arg_t0;
    node->arg_t1 = 0u;
}
