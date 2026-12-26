/* GT PSP EBOOT 0x00257ad8 - reset holder, retaining new and releasing old */
#include "c1_core.h"

u32 core_refcount_00257ad8(GtCoreHolder *holder, void *object)
{
    u32 result = 0;
    if (object != 0)
        core_refcount_00257a28((GtCoreRefObject *)object);
    void *previous = GT_LOAD_P(void, holder->value);
    if (previous != 0)
        result = core_refcount_00257970((GtCoreRefObject *)previous);
    GT_STORE_P(holder->value , object);
    return result;
}
