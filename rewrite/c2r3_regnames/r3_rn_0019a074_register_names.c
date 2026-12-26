/* GT PSP EBOOT 0x0019a074 - register the base class then each name from the node list. */
#include "c2r3_regnames.h"

static void r3_release_name_text(u8 *text, u8 *scratch)
{
    if (text - 12 != r3_empty_string_rep_00570fd0) {
        if (r3_string_decrement_0035c804(text - 4, -1) <= 0)
            r3_string_dispose_0038142c(text - 12, scratch);
    }
}

void r3_rn_0019a074_register_names(R3RegisteredObject *self)
{
    R3NameNode *node;
    u8 scratch[4];

    r3_register_base_00209f1c(self);
    node = r3_name_list_first_003f009c(0u);
    while (node != 0) {
        u8 tag[4];
        GT_PTR32(u8) name;
        R3NamePair entry;
        r3_string_construct_00381eb8(&name, GT_LOAD_P(const char, node->name_00), tag);
        r3_string_copy_00384f44(&entry.text, &name);
        GT_STORE_P(entry.node, node);
        r3_name_insert_003e5d90(self, &entry);
        r3_release_name_text(GT_LOAD_P(u8, entry.text), scratch);
        r3_release_name_text(GT_LOAD_P(u8, name), scratch);
        node = GT_LOAD_P(struct R3NameNode, node->next_0c);
    }
}
