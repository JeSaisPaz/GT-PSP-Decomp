/* GT PSP EBOOT 0x0044cf00 - lower_bound walk of the string-keyed tree */
#include "r8u_special.h"

static int r8u_key_less_0044cf00(const R8uStr0044cf00 *a, const R8uStr0044cf00 *b)
{
    s32 i;

    if ((a->flag != 0) != (b->flag != 0))
        return a->flag == 0;
    if (a->len != b->len)
        return a->len < b->len;
    for (i = 0; i < a->len; i++) {
        if (GT_LOAD_P(u8, a->data)[i] != GT_LOAD_P(u8, b->data)[i])
            return GT_LOAD_P(u8, a->data)[i] < GT_LOAD_P(u8, b->data)[i];
    }
    return 0;
}

R8uNode0044cf00 *r8u_fn_0044cf00(R8uTree0044cf00 *tree, R8uStr0044cf00 *key)
{
    R8uNode0044cf00 *result = &tree->header;
    R8uNode0044cf00 *node = GT_LOAD_P(R8uNode0044cf00, tree->header.parent);

    while (node != 0) {
        if (r8u_key_less_0044cf00(&node->key, key)) {
            node = GT_LOAD_P(R8uNode0044cf00, node->right);
        } else {
            result = node;
            node = GT_LOAD_P(R8uNode0044cf00, node->left);
        }
    }
    return result;
}
