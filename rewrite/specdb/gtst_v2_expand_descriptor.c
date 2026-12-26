/* GT PSP EBOOT 0x001356f8 - Expand a mode 1 GTST v2 record descriptor. */
/* gt-byte-format: gtdb */
#include "specdb.h"

void gtst_v2_expand_descriptor(GtSpecTbiTable *table, const u8 *desc, u8 *out)
{
    u32 row_size = spec_rd32(GT_LOAD_P(const u8, table->file) + 0x18);
    u32 mode = desc[0] >> 6;
    u32 index = desc[0] & 0x3F;
    const u8 *payload = desc + 1;

    if (mode == 1) {
        gt_memcpy(out, payload, row_size);
        return;
    }
    if (mode == 2) {
        u32 mask_bytes = (row_size + 7u) >> 3;
        const u8 *repl = payload + mask_bytes;
        u32 i;
        gt_memcpy(out, gtst_v2_template_ptr(table, index), row_size);
        for (i = 0; i < row_size; i++) {
            if ((payload[i >> 3] >> (i & 7u)) & 1u) {
                out[i] = *repl;
                repl++;
            }
        }
        return;
    }
    if (mode == 0) {
        gt_memcpy(out, gtst_v2_template_ptr(table, index), row_size);
        return;
    }
}
