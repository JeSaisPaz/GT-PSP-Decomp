/* GT PSP EBOOT 0x0030E57C - step over an entry's flags byte and varint-length name; returns the byte after the name. */
#include "gtvol.h"

const u8 *volume_skip_name(const u8 *entry)
{
    const u8 *cursor_20 GT_SLOT_INIT; /* _20: frame slot sp-0x20 (address-taken locals carry their frame offset) */
    u32 len;

    cursor_20 = entry + 1;
    len = volume_read_varint((GT_PTR32(const u8) *) &cursor_20);
    return cursor_20 + len;
}
