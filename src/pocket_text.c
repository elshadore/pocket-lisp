#include "pocket_internals.h"

PKStr pk_str_alloc(Pocket lisp, size_t length) {
    if (length == 0) {
        return PK_STR_EMPTY;
    }
    char *buffer = pk_malloc(lisp, length * sizeof(char));
    return (PKStr) {
        .c = buffer,
        .length = length,
    };
}

void pk_str_free(Pocket lisp, PKStr *string) {
    pk_free(lisp, string->c, string->length * sizeof(char));
    *string = PK_STR_EMPTY;
}

PKStr pk_str_dupe(Pocket lisp, PKStr input) {
    if (input.length == 0) {
        return PK_STR_EMPTY;
    }
    char *buffer = pk_malloc(lisp, input.length * sizeof(char));
    
    (void)memcpy(buffer, input.c, input.length);
    
    return (PKStr) {
        .c = buffer,
        .length = input.length,
    };
}

PKStr pk_str_from_cstr(Pocket lisp, const char *cstr) {
    size_t length = pk_size_t_to_u32(lisp, strlen(cstr));
    return (PKStr) {
        .c = (char *)cstr,
        .length = length,
    };
}

bool pk_str_eq(PKStr a, PKStr b) {
    if (a.length != b.length) return false;
    if (a.length == 0) return true;
    return (bool)(memcmp(a.c, b.c, a.length) == 0);
}

bool pk_char_is_utf8_continuation(pk_u8 byte) {
    return (byte & 0b11000000) == 0b10000000;
}

size_t pk_str_utf8_sequence(PKStr string, size_t index) {
    if (index >= string.length) {
        return 0;
    }

    pk_u8 byte0 = (pk_u8)string.c[index];

    if (byte0 < 0b10000000) {
        return 1;
    }

    if (byte0 < 0b11000010) {
        return 0;
    }

    if (byte0 < 0b11100000) {
        if (string.length - index < 2) return 0;
        if (!pk_char_is_utf8_continuation((pk_u8)string.c[index + 1])) return 0;
        return 2;
    }

    if (byte0 < 0b11110000) {
        if (string.length - index < 3) return 0;

        pk_u8 byte1 = (pk_u8)string.c[index + 1];
        pk_u8 byte2 = (pk_u8)string.c[index + 2];

        if (!pk_char_is_utf8_continuation(byte1)) return 0;
        if (!pk_char_is_utf8_continuation(byte2)) return 0;
        if (byte0 == 0b11100000 && byte1 < 0b10100000) return 0;
        if (byte0 == 0b11101101 && byte1 >= 0b10100000) return 0;
        return 3;
    }

    if (byte0 < 0b11110101) {
        if (string.length - index < 4) return 0;

        pk_u8 byte1 = (pk_u8)string.c[index + 1];
        pk_u8 byte2 = (pk_u8)string.c[index + 2];
        pk_u8 byte3 = (pk_u8)string.c[index + 3];

        if (!pk_char_is_utf8_continuation(byte1)) return 0;
        if (!pk_char_is_utf8_continuation(byte2)) return 0;
        if (!pk_char_is_utf8_continuation(byte3)) return 0;
        if (byte0 == 0b11110000 && byte1 < 0b10010000) return 0;
        if (byte0 == 0b11110100 && byte1 >= 0b10010000) return 0;
        return 4;
    }

    return 0;
}

