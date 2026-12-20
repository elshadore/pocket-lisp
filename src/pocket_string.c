#include "pocket_internals.h"

PKAtomString *pk_atom_string_nomemcpy(Pocket lisp, PKStr string, PKAtomString *master, pk_u8 slice) {
    if (string.length == 0) {
        return &PK_ATOM_EMPTY_STRING;
    }

    PKAtomString *result = (PKAtomString *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_STRING;
    result->slice = slice;
    result->master = master;
    result->str = string;
    
    return result;
}

PKAtomString *pk_atom_string(Pocket lisp, PKStr string) {
    if (string.length == 0) {
        return &PK_ATOM_EMPTY_STRING;
    }

    if (string.length == 1) {
        pk_u8 c = (pk_u8)string.c[0];
        if (c < PK_ATOM_STRING_CACHE_LENGTH) {
            return &PK_ATOM_STRING_CACHE[c];
        }
    }

    if (pk_str_utf8_is_valid(lisp, string)) {
        PKStr dupe = pk_str_dupe(lisp, string);
        return pk_atom_string_nomemcpy(lisp, dupe, NULL, PK_FALSE);
    } else {
        size_t save = pk_writer_save(lisp);
        pk_writer_string_utf8(lisp, string);
        PKStr dupe = pk_str_dupe(lisp, pk_writer_str_from(lisp, save));
        PKAtomString *result = pk_atom_string_nomemcpy(lisp, dupe, NULL, PK_FALSE);
        pk_writer_restore(lisp, save);
        return result;
    }
}

PKAtomString *pk_atom_string_char(Pocket lisp, char c) {
    PKStr str = (PKStr) {
        .c = &c,
        .length = 1,
    };
    return pk_atom_string(lisp, str);
}

PKAtomString *pk_atom_string_alloc(Pocket lisp, size_t length) {
    if (length == 0) {
        return &PK_ATOM_EMPTY_STRING;
    }

    PKStr buffer = pk_str_alloc(lisp, length);
    
    return pk_atom_string_nomemcpy(lisp, buffer, NULL, PK_FALSE);
}

PKAtomString *pk_atom_stringc(Pocket lisp, const char *cstring) {
    PKStr string = pk_str_from_cstr(lisp, cstring);
    return pk_atom_string(lisp, string);
}

PKAtomString *pk_atom_string_cat(Pocket lisp, PKAtoms atoms) {
    pk_writer_reset(lisp);
    
    for (size_t i = 0; i < atoms.length; ++i) {
        PKAtomString *string = pk_atom_assert_string(lisp, atoms.e[i]);
        pk_writer_string(lisp, string->str);
    }
    
    PKAtomString *result = pk_atom_string(lisp, pk_writer_str(lisp));
    pk_writer_reset(lisp);
    return result;
}

PKAtomString *pk_atom_string_reverse(Pocket lisp, PKStr input) {
    PKStr dupe = pk_str_dupe(lisp, input);
    pk_str_reverse_mut(dupe);
    return pk_atom_string_nomemcpy(lisp, dupe, NULL, PK_FALSE);
}

PKAtomString *pk_atom_string_slice_bytes(Pocket lisp, PKAtomString *string, size_t from, size_t to) {
    if (from >= to) {
        return &PK_ATOM_EMPTY_STRING;
    }
    PKStr slice = (PKStr) {
        .c = string->str.c + from,
        .length = to - from,
    };
    if (slice.length == 1) {
        return pk_atom_string_char(lisp, slice.c[0]);
    }
    return pk_atom_string_nomemcpy(lisp, slice, string, PK_TRUE);
}

PKAtomString *pk_atom_string_slice(Pocket lisp, PKAtomString *string, size_t from, size_t to) {
    PKStr str = string->str;
    size_t length = pk_str_utf8_count(str);
    PKSliceOrient orient = pk_slice_orient(length, from, to);
    if (orient.out_of_bounds) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("slice indexing out of bounds, from: "));
        pk_writer_size_t(lisp, from);
        pk_writer_string(lisp, pk_str(", to: "));
        pk_writer_size_t(lisp, to);
        pk_writer_string(lisp, pk_str(", length: "));
        pk_writer_size_t(lisp, length);
        pk_error_writer(lisp);
        return &PK_ATOM_EMPTY_STRING;
    }
    if (orient.from == orient.to) {
        return &PK_ATOM_EMPTY_STRING;
    }
    size_t byte_from = pk_str_utf8_offset(str, orient.from);
    size_t byte_to = pk_str_utf8_offset(str, orient.to);
    if (orient.reverse) {
        PKStr slice = (PKStr) {
            .c = str.c + byte_from,
            .length = byte_to - byte_from,
        };
        return pk_atom_string_reverse(lisp, slice);
    }
    return pk_atom_string_slice_bytes(lisp, string, byte_from, byte_to);
}

