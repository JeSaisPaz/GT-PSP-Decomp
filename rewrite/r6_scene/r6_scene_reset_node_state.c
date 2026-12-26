/* GT PSP EBOOT 0x002cd098 - reset a node's four 12-byte blocks and tail fields. */
#include "r6_scene.h"

void r6_scene_reset_node_state(R6SceneNodeState *self)
{
    self->field_70 = 0;
    self->field_74 = 1.0f;
    self->field_78 = 0;
    self->field_79 = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_4c = 0;
    self->field_50 = 0;
    self->field_54 = 1.0f;
    self->field_58 = 0;
    self->field_5c = 1.0f;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    self->field_6c = 0;
}