pk_u32 pk_str_utf8_decode(PKStr string, size_t index, size_t *sequence) {
    size_t seq = pk_str_utf8_sequence(string, index);
    if (seq == 0) {
        *sequence = index < string.length ? 1 : 0;
        return 0xFFFD;
    }
    *sequence = seq;
    const pk_u8 *bytes = (const pk_u8 *)string.c;
    switch (seq) {
        case 1:
            return bytes[index];
        case 2:
            return ((pk_u32)(bytes[index] & 0b00011111) << 6)
                | (pk_u32)(bytes[index + 1] & 0b00111111);
        case 3:
            return ((pk_u32)(bytes[index] & 0b00001111) << 12)
                | ((pk_u32)(bytes[index + 1] & 0b00111111) << 6)
                | (pk_u32)(bytes[index + 2] & 0b00111111);
        default:
            return ((pk_u32)(bytes[index] & 0b00000111) << 18)
                | ((pk_u32)(bytes[index + 1] & 0b00111111) << 12)
                | ((pk_u32)(bytes[index + 2] & 0b00111111) << 6)
                | (pk_u32)(bytes[index + 3] & 0b00111111);
    }
}

size_t pk_str_utf8_count(PKStr string) {
    size_t count = 0;
    size_t i = 0;
    while (i < string.length) {
        size_t seq = pk_str_utf8_sequence(string, i);
        i += seq == 0 ? 1 : seq;
        count += 1;
    }
    return count;
}

size_t pk_str_utf8_offset(PKStr string, size_t index) {
    size_t offset = 0;
    for (size_t i = 0; i < index && offset < string.length; ++i) {
        size_t seq = pk_str_utf8_sequence(string, offset);
        offset += seq == 0 ? 1 : seq;
    }
    return offset;
}

size_t pk_str_utf8_next(PKStr string, size_t index) {
    if (index >= string.length) {
        return string.length;
    }
    size_t seq = pk_str_utf8_sequence(string, index);
    return index + (seq == 0 ? 1 : seq);
}

bool pk_str_utf8_is_valid(Pocket lisp, PKStr string) {
    (void)lisp;
    size_t i = 0;

    while (i < string.length) {
        size_t length = pk_str_utf8_sequence(string, i);
        if (length == 0) {
            return false;
        }
        i += length;
    }
    return true;
}
    
void pk_str_utf8_assert(Pocket lisp, PKStr string) {
    if (!pk_str_utf8_is_valid(lisp, string)) {
        pk_errors(lisp, pk_str("string is not valid utf-8"));
    }
}

void pk_str_reverse_mut(PKStr string) {
    if (string.length <= 1) return;
    
    for (size_t i = 0, j = string.length - 1; i < j; i++, j--) {
        char temp = string.c[i];
        string.c[i] = string.c[j];
        string.c[j] = temp;
    }

    size_t i = 0;
    while (i < string.length) {
        size_t j = i;
        while (j < string.length && pk_char_is_utf8_continuation((pk_u8)string.c[j])) {
            j += 1;
        }
        if (j >= string.length) {
            break;
        }
        for (size_t a = i, b = j; a < b; a++, b--) {
            char temp = string.c[a];
            string.c[a] = string.c[b];
            string.c[b] = temp;
        }
        i = j + 1;
    }
}

bool pk_str_char_predicate(PKStr string, bool (*predicate)(pk_u32 c)) {
    size_t i = 0;
    while (i < string.length) {
        size_t seq = 0;
        pk_u32 c = pk_str_utf8_decode(string, i, &seq);
        if (!predicate(c)) {
            return false;
        }
        i += seq;
    }
    return true;
}

bool pk_char_is_upcase(pk_u32 c) {
    if (c >= 'a' && c <= 'z') {
        return false;
    } else {
        return true;
    }
}

bool pk_char_is_downcase(pk_u32 c) {
    if (c >= 'A' && c <= 'Z') {
        return false;
    } else {
        return true;
    }
}

pk_u32 pk_char_to_upcase(pk_u32 c) {
    if (c >= 'a' && c <= 'z') {
        return c - ('a' - 'A');
    } else {
        return c;
    }
}

pk_u32 pk_char_to_downcase(pk_u32 c) {
    if (c >= 'A' && c <= 'Z') {
        return c + ('a' - 'A');
    } else {
        return c;
    }
}

