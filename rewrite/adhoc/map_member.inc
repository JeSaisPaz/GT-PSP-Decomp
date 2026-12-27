/* `o.name` on a map (an object literal of a mod) that has no such attribute: the key's value, as `o["name"]`
 * (native build; part of h_attribute_eval.c and h_attribute_push.c). Without it the game goes on into a null
 * object there, so none of its own scripts does it. */
extern const GtAdhocValueVtbl gen_tbl_004b4798; /* of a map */

/* Whether `object` is a map; `key` gets the name as a text object. */
static u32 map_member_key(GtAdhocObject *object, const GtAdhocSymbolVec *names, GT_PTR32(GtAdhocObject) *key)
{
    GT_PTR32(GtAdhocSymbol) *name = GT_LOAD_P(GT_PTR32(GtAdhocSymbol), names->begin);

    if (GT_LOAD_P(const GtAdhocValueVtbl, object->vtbl) != &gen_tbl_004b4798 || GT_LOAD_P(GT_PTR32(GtAdhocSymbol), names->end) != name + 1)
        return 0;
    gt_value_symbol_from_string(key, &GT_LOAD_P(GtAdhocSymbol, *name)->text);
    return 1;
}
