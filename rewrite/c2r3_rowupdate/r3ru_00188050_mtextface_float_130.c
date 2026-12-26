/* GT PSP EBOOT 0x00188050 - mtextface float 130. */
#include "c2r3_rowupdate.h"
void r3ru_00188050_mtextface_float_130(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder)
{
    r3_row_float_write_textface(result, owner, mode, holder, 0x130u, 0x3c100000u);
}
