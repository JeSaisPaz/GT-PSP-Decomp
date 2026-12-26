/* GT PSP EBOOT 0x000bee18 - jump thunk to 0x000bea9c */
#include "c1_core.h"

extern void ext_000bea9c(void *);

void core_thunks_000bee18(void *object1)
{
    ext_000bea9c(object1);
    return;
}
