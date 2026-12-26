/* GT PSP EBOOT 0x001d43f4 - select float slot +0x84/+0x88 by byte at +0x8c; return in f0. */
#include "r4_leaf.h"

float r4_leaf_select_float_001d43f4(void *self)
{
    const R4LeafSelect84 *view = self;
    u8 flag = view->f_8c;
    return flag == 0u ? view->f_84 : view->f_88;
}
