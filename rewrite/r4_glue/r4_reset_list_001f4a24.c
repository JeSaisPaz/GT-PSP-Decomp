/* GT PSP EBOOT 0x001f4a24 - reset_list wrapper. */
#include "r4_glue.h"

void r4_tgt_003e5b60(void * a0, u32 a1, u32 a2, u32 a3);
void * r4_tgt_004087a0(void * a0, void * a1, u32 a2, u32 a3);

void * r4_reset_list_001f4a24(void * a0, void * a1, u32 a2, u32 a3)
{
    void *list;
    void *aux = r4_tgt_004087a0(a0, a1, a2, a3);
    list = aux;
    (void)r4_tgt_003e5b60(list, ((R4GlueW8 *)(list))->f_8, a2, a3);
    GT_STORE_P(((R4GlueP10 *)(list))->f_10 , (u8 *)list + 4u);
    ((R4GlueW14 *)(list))->f_14 = 0u;
    GT_STORE_P(((R4GluePc *)(list))->f_c , (u8 *)list + 4u);
    ((R4GlueW8 *)(list))->f_8 = 0u;
    return (u8 *)list + 4u;
}
