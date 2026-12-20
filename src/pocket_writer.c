#include "pocket_internals.h"

void pk_writer_expand(Pocket lisp, size_t needed) {
    size_t new_count = lisp->writer.count + needed;
    if (new_count > lisp->writer.capacity) {
        size_t new_capacity = pk_grow_capacity(lisp, lisp->writer.capacity, 128);
        while (new_capacity < new_count) {
            new_capacity *= 2;
        }
        pk_u8 *new_e = pk_realloc(lisp, lisp->writer.e, lisp->writer.capacity * sizeof(pk_u8), new_capacity * sizeof(pk_u8));
        lisp->writer.e = new_e;
        lisp->writer.capacity = new_capacity;
    }
}
    
void pk_writer_reset(Pocket lisp) {
    lisp->writer.count = 0;
}

size_t pk_writer_save(Pocket lisp) {
    return lisp->writer.count;
}

void pk_writer_restore(Pocket lisp, size_t save) {
    lisp->writer.count = save;
}

void pk_writer_destroy(Pocket lisp) {
    pk_free(lisp, lisp->writer.e, lisp->writer.capacity * sizeof(pk_u8));
    lisp->writer = PK_WRITER_EMPTY;
}

void pk_writer_raw_byte(Pocket lisp, pk_u8 byte) {
    pk_writer_expand(lisp, 1);
    lisp->writer.e[lisp->writer.count++] = byte;
}

void pk_writer_raw_u32(Pocket lisp, pk_u32 value) {
    pk_writer_raw_byte(lisp, (pk_u8)(value & 0xFF));
    pk_writer_raw_byte(lisp, (pk_u8)((value >> 8) & 0xFF));
    pk_writer_raw_byte(lisp, (pk_u8)((value >> 16) & 0xFF));
    pk_writer_raw_byte(lisp, (pk_u8)((value >> 24) & 0xFF));
}

void pk_writer_char(Pocket lisp, char c) {
    pk_writer_raw_byte(lisp, (pk_u8)c);
}

void pk_writer_bytes(Pocket lisp, PKBlob bytes) {
    if (bytes.length == 0) {
        return;
    }
    pk_writer_expand(lisp, bytes.length);
    memcpy(lisp->writer.e + lisp->writer.count, bytes.e, bytes.length);
    lisp->writer.count += bytes.length;
}

void pk_writer_string(Pocket lisp, PKStr string) {
    pk_writer_bytes(lisp, (PKBlob) {
        .e = (pk_u8 *)string.c,
        .length = string.length,
    });
}

void pk_writer_string_utf8(Pocket lisp, PKStr string) {
    size_t i = 0;

    while (i < string.length) {
        size_t length = pk_str_utf8_sequence(string, i);

        if (length == 0) {
            pk_writer_string(lisp, pk_str("\xEF\xBF\xBD"));
            i += 1;
        } else {
            pk_writer_bytes(lisp, (PKBlob) {
                .e = (pk_u8 *)string.c + i,
                .length = length,
            });
            i += length;
        }
    }
}

void pk_writer_codepoint(Pocket lisp, pk_u32 codepoint) {
    if (codepoint > 0x10FFFF || (codepoint >= 0xD800 && codepoint <= 0xDFFF)) {
        codepoint = 0xFFFD;
    }
    if (codepoint <= 0x7F) {
        pk_writer_raw_byte(lisp, (pk_u8)codepoint);
    } else if (codepoint <= 0x7FF) {
        pk_writer_raw_byte(lisp, (pk_u8)(0xC0 | (codepoint >> 6)));
        pk_writer_raw_byte(lisp, (pk_u8)(0x80 | (codepoint & 0x3F)));
    } else if (codepoint <= 0xFFFF) {
        pk_writer_raw_byte(lisp, (pk_u8)(0xE0 | (codepoint >> 12)));
        pk_writer_raw_byte(lisp, (pk_u8)(0x80 | ((codepoint >> 6) & 0x3F)));
        pk_writer_raw_byte(lisp, (pk_u8)(0x80 | (codepoint & 0x3F)));
    } else {
        pk_writer_raw_byte(lisp, (pk_u8)(0xF0 | (codepoint >> 18)));
        pk_writer_raw_byte(lisp, (pk_u8)(0x80 | ((codepoint >> 12) & 0x3F)));
        pk_writer_raw_byte(lisp, (pk_u8)(0x80 | ((codepoint >> 6) & 0x3F)));
        pk_writer_raw_byte(lisp, (pk_u8)(0x80 | (codepoint & 0x3F)));
    }
}

