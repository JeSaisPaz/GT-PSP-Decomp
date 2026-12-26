/* GT PSP EBOOT 0x00188154 - mtextface float 134. */
#include "c2r3_rowupdate.h"
void r3ru_00188154_mtextface_float_134(R3RowSlot *result, R3RowOwner *owner, s32 mode, R3RowSlot *holder)
{
    r3_row_float_write_textface(result, owner, mode, holder, 0x134u, 0xafbf0010u);
}
