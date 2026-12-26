/* GT PSP EBOOT 0x004572bc - r8 slot present 004572bc */
#include "r8_slot_present.h"

u32 r8_slot_present_004572bc(R8SpOwner *owner)
{
    u32 index = r8_sp_index_003582b0(r8_sp_key_00573480);
    const R8SpTable *table = GT_LOAD_P(const R8SpTable, owner->table);
    if (index < table->count && GT_LOAD_P(const u32, table->slots)[index] != 0u)
        return 1u;
    return 0u;
}
