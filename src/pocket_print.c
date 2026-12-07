#include "pocket_internals.h"

void pk_internal_print(Pocket lisp, PKStr print) {
    (void)lisp;
    fprintf(stderr, "%.*s\n", (int)print.length, print.c);
    fflush(stderr);
}

void pk_internal_puts(Pocket lisp, PKStr print) {
    (void)lisp;
    fprintf(stderr, "%.*s", (int)print.length, print.c);
    fflush(stderr);
}

void pk_atom_print(Pocket lisp, PKAtom *atom) {
    pk_writer_reset(lisp);
    pk_writer_atom_with_user_rules(lisp, atom);
    pk_internal_print(lisp, pk_writer_str(lisp));
    pk_writer_reset(lisp);
}

void pk_atom_princ(Pocket lisp, PKAtom *atom) {
    if (pk_atom_is_string(atom)) {
        PKAtomString *string = (PKAtomString *)atom;
        pk_internal_print(lisp, string->str);
        return;
    }

    pk_writer_reset(lisp);
    pk_writer_atom_with_user_rules(lisp, atom);
    pk_internal_print(lisp, pk_writer_str(lisp));
    pk_writer_reset(lisp);
}

void pk_atom_puts(Pocket lisp, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_STRING: {
            PKAtomString *string = (PKAtomString *)atom;
            pk_internal_puts(lisp, string->str);
            break;
        }
        case PK_ATOMTY_BLOB: {
            PKAtomBlob *blob = (PKAtomBlob *)atom;
            pk_internal_puts(lisp, pk_blob_to_str(blob->bytes));
            break;
        }
        default: {
            pk_error_type2(lisp, atom, PK_TYPE_STRING, PK_TYPE_BLOB);
            break;
        }
    }
}

void pk_atom_puts_many(Pocket lisp, PKAtoms atoms) {
    for (pk_u32 i = 0; i < atoms.length; ++i) {
        pk_atom_puts(lisp, atoms.e[i]);
    }
}
    
PKAtomString *pk_atom_format(Pocket lisp, PKAtom *atom) {
    pk_writer_reset(lisp);
    pk_writer_atom_with_user_rules(lisp, atom);
    pk_internal_puts(lisp, pk_writer_str(lisp));
    PKAtomString *result = pk_atom_string(lisp, pk_writer_str(lisp));
    pk_writer_reset(lisp);
    return result;
}

void pk_atom_pp(Pocket lisp, PKAtom *atom) {
    pk_writer_reset(lisp);
    pk_writer_atom_with_pretty_rules(lisp, atom);
    pk_internal_print(lisp, pk_writer_str(lisp));
    pk_writer_reset(lisp);
}

PKAtomString *pk_atom_pp_string(Pocket lisp, PKAtom *atom) {
    pk_writer_reset(lisp);
    pk_writer_atom_with_pretty_rules(lisp, atom);
    PKAtomString *result = pk_atom_string(lisp, pk_writer_str(lisp));
    pk_writer_reset(lisp);
    return result;
}
