/* GT PSP EBOOT 0x001d4410 - select float slot +0x88/+0x84 by byte at +0x8c; return in f0. */
#include "r4_leaf.h"

float r4_leaf_select_float_001d4410(void *self)
{
    const R4LeafSelect84 *view = self;
    u8 flag = view->f_8c;
    return flag == 0u ? view->f_88 : view->f_84;
}
