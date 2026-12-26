/* GT PSP EBOOT 0x00257a78 - copy holder and retain object */
#include "c1_core.h"

u32 core_refcount_00257a78(GtCoreHolder *to, const GtCoreHolder *from)
{
    void *object = GT_LOAD_P(void, from->value);
    GT_STORE_P(to->value , object);
    if (object == 0)
        return 0;
    return core_refcount_00257a28((GtCoreRefObject *)object);
}
