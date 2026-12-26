/* GT PSP EBOOT 0x00336410 - round a span up to an alignment and trim its length. */
#include "r6_scene.h"
#include "../include/gt_div.h"

R6SceneRange *r6_scene_range_align(R6SceneRange *out, const R6SceneRange *in, u32 align)
{
    if (align < 2u) {
        out->offset = in->offset;
        out->length = in->length;
    } else {
        u32 start = align * gt_udiv(align + in->offset - 1u, align);
        u32 shift = start - in->offset;
        u32 remain = in->length - shift;

        if (in->length < shift)
            remain = 0;
        out->offset = start;
        out->length = align * gt_udiv(remain, align);
    }
    return out;
}
