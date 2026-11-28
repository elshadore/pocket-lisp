#include "pocket_internals.h"

PKAtomKeyword *pk_atom_symbol_to_keyword(Pocket lisp, PKAtomSymbol *symbol) {
    return pk_atom_keyword(lisp, symbol->name->str);
}

PKAtomString *pk_atom_keyword_to_string(Pocket lisp, PKAtomKeyword *keyword) {
    (void)lisp;
    return keyword->name;
}

PKAtomSymbol *pk_atom_keyword_to_symbol(Pocket lisp, PKAtomKeyword *keyword) {
    return pk_atom_symbol(lisp, keyword->name->str);
}

PKAtomKeyword *pk_atom_keyword(Pocket lisp, PKStr keyword) {
    PKAtom *interned = pk_hashmap_get_str(lisp, &lisp->keywordizer, keyword);
    if (!pk_atom_is_undefined(interned)) {
        return (PKAtomKeyword *)interned;
    }

    PKAtomKeyword *result = (PKAtomKeyword *)pk_atom_alloc(lisp);

    PKAtomString *name = pk_atom_string(lisp, keyword);

    result->header.type = PK_ATOMTY_KEYWORD;
    result->name = name;

    pk_hashmap_insert(lisp, &lisp->keywordizer, (PKAtom *)name, (PKAtom *)result, PK_HASHMAP_INSERT_NORMAL);

    pk_atom_set_immortal((PKAtom *)result);
    pk_atom_set_immortal((PKAtom *)name);

    return result;
}

PKAtomKeyword *pk_atom_keywordc(Pocket lisp, char *ckeyword) {
    PKStr keyword = pk_str_from_cstr(ckeyword);
    return pk_atom_keyword(lisp, keyword);
}

bool pk_atom_keyword_is_opt(PKAtomKeyword *keyword) {
    return pk_atom_keyword_cmp(keyword, pk_str("opt")) || pk_atom_keyword_cmp(keyword, pk_str("optional"));
}

bool pk_atom_keyword_is_rest(PKAtomKeyword *keyword) {
    return pk_atom_keyword_cmp(keyword, pk_str("rest"));
}

bool pk_atom_is_keyword(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_KEYWORD;
}

bool pk_atom_keyword_eq(Pocket lisp, PKAtomKeyword *lhs, PKAtomKeyword *rhs) {
    return pk_atom_string_eq(lisp, lhs->name, rhs->name);
}

bool pk_atom_keyword_cmp(PKAtomKeyword *keyword, PKStr comp) {
    return pk_str_eq(keyword->name->str, comp);
}

PKAtomKeyword *pk_atom_assert_keyword(Pocket lisp, PKAtom *atom) {
    if (!pk_atom_is_keyword(atom)) {
        pk_error_type(lisp, atom, PK_TYPE_KEYWORD);
    }
    return (PKAtomKeyword *)atom;
}
