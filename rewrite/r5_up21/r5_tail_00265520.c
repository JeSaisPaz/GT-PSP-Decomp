/* GT PSP EBOOT 0x00265520 - true tail call to 0x00257c20. */
#include "r5_up21.h"

u32 r5_tail_00265520(u32 source)
{
    (void)source;
    return r5_tailcallee_00265520_00257c20(source, 4u);
}
