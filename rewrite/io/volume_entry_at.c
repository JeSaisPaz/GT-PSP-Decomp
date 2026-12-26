/* GT PSP EBOOT 0x0030F038 - address of entry `index` in a decoded-on-the-fly ToC page.
 * The page header is a run of 12-bit LSB-first fields: field 0 = (entry_count << 1) | is_index_page,
 * field i (i >= 1) = byte offset of entry i.  Entry 0 starts right after the header. */
#include "gtvol.h"

const u8 *volume_entry_at(const u8 *page, u32 index)
{
    const u8 *p;
    u32 word;
    u32 count;

    if (index == 0) {
        word = gtvol_sbox_0048ebc0[page[0]] | (gtvol_sbox_0048ebc0[page[1]] << 8);
        count = (word >> 1) & 0x7FF;
        return page + ((count * 12 + 7) >> 3);
    }
    p = page + ((index * 12) >> 3);
    word = gtvol_sbox_0048ebc0[p[0]] | (gtvol_sbox_0048ebc0[p[1]] << 8);
    return page + ((word >> ((index & 1) * 4)) & 0xFFF);
}
