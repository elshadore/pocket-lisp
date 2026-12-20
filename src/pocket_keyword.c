#include "pocket_internals.h"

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

PKAtomKeyword *pk_atom_keywordc(Pocket lisp, const char *ckeyword) {
    PKStr keyword = pk_str_from_cstr(lisp, ckeyword);
    return pk_atom_keyword(lisp, keyword);
}

bool pk_atom_keyword_is_opt(Pocket lisp, PKAtomKeyword *keyword) {
    return (keyword == lisp->cache.kw_opt) || (keyword == lisp->cache.kw_optional);
}

bool pk_atom_keyword_is_rest(Pocket lisp, PKAtomKeyword *keyword) {
    return keyword == lisp->cache.kw_rest;
}

bool pk_atom_keyword_is_key(Pocket lisp, PKAtomKeyword *keyword) {
    return keyword == lisp->cache.kw_key;
}

bool pk_atom_keyword_eq(Pocket lisp, PKAtomKeyword *lhs, PKAtomKeyword *rhs) {
    return pk_atom_string_eq(lisp, lhs->name, rhs->name);
}

bool pk_atom_keyword_cmp(PKAtomKeyword *keyword, PKStr comp) {
    return pk_str_eq(keyword->name->str, comp);
}

PKAtomString *pk_atom_keyword_to_string(Pocket lisp, PKAtomKeyword *keyword) {
    (void)lisp;
    return keyword->name;
}

PKAtomSymbol *pk_atom_keyword_to_symbol(Pocket lisp, PKAtomKeyword *keyword) {
    return pk_atom_symbol(lisp, keyword->name->str);
}

bool pk_atom_is_keyword(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_KEYWORD;
}

PKAtomKeyword *pk_atom_assert_keyword(Pocket lisp, PKAtom *atom) {
    if (!pk_atom_is_keyword(atom)) {
        pk_error_type(lisp, atom, PK_TYPE_KEYWORD);
    }
    return (PKAtomKeyword *)atom;
}

void pk_stack_op_keywords(Pocket lisp, PKAtom *descriptor) {
    PKAtom *args = pk_stack_head_pop(lisp);

    PKAtom *iter = descriptor;
    while (pk_atom_is_cons(iter)) {
        PKAtomKeyword *key = pk_atom_assert_keyword(lisp, iter->cons.car);
        (void)key;
        PKAtomCons *pair = pk_atom_assert_cons(lisp, iter->cons.cdr);
        PKAtomSymbol *symbol = pk_atom_assert_symbol(lisp, pair->car);
        (void)pk_env_let(lisp, PK_ENV_VAR, symbol, &PK_ATOM_NIL, NULL);
        iter = pair->cdr;
    }

    iter = args;
    while (pk_atom_is_cons(iter)) {
        PKAtom *key_atom = iter->cons.car;
        if (!pk_atom_is_keyword(key_atom)) {
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("keyword argument must be a keyword, got "));
            pk_writer_atom_with_error_rules(lisp, key_atom);
            pk_error_writer(lisp);
            return;
        }

        PKAtomKeyword *key = (PKAtomKeyword *)key_atom;
        PKAtomSymbol *symbol = NULL;
        PKAtom *d = descriptor;
        while (pk_atom_is_cons(d)) {
            PKAtomKeyword *dkey = (PKAtomKeyword *)d->cons.car;
            PKAtomCons *pair = (PKAtomCons *)d->cons.cdr;
            if (pk_atom_keyword_eq(lisp, key, dkey)) {
                symbol = (PKAtomSymbol *)pair->car;
                break;
            }
            d = pair->cdr;
        }

        if (symbol == NULL) {
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("unknown keyword argument: "));
            pk_writer_atom_with_error_rules(lisp, key_atom);
            pk_error_writer(lisp);
            return;
        }

        PKAtom *value_cell = iter->cons.cdr;
        if (!pk_atom_is_cons(value_cell)) {
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("keyword argument requires a value: "));
            pk_writer_atom_with_error_rules(lisp, key_atom);
            pk_error_writer(lisp);
            return;
        }

        (void)pk_env_set(lisp, PK_ENV_VAR, symbol, value_cell->cons.car);
        iter = value_cell->cons.cdr;
    }

    if (!pk_atom_is_nil(iter)) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("malformed keyword argument list: "));
        pk_writer_atom_with_error_rules(lisp, iter);
        pk_error_writer(lisp);
    }
}
