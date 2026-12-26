/* GT PSP EBOOT 0x002b7f54 - call virtual slot +0x44 through holder's object. */
#include "c2_virtuals.h"

u32 c2_virtual_holder_call_002b7f54(C2VHolder *holder, float fvalue2, float fvalue3)
{
    if (holder == 0)
        return 0u;
    C2VObject *object = GT_LOAD_P(void, holder->object);
    if (object == 0)
        return 0u;
    C2VTable_0044 *table = GT_LOAD_P(void, object->vtable);
    return GT_LOAD_FN(C2VSlotFn, table->fn_0044)(object, holder, fvalue2, fvalue3);
}