void pk_writer_cstr(Pocket lisp, const char *cstr) {
    size_t length = pk_size_t_to_u32(lisp, strlen(cstr));
    pk_writer_string(lisp, (PKStr) {
        .c = (char *)cstr,
        .length = length,
    });
}

void pk_writer_string_escaped(Pocket lisp, PKStr string) {
    for (size_t i = 0; i < string.length; ++i) {
        char c = string.c[i];
        switch (c) {
            case '"': {
                pk_writer_string(lisp, pk_str("\\\""));
                break;
            }
            case '\\': {
                pk_writer_string(lisp, pk_str("\\\\"));
                break;
            }
            case '\n': {
                pk_writer_string(lisp, pk_str("\\n"));
                break;
            }
            case '\t': {
                pk_writer_string(lisp, pk_str("\\t"));
                break;
            }
            case '\r': {
                pk_writer_string(lisp, pk_str("\\r"));
                break;
            }
            default: {
                pk_writer_char(lisp, c);
                break;
            }
        }
    }
}

void pk_writer_vfmt(Pocket lisp, const char *fmt, va_list args) {
    va_list measure;

    va_copy(measure, args);
    size_t length = (size_t)vsnprintf(NULL, 0, fmt, measure);
    va_end(measure);

    pk_writer_expand(lisp, length + 1);

    (void)vsnprintf((char *)lisp->writer.e + lisp->writer.count, length + 1, fmt, args);

    lisp->writer.count += length;
}

PK_PRINTF_FMT(2, 3) void pk_writer_fmt(Pocket lisp, const char *fmt, ...) {
    va_list args;

    va_start(args, fmt);
    pk_writer_vfmt(lisp, fmt, args);
    va_end(args);
}

unsigned int pk_writer_int_sign(Pocket lisp, int integer) {
    if (integer < 0) {
        pk_writer_char(lisp, '-');
        return (unsigned int)-integer;
    } else {
        return (unsigned int)integer;
    }
}