PKAtom *pk_atom_string_split(Pocket lisp, PKAtomString *string, PKAtomString *pattern, bool trim) {
    PKStr source = string->str;
    PKStr sep = pattern->str;
    if (sep.length == 0) {
        return (PKAtom *)pk_atom_list1(lisp, (PKAtom *)string);
    }

    PKAccum acc = pk_accum_new(lisp);
    size_t start = 0;
    size_t i = 0;

    while (i + sep.length <= source.length) {
        PKStr window = {
            .c = source.c + i,
            .length = sep.length,
        };
        if (pk_str_eq(window, sep)) {
            if (!trim || i > start) {
                pk_accum_push(&acc, (PKAtom *)pk_atom_string_slice_bytes(lisp, string, start, i));
            }
            i += sep.length;
            start = i;
        } else {
            ++i;
        }
    }

    if (!trim || start < source.length) {
        pk_accum_push(&acc, (PKAtom *)pk_atom_string_slice_bytes(lisp, string, start, source.length));
    }

    return acc.head;
}

PKAtomString *pk_atom_string_el(Pocket lisp, PKAtomString *string, size_t index) {
    size_t length = pk_str_utf8_count(string->str);
    if (index >= length) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("index: "));
        pk_writer_size_t(lisp, index);
        pk_writer_string(lisp, pk_str(", longer than the string length: "));
        pk_writer_size_t(lisp, length);
        pk_error_writer(lisp);
        return &PK_ATOM_EMPTY_STRING;
    }
    size_t offset = pk_str_utf8_offset(string->str, index);
    size_t seq = 0;
    (void)pk_str_utf8_decode(string->str, offset, &seq);
    PKStr str = (PKStr) {
        .c = string->str.c + offset,
        .length = seq,
    };
    return pk_atom_string(lisp, str);
}

bool pk_codepoint_is_digit(pk_u32 c) {
    return c <= 0x7F && pk_char_is_digit((char)c);
}

bool pk_codepoint_is_alphabet(pk_u32 c) {
    return c <= 0x7F && pk_char_is_alphabet((char)c);
}

bool pk_codepoint_is_whitespace(pk_u32 c) {
    return c <= 0x7F && pk_char_is_whitespace((char)c);
}

bool pk_char_is_alphanumeric(pk_u32 c) {
    return pk_codepoint_is_alphabet(c) || pk_codepoint_is_digit(c);
}

bool pk_char_is_graphic(pk_u32 c) {
    return (c >= 0x21) && (c <= 0x7e);
}

PKAtomString *pk_atom_string_make(Pocket lisp, size_t count, PKAtomString *fill) {
    pk_writer_reset(lisp);

    for (size_t i = 0; i < count; ++i) {
        pk_writer_string(lisp, fill->str);
    }

    PKAtomString *result = pk_atom_string(lisp, pk_writer_str(lisp));
    pk_writer_reset(lisp);
    return result;
}

bool pk_atom_string_is_numeric(PKAtomString *string) {
    return pk_str_char_predicate(string->str, pk_codepoint_is_digit);
}

bool pk_atom_string_is_alphabetic(PKAtomString *string) {
    return pk_str_char_predicate(string->str, pk_codepoint_is_alphabet);
}

bool pk_atom_string_is_whitespace(PKAtomString *string) {
    return pk_str_char_predicate(string->str, pk_codepoint_is_whitespace);
}

bool pk_atom_string_is_alphanumeric(PKAtomString *string) {
    return pk_str_char_predicate(string->str, pk_char_is_alphanumeric);
}

bool pk_atom_string_is_graphic(PKAtomString *string) {
    return pk_str_char_predicate(string->str, pk_char_is_graphic);
}

bool pk_atom_string_is_upcase(PKAtomString *string) {
    return pk_str_char_predicate(string->str, pk_char_is_upcase);
}

bool pk_atom_string_is_downcase(PKAtomString *string) {
    return pk_str_char_predicate(string->str, pk_char_is_downcase);
}

PKAtomString *pk_atom_string_upcase(Pocket lisp, PKAtomString *string) {
    size_t save = pk_writer_save(lisp);
    size_t i = 0;
    while (i < string->str.length) {
        size_t seq = 0;
        pk_u32 c = pk_str_utf8_decode(string->str, i, &seq);
        pk_writer_codepoint(lisp, pk_char_to_upcase(c));
        i += seq;
    }
    PKAtomString *result = pk_atom_string(lisp, pk_writer_str_from(lisp, save));
    pk_writer_restore(lisp, save);
    return result;
}

PKAtomString *pk_atom_string_downcase(Pocket lisp, PKAtomString *string) {
    size_t save = pk_writer_save(lisp);
    size_t i = 0;
    while (i < string->str.length) {
        size_t seq = 0;
        pk_u32 c = pk_str_utf8_decode(string->str, i, &seq);
        pk_writer_codepoint(lisp, pk_char_to_downcase(c));
        i += seq;
    }
    PKAtomString *result = pk_atom_string(lisp, pk_writer_str_from(lisp, save));
    pk_writer_restore(lisp, save);
    return result;
}