pk_u8 pk_char_to_digit(char c) {
    switch (c) {
        case '0': return 0;
        case '1': return 1;
        case '2': return 2;
        case '3': return 3;
        case '4': return 4;
        case '5': return 5;
        case '6': return 6;
        case '7': return 7;
        case '8': return 8;
        case '9': return 9;
        default: return 0;
    }
}

char pk_char_from_digit(pk_u8 integer) {
    switch (integer) {
        case 0: return '0';
        case 1: return '1';
        case 2: return '2';
        case 3: return '3';
        case 4: return '4';
        case 5: return '5';
        case 6: return '6';
        case 7: return '7';
        case 8: return '8';
        case 9: return '9';
        default: return '\0';
    }
}

bool pk_char_is_digit(char c) {
    switch (c) {
        case '0': return true;
        case '1': return true;
        case '2': return true;
        case '3': return true;
        case '4': return true;
        case '5': return true;
        case '6': return true;
        case '7': return true;
        case '8': return true;
        case '9': return true;
        default: return false;
    }
}

bool pk_char_is_whitespace(char c) {
    switch (c) {
        case '\0': return true;
        case ' ': return true;
        case '\n': return true;
        case '\f': return true;
        case '\r': return true;
        case '\t': return true;
        case '\v': return true;
        default: return false;
    }
}

bool pk_char_is_alphabet(char c) {
    if (c >= 'A' && c <= 'Z') return true;
    if (c >= 'a' && c <= 'z') return true;
    return false;
}

bool pk_char_is_symbol(char c) {
    switch (c) {
        case '+': return true;
        case '-': return true;
        case '/': return true;
        case '*': return true;
        case '!': return true;
        case '?': return true;
        case '>': return true;
        case '<': return true;
        case '=': return true;
        case '_': return true;
        case '%': return true;
        default: {
            if (pk_char_is_alphabet(c)) return true;
            if (pk_char_is_digit(c)) return true;
            return false;
        }
    }
}

bool pk_str_needs_bars(PKStr string) {
    if (string.length == 0) {
        return true;
    }
    for (size_t i = 0; i < string.length; ++i) {
        if (!pk_char_is_symbol(string.c[i])) {
            return true;
        }
    }
    return false;
}

char pk_char_from_hex(pk_u8 byte) {
    switch (byte) {
        case 0: return '0';
        case 1: return '1';
        case 2: return '2';
        case 3: return '3';
        case 4: return '4';
        case 5: return '5';
        case 6: return '6';
        case 7: return '7';
        case 8: return '8';
        case 9: return '9';
        case 10: return 'A';
        case 11: return 'B';
        case 12: return 'C';
        case 13: return 'D';
        case 14: return 'E';
        default: return 'F';
    }
}

bool pk_char_is_hex(char c) {
    switch (c) {
        case '0': return true;
        case '1': return true;
        case '2': return true;
        case '3': return true;
        case '4': return true;
        case '5': return true;
        case '6': return true;
        case '7': return true;
        case '8': return true;
        case '9': return true;
        case 'A': return true;
        case 'B': return true;
        case 'C': return true;
        case 'D': return true;
        case 'E': return true;
        case 'F': return true;
        case 'a': return true;
        case 'b': return true;
        case 'c': return true;
        case 'd': return true;
        case 'e': return true;
        case 'f': return true;
        default: return false;
    }
}

pk_u8 pk_char_to_hex(char c) {
    switch (c) {
        case '0': return 0;
        case '1': return 1;
        case '2': return 2;
        case '3': return 3;
        case '4': return 4;
        case '5': return 5;
        case '6': return 6;
        case '7': return 7;
        case '8': return 8;
        case '9': return 9;
        case 'A': return 10;
        case 'B': return 11;
        case 'C': return 12;
        case 'D': return 13;
        case 'E': return 14;
        case 'F': return 15;
        case 'a': return 10;
        case 'b': return 11;
        case 'c': return 12;
        case 'd': return 13;
        case 'e': return 14;
        case 'f': return 15;
        default: return 0;
    }
}

