/* GT PSP EBOOT 0x002b7fac - call virtual slot +0x4c through holder's object. */
#include "c2_virtuals.h"

u32 c2_virtual_holder_call_002b7fac(C2VHolder *holder, float fvalue2)
{
    if (holder == 0)
        return 0u;
    C2VObject *object = GT_LOAD_P(void, holder->object);
    if (object == 0)
        return 0u;
    C2VTable_004c *table = GT_LOAD_P(void, object->vtable);
    return GT_LOAD_FN(C2VSlotFn, table->fn_004c)(object, holder, fvalue2, 0.0f);
}
