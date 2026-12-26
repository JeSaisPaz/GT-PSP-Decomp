/* GT PSP EBOOT 0x002b892c - call virtual slot +0x14 through holder's object. */
#include "c2_virtuals.h"

u32 c2_virtual_holder_call_002b892c(C2VHolder *holder)
{
    if (holder == 0)
        return 0u;
    C2VObject *object = GT_LOAD_P(void, holder->object);
    if (object == 0)
        return 0u;
    C2VTable_0014 *table = GT_LOAD_P(void, object->vtable);
    return GT_LOAD_FN(C2VSlotFn, table->fn_0014)(object, holder, 0.0f, 0.0f);
}
