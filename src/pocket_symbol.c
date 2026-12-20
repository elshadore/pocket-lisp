#include "pocket_internals.h"

PKAtomSymbol *pk_atom_gensym(Pocket lisp) {
    for (;;) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("GENSYM::"));
        pk_writer_size_t(lisp, lisp->gensym_counter);
        lisp->gensym_counter += 1;
        PKAtom *get = pk_hashmap_get_str(lisp, &lisp->symbolizer, pk_writer_str(lisp));
        if (pk_atom_is_undefined(get)) {
            PKAtomSymbol *result = pk_atom_symbol(lisp, pk_writer_str(lisp));
            pk_writer_reset(lisp);
            return result;
        }
    }
}

PKAtomSymbol *pk_atom_symbol(Pocket lisp, PKStr string) {
    PKAtom *interned = pk_hashmap_get_str(lisp, &lisp->symbolizer, string);
    if (!pk_atom_is_undefined(interned)) {
        return (PKAtomSymbol *)interned;
    }
    
    PKAtomSymbol *result = (PKAtomSymbol *)pk_atom_alloc(lisp);

    PKAtomString *name = pk_atom_string(lisp, string);

    result->header.type = PK_ATOMTY_SYMBOL;
    result->var = &PK_ATOM_UNDEFINED;
    result->fun = &PK_ATOM_UNDEFINED;
    result->name = name;
    result->props = PK_HASHMAP_EMPTY;

    pk_hashmap_insert(lisp, &lisp->symbolizer, (PKAtom *)name, (PKAtom *)result, PK_HASHMAP_INSERT_NORMAL);

    pk_atom_set_immortal((PKAtom *)result);
    pk_atom_set_immortal((PKAtom *)name);
    
    return result;
}

PKAtomSymbol *pk_atom_symbol_special_form(Pocket lisp, PKStr symbol, PKStr doc) {
    PKAtomSymbol *result = pk_atom_symbol(lisp, symbol);
    PKAtomString *string_doc = pk_atom_string(lisp, doc);
    PKAtomObject *marker = pk_atom_object_ref(lisp, lisp->cache.special_form_marker, NULL, NULL);
    pk_env_set(lisp, PK_ENV_FUN, result, (PKAtom *)marker);
    pk_atom_object_put(lisp, marker, (PKAtom *)lisp->cache.kw_doc, (PKAtom *)string_doc);
    return result;
}
    
PKAtomString *pk_atom_symbol_to_string(Pocket lisp, PKAtomSymbol *symbol) {
    (void)lisp;
    return symbol->name;
}

PKAtomKeyword *pk_atom_symbol_to_keyword(Pocket lisp, PKAtomSymbol *symbol) {
    return pk_atom_keyword(lisp, symbol->name->str);
}

PKAtom *pk_atom_symbol_put(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key, PKAtom *value) {
    return pk_atom_property_put(lisp, (PKAtom *)symbol, &symbol->props, key, value);
}

PKAtom *pk_atom_symbol_remove(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key) {
    return pk_atom_property_remove(lisp, &symbol->props, key);
}

PKAtom *pk_atom_symbol_get(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key) {
    return pk_atom_property_get(lisp, &symbol->props, key);
}

PKAtom *pk_atom_symbol_get_or(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key, PKAtom *or) {
    return pk_atom_property_get_or(lisp, &symbol->props, key, or);
}

bool pk_atom_symbol_is_property(Pocket lisp, PKAtomSymbol *symbol, PKAtom *key) {
    return pk_atom_property_is_property(lisp, &symbol->props, key);
}

PKAtom *pk_atom_symbol_to_plist(Pocket lisp, PKAtomSymbol *symbol) {
    return pk_atom_property_to_plist(lisp, &symbol->props);
}

PKAtom *pk_atom_symbol_put_plist(Pocket lisp, PKAtomSymbol *symbol, PKAtom *plist) {
    return pk_atom_property_put_plist(lisp, (PKAtom *)symbol, &symbol->props, plist);
}

PKAtom *pk_atom_symbol_put_alist(Pocket lisp, PKAtomSymbol *symbol, PKAtom *alist) {
    return pk_atom_property_put_alist(lisp, (PKAtom *)symbol, &symbol->props, alist);
}

PKAtom *pk_atom_symbol_to_alist(Pocket lisp, PKAtomSymbol *symbol) {
    return pk_atom_properties_to_alist(lisp, &symbol->props);
}

PKAtom *pk_atom_symbol_properties_clear(Pocket lisp, PKAtomSymbol *symbol) {
    return pk_atom_properties_clear(lisp, (PKAtom *)symbol, &symbol->props);
}

PKAtomSymbol *pk_atom_symbolc(Pocket lisp, const char *csymbol) {
    PKStr symbol = pk_str_from_cstr(lisp, csymbol);
    return pk_atom_symbol(lisp, symbol);
}

bool pk_atom_is_symbol(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_SYMBOL;
}

PKAtom *pk_atom_list_symbols(Pocket lisp) {
    PKAccum acc = pk_accum_new(lisp);

    for (PKPool *iter = lisp->pool; iter != NULL; iter = iter->next) {
        for (size_t i = 0; i < PK_POOL_MAX; ++i) {
            PKAtom *atom = &iter->e[i];
            if (pk_atom_is_symbol(atom)) {
                pk_accum_push(&acc, atom);
            }
        }
    }

    return acc.head;
}

bool pk_atom_symbol_cmp(PKAtomSymbol *symbol, PKStr comp) {
    return pk_str_eq(symbol->name->str, comp);
}

PKAtomSymbol *pk_atom_assert_symbol(Pocket lisp, PKAtom *atom) {
    if (!pk_atom_is_symbol(atom)) {
        pk_error_type(lisp, atom, PK_TYPE_SYMBOL);
    }
    return (PKAtomSymbol *)atom;
}
