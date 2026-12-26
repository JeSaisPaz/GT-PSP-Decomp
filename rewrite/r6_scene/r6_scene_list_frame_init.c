/* GT PSP EBOOT 0x002f3ff8 - initialise a split list frame from a source header. */
#include "r6_scene.h"

R6SceneListFrame *r6_scene_list_frame_init(const R6SceneListSrc *src, R6SceneListFrame *frame)
{
    u8 *cursor = (u8 *)frame + 0x30;

    GT_STORE_P(frame->field_00 , src);
    GT_STORE_P(frame->field_0c , cursor);
    cursor += (u32)src->field_20 * 4u;
    GT_STORE_P(frame->field_14 , cursor);
    cursor += (u32)src->field_1e * 4u;
    GT_STORE_P(frame->field_10 , cursor);
    return frame;
}
