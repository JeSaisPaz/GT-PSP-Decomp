/* GT PSP EBOOT 0x0030F0D4 - binary search of one ToC page for a path component.
 *
 * Entry names compare as unsigned bytes against the S-box-decoded name over the shorter length,
 * then by length (shorter first): case-sensitive memcmp order.  Folder page: the matching entry or
 * 0.  Index page (header bit 0): the matching entry, else the last entry whose split key sorts
 * before the component, else 0 (component before the first key). */
#include "gtvol.h"

const u8 *volume_search_page(GtVol *vol, const u8 *page, const char *key, u32 key_len)
{
    const u8 *name_40 GT_SLOT_INIT; /* frame slot sp-0x40: advanced by the varint reader */
    const u8 *entry;
    u32 header;
    u32 lo;
    u32 hi;
    u32 mid;
    u32 name_len;
    u32 n;
    u32 i;
    s32 diff;

    (void)vol;
    header = gtvol_sbox_0048ebc0[page[0]] | (gtvol_sbox_0048ebc0[page[1]] << 8);
    hi = (header >> 1) & 0x7FF;
    if (hi == 0)
        return 0;
    lo = 0;
    do {
        mid = (lo + hi) >> 1;
        entry = volume_entry_at(page, mid);
        name_40 = entry + 1;
        name_len = volume_read_varint((GT_PTR32(const u8) *) &name_40);
        n = key_len < name_len ? key_len : name_len;
        diff = 0;
        for (i = 0; i < n; i++) {
            diff = (u8)key[i] - gtvol_sbox_0048ebc0[name_40[i]];
            if (diff != 0)
                break;
        }
        if (diff == 0) {
            diff = key_len - name_len;
            if (diff == 0)
                return entry;
        }
        if (diff >= 0)
            lo = mid + 1;
        else
            hi = mid;
    } while (lo < hi);
    if (lo != 0 && (header & 1) != 0)
        return volume_entry_at(page, lo - 1);
    return 0;
}
