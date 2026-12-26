/* GT PSP EBOOT 0x002b772c - call virtual slot +0x54 through holder's object. */
#include "c2_virtuals.h"

u32 c2_virtual_holder_call_002b772c(C2VHolder *holder, float fvalue2)
{
    if (holder == 0)
        return 0u;
    C2VObject *object = GT_LOAD_P(void, holder->object);
    if (object == 0)
        return 0u;
    C2VTable_0054 *table = GT_LOAD_P(void, object->vtable);
    return GT_LOAD_FN(C2VSlotFn, table->fn_0054)(object, holder, fvalue2, 0.0f);
}
