/* GT PSP EBOOT 0x0003d8b4 - register the load-gh tag and tail-call the loader. */
#include "r1_io.h"

extern const u8 r1_ref_004f2ed8[];
extern void io_insert_00272ab4(GtObjectPrefix *owner, const void *slot);
extern u32 io_load_0003d808(GtObjectPrefix *self, void *argument);

u32 mraceoperator_loadgh_callee_d8b4(GtObjectPrefix *self, void *argument)
{
    io_insert_00272ab4(self, r1_ref_004f2ed8);
    return io_load_0003d808(self, argument);
}
