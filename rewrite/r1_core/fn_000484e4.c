/* GT PSP EBOOT 0x000484e4 - initialise an event node with the 0x004b9348 vtable and empty ranges. */
#include "r1_core.h"

void core_event_init_000484e4(GtObjectPrefix *self)
{
    GtEventNode *node = (GtEventNode *)self;

    core_base_ctor_00272acc(self);
    GT_STORE_P(node->header.vtbl , core_vtable_004b9348);
    node->arg_a2 = 0xffffffffu;
    node->arg_a3 = 0xffffffffu;
    node->arg_t0 = 0u;
    node->arg_t1 = 0u;
}
