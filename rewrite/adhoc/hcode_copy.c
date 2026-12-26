/* GT PSP EBOOT 0x0028cd6c - copy-construct an HCode from another HCode. */
#include "adhoc.h"

void adhoc_hcode_copy(GtAdhocCode *self, GtAdhocCode *src)
{
    u32 bytes;
    void *begin;
    GT_PTR32(void) tmp[4];

    gt_hcode_base_ctor2(self, src);
    GT_STORE_P(self->vtbl , &gt_hcode_vtable_004b2c98);
    GT_STORE_P(self->scope , 0);
    GT_STORE_P(self->params_begin , 0);
    GT_STORE_P(self->params_end , 0);
    GT_STORE_P(self->params_cap , 0);
    bytes = (u32)((u8 *)GT_LOAD_P(GtAdhocParam, src->params_end) - (u8 *)GT_LOAD_P(GtAdhocParam, src->params_begin)) & 0xFFFFFFFCu;
    begin = gt_alloc(bytes, 4);
    GT_STORE_P(self->params_begin , (GtAdhocParam *)begin);
    GT_STORE_P(self->params_end , (GtAdhocParam *)begin);
    GT_STORE_P(self->params_cap , (GtAdhocParam *)begin + (bytes / (u32)sizeof(GtAdhocParam)));
    GT_STORE_P(self->params_end , (GtAdhocParam *)gt_vector_copy_range(GT_LOAD_P(GtAdhocParam, src->params_begin),
                                                            GT_LOAD_P(GtAdhocParam, src->params_end),
                                                            begin, tmp));
    bytes = (u32)((u8 *)GT_LOAD_P(GtAdhocParam, src->captured_end) - (u8 *)GT_LOAD_P(GtAdhocParam, src->captured_begin)) & 0xFFFFFFFCu;
    GT_STORE_P(self->captured_begin , 0);
    GT_STORE_P(self->captured_end , 0);
    GT_STORE_P(self->captured_cap , 0);
    begin = gt_alloc(bytes, 4);
    GT_STORE_P(self->captured_begin , (GtAdhocParam *)begin);
    GT_STORE_P(self->captured_end , (GtAdhocParam *)begin);
    GT_STORE_P(self->captured_cap , (GtAdhocParam *)begin + (bytes / (u32)sizeof(GtAdhocParam)));
    GT_STORE_P(self->captured_end , (GtAdhocParam *)gt_vector_copy_range(GT_LOAD_P(GtAdhocParam, src->captured_begin),
                                                               GT_LOAD_P(GtAdhocParam, src->captured_end),
                                                               begin, tmp));
    gt_holder_copy_2b1004(&self->inst, &src->inst);
}