PKAtomString *pk_atom_string_map(Pocket lisp, PKAtomString *string, PKAtom *function) {
    pk_frame_push(lisp, &PK_ATOM_NIL, &PK_ATOM_NIL, 0);

    size_t i = 0;
    while (i < string->str.length) {
        size_t seq = 0;
        (void)pk_str_utf8_decode(string->str, i, &seq);
        PKStr slice = (PKStr) {
            .c = string->str.c + i,
            .length = seq,
        };
        PKAtomString *character = pk_atom_string(lisp, slice);
        i += seq;
        pk_stack_push(lisp, (PKAtom *)character);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 1);
        PKAtom *result = pk_stack_head(lisp);
        PKAtomString *mapped = pk_generic_to_string(lisp, result);
        (void)pk_stack_set(lisp, -1, (PKAtom *)mapped);
    }

    PKAtomString *result = pk_atom_string_cat(lisp, pk_stack_slice(lisp));
    pk_frame_unwind(lisp);
    return result;
}

PKAtomString *pk_atom_string_filter(Pocket lisp, PKAtomString *string, PKAtom *function) {
    pk_frame_push(lisp, &PK_ATOM_NIL, &PK_ATOM_NIL, 0);

    size_t i = 0;
    while (i < string->str.length) {
        size_t seq = 0;
        (void)pk_str_utf8_decode(string->str, i, &seq);
        PKStr slice = (PKStr) {
            .c = string->str.c + i,
            .length = seq,
        };
        PKAtomString *character = pk_atom_string(lisp, slice);
        i += seq;
        pk_stack_push(lisp, (PKAtom *)character);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 1);
        PKAtom *result = pk_stack_head_pop(lisp);
        if (pk_atom_is_true(result)) {
            pk_stack_push(lisp, (PKAtom *)character);
        }
    }

    PKAtomString *result = pk_atom_string_cat(lisp, pk_stack_slice(lisp));
    pk_frame_unwind(lisp);
    return result;
}

PKAtom *pk_atom_string_reduce(Pocket lisp, PKAtomString *string, PKAtom *function, PKAtom *init) {
    PKAtom *reducer = init;
    pk_stack_push(lisp, reducer);
    size_t i = 0;
    while (i < string->str.length) {
        size_t seq = 0;
        (void)pk_str_utf8_decode(string->str, i, &seq);
        PKStr slice = (PKStr) {
            .c = string->str.c + i,
            .length = seq,
        };
        PKAtomString *character = pk_atom_string(lisp, slice);
        i += seq;
        pk_stack_push(lisp, reducer);
        pk_stack_push(lisp, (PKAtom *)character);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 2);
        reducer = pk_stack_head_pop(lisp);
        pk_stack_set(lisp, -1, reducer);
    }
    pk_stack_pop(lisp);
    return reducer;
}

size_t pk_atom_string_length(Pocket lisp, PKAtomString *string) {
    (void)lisp;
    return pk_str_utf8_count(string->str);
}

bool pk_atom_is_character(PKAtom *atom) {
    if (pk_atom_is_string(atom)) {
        return pk_str_utf8_count(atom->string.str) == 1;
    } else {
        return false;
    }
}

bool pk_atom_is_string(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_STRING;
}

bool pk_atom_string_eq(Pocket lisp, PKAtomString *lhs, PKAtomString *rhs) {
    (void)lisp;
    return pk_str_eq(lhs->str, rhs->str);
}

PKAtomSymbol *pk_atom_string_to_symbol(Pocket lisp, PKAtomString *string) {
    return pk_atom_symbol(lisp, string->str);
}

PKAtomKeyword *pk_atom_string_to_keyword(Pocket lisp, PKAtomString *string) {
    return pk_atom_keyword(lisp, string->str);
}

PKAtomBlob *pk_atom_string_to_bytes(Pocket lisp, PKAtomString *string) {
    return pk_atom_blob(lisp, (PKBlob) {
        .e = (pk_u8 *)string->str.c,
        .length = string->str.length,
    });
}

PKAtomString *pk_atom_assert_string(Pocket lisp, PKAtom *atom) {
    if (!pk_atom_is_string(atom)) {
        pk_error_type(lisp, atom, PK_TYPE_STRING);
    }
    return (PKAtomString *)atom;
}

PKAtomString *pk_atom_assert_string_nil_is_empty(Pocket lisp, PKAtom *atom) {
    if (pk_atom_is_nil(atom)) {
        return &PK_ATOM_EMPTY_STRING;
    } else {
        return pk_atom_assert_string(lisp, atom);
    }
}

bool pk_atom_string_cmp(PKAtomString *string, PKStr comp) {
    return pk_str_eq(string->str, comp);
}
