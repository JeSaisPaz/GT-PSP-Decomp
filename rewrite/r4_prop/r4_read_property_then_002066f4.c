/* GT PSP EBOOT 0x002066f4 - read a byte property and pass it to the apply callback. */
#include "r4_prop.h"

void r4_tail2_00205530(void *self, u32 value);
s32 r4_tail2_0035c804(u8 *text, u32 decrement);
void r4_tail2_0038142c(u8 *text, u32 *slot);

void r4_read_property_then_002066f4(void *self, void *visitor, void *a2, void *a3, float fvalue5)
{
  (void) fvalue5;
    R4PropVisitor *v = visitor;
    R4PropByteDescriptor desc;
    __attribute__((aligned(16))) u32 slot;
    __attribute__((aligned(16))) volatile u8 align_pad[16];
    u8 byte = 0;
    u8 *text;

    (void)a2;
    align_pad[0] = 0;
    slot = align_pad[0];
#if GT_GUEST_LAYOUT
    *(GT_PTR32(const void) volatile *)&desc.vtable = r4_data_004c99c0;
#else
    GT_STORE_P(desc.vtable, r4_data_004c99c0);
#endif
    GT_STORE_P(desc.text , r4_data_00570fdc);
    desc.tag = 0xffffffffu;
    GT_STORE_P(desc.value , &byte);
    (void)r4p_call_apply_byte(v, &desc, a3);
#if GT_GUEST_LAYOUT
    *(GT_PTR32(const void) volatile *)&desc.vtable = r4_data_004c9990;
#else
    GT_STORE_P(desc.vtable, r4_data_004c9990);
#endif
#if GT_GUEST_LAYOUT
    text = *(GT_PTR32(u8) volatile *)&desc.text;
#else
    text = GT_LOAD_P(u8, desc.text);
#endif
    if (text - 12 != r4_data_00570fd0) {
        if (r4_tail2_0035c804(text - 4, 0xffffffffu) <= 0)
            r4_tail2_0038142c(text - 12, &slot);
    }
    (void)r4_tail2_00205530(self, byte);
}
