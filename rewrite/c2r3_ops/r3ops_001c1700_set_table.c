/* GT PSP EBOOT 0x001c1700 - store the shared empty-table pointer at +0 and return owner. */
#include "c2r3_ops.h"
R3TableOwner *r3ops_001c1700_set_table(R3TableOwner *owner)
{
    GT_STORE_P(owner->table_00 , r3_empty_table_00570fdc);
    return owner;
}