void pk_writer_int(Pocket lisp, int integer) {
    unsigned int dec = pk_writer_int_sign(lisp, integer);
    size_t save = pk_writer_save(lisp);
    
    do {
        int digit = dec % 10;
        pk_writer_char(lisp, pk_char_from_digit((pk_u8)digit));
        
    } while ((dec /= 10) > 0);

    PKStr str = (PKStr){
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
    pk_str_reverse_mut(str);
}

void pk_writer_size_t(Pocket lisp, size_t number) {
    size_t save = lisp->writer.count;
    size_t dec = number;
    
    do {
        size_t digit = dec % 10;
        pk_writer_char(lisp, pk_char_from_digit((pk_u8)digit));
    } while ((dec /= 10) > 0);

    PKStr str = (PKStr){
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
    pk_str_reverse_mut(str);
}

void pk_writer_float(Pocket lisp, float value) {
    pk_writer_fmt(lisp, "%f", value);
}

void pk_writer_int_hex(Pocket lisp, int integer) {
    unsigned int dec = pk_writer_int_sign(lisp, integer);
    pk_writer_string(lisp, pk_str("0x"));
    size_t save = lisp->writer.count;

    do {
        unsigned int digit = dec % 16;
        pk_writer_char(lisp, pk_char_from_hex((pk_u8)digit));
    } while ((dec /= 16) > 0);

    PKStr str = (PKStr){
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
    pk_str_reverse_mut(str);
}

void pk_writer_int_octal(Pocket lisp, int integer) {
    unsigned int dec = pk_writer_int_sign(lisp, integer);
    pk_writer_string(lisp, pk_str("0o"));
    size_t save = lisp->writer.count;

    do {
        unsigned int digit = dec % 8;
        pk_writer_char(lisp, pk_char_from_digit((pk_u8)digit));
    } while ((dec /= 8) > 0);

    PKStr str = (PKStr){
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
    pk_str_reverse_mut(str);
}

void pk_writer_int_binary(Pocket lisp, int integer) {
    unsigned int dec = pk_writer_int_sign(lisp, integer);
    pk_writer_string(lisp, pk_str("0b"));
    size_t save = lisp->writer.count;

    do {
        unsigned int digit = dec % 2;
        pk_writer_char(lisp, pk_char_from_digit((pk_u8)digit));
    } while ((dec /= 2) > 0);

    PKStr str = (PKStr){
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
    pk_str_reverse_mut(str);
}

void pk_writer_byte(Pocket lisp, pk_u8 byte) {
    size_t save = lisp->writer.count;
    size_t dec = byte;

    do {
        size_t digit = dec % 10;
        pk_writer_char(lisp, pk_char_from_digit((pk_u8)digit));
    } while ((dec /= 10) > 0);

    PKStr str = (PKStr){
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
    pk_str_reverse_mut(str);
}

void pk_writer_byte_hex(Pocket lisp, pk_u8 byte) {
    size_t dec = byte;
    pk_writer_string(lisp, pk_str("0x"));
    size_t save = lisp->writer.count;

    do {
        size_t digit = dec % 16;
        pk_writer_char(lisp, pk_char_from_hex((pk_u8)digit));
    } while ((dec /= 16) > 0);

    PKStr str = (PKStr){
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
    pk_str_reverse_mut(str);
}

void pk_writer_byte_octal(Pocket lisp, pk_u8 byte) {
    size_t dec = byte;
    pk_writer_string(lisp, pk_str("0o"));
    size_t save = lisp->writer.count;

    do {
        size_t digit = dec % 8;
        pk_writer_char(lisp, pk_char_from_digit((pk_u8)digit));
    } while ((dec /= 8) > 0);

    PKStr str = (PKStr){
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
    pk_str_reverse_mut(str);
}

void pk_writer_byte_binary(Pocket lisp, pk_u8 byte) {
    size_t dec = byte;
    pk_writer_string(lisp, pk_str("0b"));
    size_t save = lisp->writer.count;

    do {
        size_t digit = dec % 2;
        pk_writer_char(lisp, pk_char_from_digit((pk_u8)digit));
    } while ((dec /= 2) > 0);

    PKStr str = (PKStr){
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
    pk_str_reverse_mut(str);
}

void pk_writer_address(Pocket lisp, uintptr_t address) {
    pk_writer_string(lisp, pk_str("0x"));

    size_t length = sizeof(uintptr_t) * 2;
    for (size_t i = 0; i < length; ++i) {
        size_t index = length - i - 1;
        pk_u8 nibble = (pk_u8)((address >> (index * 4)) & 0xf);
        pk_writer_char(lisp, pk_char_from_hex(nibble));
    }
}

void pk_writer_newline(Pocket lisp) {
    pk_writer_char(lisp, '\n');
}

PKBlob pk_writer_slice(Pocket lisp) {
    return (PKBlob) {
        .e = lisp->writer.e,
        .length = lisp->writer.count
    };
}

PKBlob pk_writer_slice_from(Pocket lisp, size_t save) {
    return (PKBlob) {
        .e = lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
}

PKStr pk_writer_str(Pocket lisp) {
    return (PKStr) {
        .c = (char *)lisp->writer.e,
        .length = lisp->writer.count
    };
}

PKStr pk_writer_str_from(Pocket lisp, size_t save) {
    return (PKStr) {
        .c = (char *)lisp->writer.e + save,
        .length = lisp->writer.count - save
    };
}

void pk_writer_simple_object(Pocket lisp, void *obj, PKStr name) {
    pk_writer_string(lisp, pk_str("&<"));
    pk_writer_string(lisp, name);
    pk_writer_string(lisp, pk_str("::"));
    pk_writer_address(lisp, (size_t)(uintptr_t)obj);
    pk_writer_char(lisp, '>');
}

void pk_writer_atom_object_recursive(Pocket lisp, PKAtomObject *object) {
    PKAtomSymbol *type = object->type;
    pk_writer_string(lisp, pk_str("&<Object:"));
    pk_writer_symbol(lisp, type->name->str);
    pk_writer_string(lisp, pk_str("::"));
    pk_writer_address(lisp, (size_t)(uintptr_t)object);
    pk_writer_char(lisp, '>');
}

void pk_writer_atom_function(Pocket lisp, PKArity arity, PKHashmap *props, PK_WRITER_FLAGS flags) {
    pk_writer_string(lisp, pk_str("&<Function:"));
    pk_writer_size_t(lisp, arity.args);
    pk_writer_string(lisp, pk_str(":"));
    pk_writer_string(lisp, pk_ident_arity(arity.type));
    if (props->count > 0) {
        pk_writer_string(lisp, pk_str("::"));
        pk_writer_properties(lisp, props, flags);
    }
    pk_writer_char(lisp, '>');
}

void pk_writer_symbol(Pocket lisp, PKStr ident) {
    if (!pk_str_needs_bars(ident)) {
        pk_writer_string(lisp, ident);
        return;
    }
    
    pk_writer_char(lisp, '|');
    for (size_t i = 0; i < ident.length; ++i) {
        char c = ident.c[i];
        if (c == '|') {
            pk_writer_string(lisp, pk_str("\\|"));
        } else if (c == '\\') {
            pk_writer_string(lisp, pk_str("\\\\"));
        } else if (c == '\n') {
            pk_writer_string(lisp, pk_str("\\n"));
        } else {
            pk_writer_char(lisp, c);
        }
    }
    pk_writer_char(lisp, '|');
}

void pk_writer_atom_number(Pocket lisp, PKAtomNumber *number, PK_WRITER_FLAGS flags) {
    if (number->num.num_type != PK_NUMTY_INT) {
        pk_writer_float(lisp, number->num.as.f);
        return;
    }

    switch (flags & (PK_WRITER_FLAGS_HEX | PK_WRITER_FLAGS_OCT)) {
        case PK_WRITER_FLAGS_HEX: {
            pk_writer_int_hex(lisp, number->num.as.i);
            break;
        }
        case PK_WRITER_FLAGS_OCT: {
            pk_writer_int_octal(lisp, number->num.as.i);
            break;
        }
        case PK_WRITER_FLAGS_BINARY: {
            pk_writer_int_binary(lisp, number->num.as.i);
            break;
        }
        default: {
            pk_writer_int(lisp, number->num.as.i);
            break;
        }
    }
}

void pk_writer_atom_string(Pocket lisp, PKAtomString *string) {
    pk_writer_char(lisp, '"');
    pk_writer_string_escaped(lisp, string->str);
    pk_writer_char(lisp, '"');
}

void pk_writer_atom_symbol(Pocket lisp, PKAtomSymbol *symbol) {
    pk_writer_symbol(lisp, symbol->name->str);
}

void pk_writer_atom_keyword(Pocket lisp, PKAtomKeyword *keyword) {
    pk_writer_char(lisp, ':');
    pk_writer_symbol(lisp, keyword->name->str);
}

void pk_writer_atom_cons(Pocket lisp, PKAtomCons *cons, PK_WRITER_FLAGS flags) {
    PKAtom *atom = (PKAtom *)cons;
    pk_writer_char(lisp, '(');
    (void)pk_hashmap_insert(lisp, &lisp->cloner, atom, atom, PK_HASHMAP_INSERT_NORMAL);

    pk_writer_atom_recursive(lisp, cons->car, flags);

    PKAtom *iter = cons->cdr;
    bool cyclic = false;
    while (pk_atom_is_cons(iter)) {
        PKAtom *seen = pk_hashmap_get(lisp, &lisp->cloner, iter);
        if (!pk_atom_is_undefined(seen)) {
            pk_writer_char(lisp, ' ');
            cyclic = true;
            break;
        }
        (void)pk_hashmap_insert(lisp, &lisp->cloner, iter, iter, PK_HASHMAP_INSERT_NORMAL);
        pk_writer_char(lisp, ' ');
        pk_writer_atom_recursive(lisp, iter->cons.car, flags);
        iter = iter->cons.cdr;
    }
    if (cyclic) {
        pk_writer_simple_object(lisp, iter, pk_str("Cons"));
    } else if (!pk_atom_is_nil(iter)) {
        pk_writer_string(lisp, pk_str(" . "));
        pk_writer_atom_recursive(lisp, iter, flags);
    }

    pk_writer_char(lisp, ')');
}

void pk_writer_atom_blob(Pocket lisp, PKAtomBlob *blob, PK_WRITER_FLAGS flags) {
    PKBlob bytes = blob->bytes;
    pk_writer_char(lisp, '[');
    for (size_t i = 0; i < bytes.length; ++i) {
        if (i != 0) {
            pk_writer_char(lisp, ' ');
        }
        switch (flags & (PK_WRITER_FLAGS_HEX | PK_WRITER_FLAGS_OCT)) {
            case PK_WRITER_FLAGS_HEX: {
                pk_writer_int_hex(lisp, (int)bytes.e[i]);
                break;
            }
            case PK_WRITER_FLAGS_OCT: {
                pk_writer_int_octal(lisp, (int)bytes.e[i]);
                break;
            }
            case PK_WRITER_FLAGS_BINARY: {
                pk_writer_int_binary(lisp, (int)bytes.e[i]);
                break;
            }
            default: {
                pk_writer_byte(lisp, bytes.e[i]);
                break;
            }
        }
    }
    pk_writer_char(lisp, ']');
}

void pk_writer_atom_array(Pocket lisp, PKAtomArray *array, PK_WRITER_FLAGS flags) {
    PKAtom *atom = (PKAtom *)array;
    PKArray *atoms = &array->atoms;
    pk_writer_string(lisp, pk_str("&<Array::("));
    (void)pk_hashmap_insert(lisp, &lisp->cloner, atom, atom, PK_HASHMAP_INSERT_NORMAL);
    for (size_t i = 0; i < atoms->count; ++i) {
        if (i != 0) {
            pk_writer_char(lisp, ' ');
        }
        pk_writer_atom_recursive(lisp, atoms->e[i], flags);
    }
    pk_writer_string(lisp, pk_str(")>"));
}

void pk_writer_properties(Pocket lisp, PKHashmap *props, PK_WRITER_FLAGS flags) {
    pk_writer_char(lisp, '(');
    bool first = true;
    for (size_t i = 0; i < props->capacity; ++i) {
        PKHashmapSlot *slot = &props->e[i];
        if (slot->state == PK_HASHMAP_SLOT_OCCUPIED) {
            if (!first) {
                pk_writer_char(lisp, ' ');
            }
            pk_writer_atom_recursive(lisp, slot->key, flags);
            pk_writer_char(lisp, ' ');
            pk_writer_atom_recursive(lisp, slot->value, flags);
            first = false;
        }
    }
    pk_writer_char(lisp, ')');
}

void pk_writer_atom_object(Pocket lisp, PKAtomObject *object, PK_WRITER_FLAGS flags) {
    PKAtom *atom = (PKAtom *)object;
    (void)pk_hashmap_insert(lisp, &lisp->cloner, atom, atom, PK_HASHMAP_INSERT_NORMAL);
    
    PKAtomSymbol *type = object->type;
    PKHashmap *map = &object->props;
    
    pk_writer_string(lisp, pk_str("&<Object:"));
    pk_writer_symbol(lisp, type->name->str);
    
    if (map->count > 0) {
        pk_writer_string(lisp, pk_str("::"));
        pk_writer_properties(lisp, map, flags);
    }
    pk_writer_char(lisp, '>');
}

void pk_writer_write_atom(Pocket lisp, PKAtom *atom, PK_WRITER_FLAGS flags) {
    switch (atom->header.type) {
        case PK_ATOMTY_UNDEFINED: {
            pk_writer_string(lisp, pk_str("&<Undefined>"));
            break;
        }
        case PK_ATOMTY_NIL: {
            pk_writer_string(lisp, pk_str("nil"));
            break;
        }
        case PK_ATOMTY_TRUE: {
            pk_writer_string(lisp, pk_str("true"));
            break;
        }
        case PK_ATOMTY_NUMBER: {
            pk_writer_atom_number(lisp, &atom->number, flags);
            break;
        }
        case PK_ATOMTY_STRING: {
            pk_writer_atom_string(lisp, &atom->string);
            break;
        }
        case PK_ATOMTY_SYMBOL: {
            pk_writer_atom_symbol(lisp, (PKAtomSymbol *)atom);
            break;
        }
        case PK_ATOMTY_KEYWORD: {
            pk_writer_atom_keyword(lisp, &atom->keyword);
            break;
        }
        case PK_ATOMTY_CONS: {
            pk_writer_atom_cons(lisp, &atom->cons, flags);
            break;
        }
        case PK_ATOMTY_CFUN: {
            pk_writer_atom_function(lisp, atom->cfun.arity, &atom->cfun.props, flags);
            break;
        }
        case PK_ATOMTY_LFUN: {
            pk_writer_atom_function(lisp, atom->lfun.arity, &atom->lfun.props, flags);
            break;
        }
        case PK_ATOMTY_BLOB: {
            pk_writer_atom_blob(lisp, &atom->blob, flags);
            break;
        }
        case PK_ATOMTY_ARRAY: {
            pk_writer_atom_array(lisp, &atom->array, flags);
            break;
        }
        case PK_ATOMTY_OBJECT: {
            pk_writer_atom_object(lisp, &atom->object, flags);
            break;
        }
        case PK_ATOMTY_DESTROYED: {
            pk_writer_simple_object(lisp, atom, pk_str("Destroyed"));
            break;
        }
        default: {
            pk_writer_simple_object(lisp, atom, pk_str("Unknown"));
            break;
        }
    }
}

void pk_writer_atom_recursive(Pocket lisp, PKAtom *atom, PK_WRITER_FLAGS flags) {
    if (pk_atom_kind(atom) == PK_ATOMKIND_VALUE) {
        pk_writer_write_atom(lisp, atom, flags);
        return;
    }

    PKAtom *get = pk_hashmap_get(lisp, &lisp->cloner, atom);
    if (pk_atom_is_undefined(get)) {
        (void)pk_hashmap_insert(lisp, &lisp->cloner, atom, atom, PK_HASHMAP_INSERT_NORMAL);
        pk_writer_write_atom(lisp, atom, flags);
    } else {
        if (pk_atom_is_object(atom)) {
            pk_writer_atom_object_recursive(lisp, (PKAtomObject *)atom);
        } else {
            pk_writer_simple_object(lisp, atom, pk_ident_type(pk_atom_typeof(atom)));
        }
    }
}

void pk_writer_atom(Pocket lisp, PKAtom *atom, PK_WRITER_FLAGS flags) {
    pk_hashmap_deinit(lisp, &lisp->cloner);
    pk_writer_write_atom(lisp, atom, flags);
    pk_hashmap_deinit(lisp, &lisp->cloner);
}

void pk_writer_atom_with_user_rules(Pocket lisp, PKAtom *atom) {
    pk_writer_atom(lisp, atom, pk_writer_environment_rules(lisp));
}

void pk_writer_atom_with_pretty_rules(Pocket lisp, PKAtom *atom) {
    pk_writer_atom(lisp, atom, (pk_writer_environment_rules(lisp) | PK_WRITER_FLAGS_PRETTY));
}

void pk_writer_atom_with_error_rules(Pocket lisp, PKAtom *atom) {
    pk_writer_atom(lisp, atom, (PK_WRITER_FLAGS)(pk_writer_environment_rules(lisp) & ~(PK_WRITER_FLAGS)PK_WRITER_FLAGS_PRETTY));
}

PK_WRITER_FLAGS pk_writer_environment_rules(Pocket lisp) {
    PK_WRITER_FLAGS flags = PK_WRITER_FLAGS_NONE;
    if (pk_env_fetch_or_is_true(lisp, PK_ENV_VAR, lisp->cache.pretty_printing)) {
        flags |= PK_WRITER_FLAGS_PRETTY;
    }
    {
        PKAtom *number = pk_env_fetch_or_nil(lisp, PK_ENV_VAR, lisp->cache.number_print_style);
        if (number == (PKAtom *)lisp->cache.decimal) {
            //
        } else if (number == (PKAtom *)lisp->cache.hexadecimal) {
            flags |= PK_WRITER_FLAGS_HEX;
        } else if (number == (PKAtom *)lisp->cache.octal) {
            flags |= PK_WRITER_FLAGS_OCT;
        } else if (number == (PKAtom *)lisp->cache.binary) {
            flags |= PK_WRITER_FLAGS_BINARY;
        }
    }
    return flags;
}
