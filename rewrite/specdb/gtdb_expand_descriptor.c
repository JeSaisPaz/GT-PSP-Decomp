/* GT PSP EBOOT 0x00134808 - Expand a decoded row descriptor (template / raw / patched template). */
/* gt-byte-format: gtdb */
#include "specdb.h"

void gtdb_expand_descriptor(GtSpecDataTable *table, const u8 *desc, u8 *out)
{
    u32 row_size = spec_rd32((const u8 *)GT_LOAD_P(u8, table->file) + 0x0c);
    u32 mode = desc[0] >> 6;
    u32 index = desc[0] & 0x3F;
    const u8 *templates = (const u8 *)GT_LOAD_P(const u8, table->templates);
    const u8 *payload = desc + 1;

    if (mode == 1) {
        gt_memcpy(out, payload, row_size);
        return;
    }
    if (mode == 2) {
        s32 srow = (s32)row_size;
        u32 mask_bytes = (u32)((srow < 0 ? (srow + 7) : srow) >> 3) + ((row_size & 7u) != 0u);
        const u8 *repl = payload + mask_bytes;
        s32 i;

        gt_memcpy(out, templates + index * row_size, row_size);
        for (i = 0; i < srow; i++) {
            if ((payload[i >> 3] >> (i & 7)) & 1) {
                out[i] = *repl;
                repl++;
            }
        }
        return;
    }
    if (mode == 0) {
        gt_memcpy(out, templates + index * row_size, row_size);
        return;
    }
}
