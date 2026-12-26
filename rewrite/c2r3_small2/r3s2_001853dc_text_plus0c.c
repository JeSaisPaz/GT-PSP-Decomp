/* GT PSP EBOOT 0x001853dc - return the localized-text member address +0xc after the null check. */
#include "c2r3_small2.h"

u8 *r3s2_001853dc_text_plus0c(R3SmallTextOwner *owner)
{
    R3SmallText *text = GT_LOAD_P(R3SmallText, owner->text_1e0);
    if (text == 0)
        r3_small2_assert_00257b7c(r3_small2_text_0049f9b4);
    return r3_small2_text_001c7f68(text);
}
