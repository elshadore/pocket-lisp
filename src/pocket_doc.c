#include "pocket_internals.h"

PKAtom *pk_doc_put(Pocket lisp, PKAtom *object, PKAtom *doc) {
    PKAtomSymbol *key = pk_atom_symbolc(lisp, "doc");
    (void)pk_generic_property_put(lisp, object, (PKAtom *)key, doc);
    return doc;
}

PKAtom *pk_doc_get(Pocket lisp, PKAtom *object) {
    PKAtomSymbol *key = pk_atom_symbolc(lisp, "doc");
    return pk_generic_property_get_or(lisp, object, (PKAtom *)key, &PK_ATOM_NIL);
}

PKAtom *pk_doc_env_put(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol, PKAtom *doc) {
    if (env == PK_ENV_VAR) {
        return pk_doc_put(lisp, (PKAtom *)symbol, doc);
    } else {
        PKAtom *fun = pk_env_fetch(lisp, PK_ENV_FUN, symbol);
        return pk_doc_put(lisp, fun, doc);
    }
}

PKAtom *pk_doc_env_get(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol) {
    if (env == PK_ENV_VAR) {
        return pk_doc_get(lisp, (PKAtom *)symbol);
    } else {
        PKAtom *fun = pk_env_fetch_or(lisp, PK_ENV_FUN, symbol, &PK_ATOM_NIL);
        if (pk_atom_is_nil(fun)) {
            return &PK_ATOM_NIL;
        }
        return pk_doc_get(lisp, fun);
    }
}
