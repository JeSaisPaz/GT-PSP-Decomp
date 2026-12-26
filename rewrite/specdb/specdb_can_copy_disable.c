/* GT PSP EBOOT 0x00133a60 - Test a named copy-disable flag in a feature bitmask. */
#include "specdb.h"

typedef struct GtCopyDisableEntry {
    GT_PTR32(const char) name;
    u32 bit;
} GtCopyDisableEntry;

extern const GtCopyDisableEntry specdb_copy_disable_entries_00487364[];

u32 specdb_can_copy_disable(const char *label, u32 flags_mask)
{
    const GtCopyDisableEntry *e = specdb_copy_disable_entries_00487364;

    for (; GT_LOAD_P(const char, e->name) != 0; e++) {
        if (gt_strcmp(GT_LOAD_P(const char, e->name), label) == 0)
            return (flags_mask & (1u << (e->bit & 0x1fu))) != 0;
    }
    return 0;
}
