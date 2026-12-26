/* GT PSP EBOOT 0x002579ec - release holder contents */
#include "c1_core.h"

u32 core_refcount_002579ec(GtCoreHolder *holder)
{
    void *object = GT_LOAD_P(void, holder->value);
    if (object == 0)
        return 0;
    return core_refcount_00257970((GtCoreRefObject *)object);
}
