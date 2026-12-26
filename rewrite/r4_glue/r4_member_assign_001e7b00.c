/* GT PSP EBOOT 0x001e7b00 - member_assign wrapper. */
#include "r4_glue.h"

void * r4_tgt_00257ad8(void * a0, u32 a1, u32 a2, u32 a3);

void * r4_member_assign_001e7b00(void * self, void * source, u32 a2, u32 a3)
{
    void *me = self;
    void *member = (u8 *)(me) + 0x00000184u;
    if (member == source) return member;
    return r4_tgt_00257ad8(member, ((R4GlueW0 *)(source))->f_0, a2, a3);
}
