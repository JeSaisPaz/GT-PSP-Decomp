/* GT PSP EBOOT 0x00457454 - r8 slot present 00457454 */
#include "r8_slot_present.h"

u32 r8_slot_present_00457454(R8SpOwner *owner)
{
    u32 index = r8_sp_index_003582b0(r8_sp_key_0057348c);
    const R8SpTable *table = GT_LOAD_P(const R8SpTable, owner->table);
    if (index < table->count && GT_LOAD_P(const u32, table->slots)[index] != 0u)
        return 1u;
    return 0u;
}
