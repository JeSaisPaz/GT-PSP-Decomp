/* GT PSP EBOOT 0x002ed490 - zero channel fields through the +4 owner and reset its cursor. */
#include "r6_scene.h"

void r6_scene_channel_reset(R6SceneChannelHolder *self)
{
    R6SceneChannelOwner *owner = GT_LOAD_P(R6SceneChannelOwner, self->owner);
    s32 i;

    for (i = 0; i < owner->count; i++) {
        R6SceneChannel *channel = GT_LOAD_P(R6SceneChannel, owner->ref[i].channel);
        channel->field_04 = 0;
        channel->field_0c = 0;
        channel->field_08 = 0;
        owner = GT_LOAD_P(R6SceneChannelOwner, self->owner);
    }
    owner = GT_LOAD_P(R6SceneChannelOwner, self->owner);
    {
        u32 start = owner->field_04;
        u32 end = owner->field_08;
        owner->field_14 = 0;
        owner->field_0c = start;
        owner->field_10 = end;
    }
}
