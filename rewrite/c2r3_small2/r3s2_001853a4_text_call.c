/* GT PSP EBOOT 0x001853a4 - call the localized-text helper on member +0x1e0 after the null check. */
#include "c2r3_small2.h"

u32 r3s2_001853a4_text_call(R3SmallTextOwner *owner)
{
    R3SmallText *text = GT_LOAD_P(R3SmallText, owner->text_1e0);
    if (text == 0)
        r3_small2_assert_00257b7c(r3_small2_text_0049f9b4);
    return r3_small2_text_001c8068(text);
}
