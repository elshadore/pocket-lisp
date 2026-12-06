#ifndef POCKET_LISP_H
#define POCKET_LISP_H

#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>
#include <string.h>
#include <limits.h>

#define PK_STATIC_ASSERT(cond, name) \
    typedef char pk_static_assert_##name[(cond) ? 1 : -1]

PK_STATIC_ASSERT(sizeof(char) == 1, char_is_one_byte);
PK_STATIC_ASSERT(sizeof(int) == 4, int_is_four_bytes);
PK_STATIC_ASSERT(sizeof(float) == 4, float_is_four_bytes);

#ifdef PK_CFLAG_SHARED
#define PK_API __attribute__((visibility("default")))
#else
#define PK_API
#endif

typedef int8_t pk_i8;
typedef int16_t pk_i16;
typedef int32_t pk_i32;
typedef int64_t pk_i64;

typedef uint8_t pk_u8;
typedef uint16_t pk_u16;
typedef uint32_t pk_u32;
typedef uint64_t pk_u64;

typedef struct PocketLispMachine_ *Pocket;

typedef void (*PKFun)(void *user_closure, Pocket lisp);
typedef void (*PKGCFun)(void *user_data);

#define PK_PRINTF_FMT(fmt_, vargs_) __attribute__((format (printf, fmt_, vargs_)))

#define pk_str(text_) (PKStr) {.c = (text_), .length = ((sizeof(text_) / sizeof(char)) - 1)}

#define PK_STR_EMPTY (PKStr){.c = NULL, .length = 0}

#define pk_alen(array_) (sizeof(array_) / sizeof(*array_))

typedef struct PKStr_ {
    char *c;
    pk_u32 length;
} PKStr;

#define PK_BLOB_EMPTY (PKBlob){.e = NULL, .length = 0}

typedef struct PKBlob_ {
    pk_u8 *e;
    pk_u32 length;
} PKBlob;

#define pk_try(body_) do { \
    if ((body_) == PK_YIELDED) { \
        return PK_YIELDED; \
    } \
} while (0)

#define pk_deferc(body_, goto_) do { \
    if ((body_) == PK_YIELDED) { \
        goto goto_; \
    } \
} while (0)

#define pk_defer(body_) pk_deferc(body_, DEFER)

typedef enum PK_RES_ {
    PK_YIELDED = 0,
    PK_OK = 1,
} PK_RES;

typedef enum PK_ENV_ {
    PK_ENV_VAR = 0,
    PK_ENV_FUN,
} PK_ENV;

typedef enum PK_MODE_ {
    PK_MODE_EXPRESSION = 0,
    PK_MODE_EXPRLIST,
} PK_MODE;

typedef enum PK_ARITY_ {
    PK_ARITY_NORMAL = 0,
    PK_ARITY_OPTIONAL,
    PK_ARITY_VARIADIC,
} PK_ARITY;

typedef enum PK_CALL_ {
    PK_CALL_FUN = 0,
    PK_CALL_MACRO,
} PK_CALL;

typedef enum PK_GC_ {
    PK_GC_AUTO = 0,
    PK_GC_MANUAL,
} PK_GC;

typedef enum PK_TYPE_ {
    PK_TYPE_UNKNOWN = 0,
    PK_TYPE_DESTROYED,
    PK_TYPE_NIL,
    PK_TYPE_TRUE,
    PK_TYPE_NUMBER,
    PK_TYPE_STRING,
    PK_TYPE_SYMBOL,
    PK_TYPE_KEYWORD,
    PK_TYPE_CONS,
    PK_TYPE_ARRAY,
    PK_TYPE_OBJECT,
    PK_TYPE_FUNCTION,
    PK_TYPE_MACRO,
    PK_TYPE_BLOB,
} PK_TYPE;

typedef struct PKFunArgs_ {
    PK_ARITY arity;
    pk_u8 args;
    pk_u8 options;
    int kwargs;
} PKFunArgs;

PK_API Pocket pk_init(void *user_env);
PK_API void pk_deinit(Pocket lisp);
PK_API void *pk_user_env(Pocket lisp);

PK_API void pk_pop(Pocket lisp);
PK_API void pk_pop2(Pocket lisp);
PK_API void pk_pop3(Pocket lisp);
PK_API void pk_popn(Pocket lisp, pk_u32 n);
PK_API void pk_swap(Pocket lisp, int a, int b);
PK_API void pk_dupe(Pocket lisp, int stack_pointer);
PK_API void pk_insert(Pocket lisp, int from, int to);
PK_API void pk_swap_pop2(Pocket lisp);
PK_API void pk_swap_pop3(Pocket lisp);

PK_API int pk_top(Pocket lisp);
PK_API void pk_set_top(Pocket lisp, int stack_pointer);
PK_API int pk_sp_absolute(Pocket lisp, int stack_pointer);
PK_API int pk_sp_relative(Pocket lisp, int stack_pointer);

PK_API void pk_push_nil(Pocket lisp);
PK_API void pk_push_true(Pocket lisp);
PK_API void pk_push_bool(Pocket lisp, bool boolean);
PK_API void pk_push_int(Pocket lisp, int integer);
PK_API void pk_push_float(Pocket lisp, float floater);
PK_API void pk_push_string(Pocket lisp, PKStr string);
PK_API void pk_push_stringc(Pocket lisp, char *cstring);
PK_API PK_PRINTF_FMT(2, 3) void pk_push_stringf(Pocket lisp, const char *fmt, ...);
PK_API void pk_push_symbol(Pocket lisp, PKStr symbol);
PK_API void pk_push_symbolc(Pocket lisp, char *csymbol);
PK_API PK_PRINTF_FMT(2, 3) void pk_push_symbolf(Pocket lisp, const char *fmt, ...);
PK_API void pk_push_gensym(Pocket lisp);
PK_API void pk_push_keyword(Pocket lisp, PKStr keyword);
PK_API void pk_push_keywordc(Pocket lisp, char *ckeyword);
PK_API PK_PRINTF_FMT(2, 3) void pk_push_keywordf(Pocket lisp, const char *fmt, ...);
PK_API void pk_push_cons(Pocket lisp, int car, int cdr);
PK_API void pk_list(Pocket lisp, int head, int tail);
PK_API void pk_push_function(Pocket lisp, void *user_closure, PKFun fun, PKFunArgs *args);
PK_API void pk_push_macro(Pocket lisp, void *user_closure, PKFun fun, PKFunArgs *args);
PK_API void pk_push_array(Pocket lisp);
PK_API void pk_push_blob(Pocket lisp, PKBlob bytes);
PK_API void pk_push_object(Pocket lisp, void *object_data, PKGCFun gc, int type, int properties);
PK_API void pk_push_light_user_data(Pocket lisp, pk_u64 light_data, int type, int properties);

PK_API void pk_destroy(Pocket lisp, int atom);

PK_API void pk_document(Pocket lisp, PK_ENV env, int symbol, int documentation);
PK_API void pk_documentation(Pocket lisp, PK_ENV env, int symbol);

PK_API void pk_append(Pocket lisp, int array, int new);
PK_API void pk_cat(Pocket lisp, int lhs, int rhs);
PK_API void pk_el(Pocket lisp, int seq, pk_u32 index);
PK_API void pk_slice(Pocket lisp, int stack_pointer, pk_u32 to, pk_u32 from);
PK_API bool pk_is_element(Pocket lisp, int seq, int element);
PK_API pk_u32 pk_length(Pocket lisp, int seq);

PK_API void pk_clone(Pocket lisp, int stack_pointer);
PK_API bool pk_is_circular(Pocket lisp, int stack_pointer);
PK_API void pk_reverse(Pocket lisp, int seq);
PK_API void pk_to_list(Pocket lisp, int seq);
PK_API void pk_to_string(Pocket lisp, int text);
PK_API void pk_to_symbol(Pocket lisp, int symbol);
PK_API void pk_to_keyword(Pocket lisp, int keyword);
PK_API void pk_to_blob(Pocket lisp, int blob);
PK_API void pk_to_int(Pocket lisp, int number);
PK_API void pk_to_float(Pocket lisp, int number);

PK_API void pk_assoc(Pocket lisp, int alist, int key);

PK_API void pk_car(Pocket lisp, int cons);
PK_API void pk_cdr(Pocket lisp, int cons);
PK_API void pk_car_strict(Pocket lisp, int cons);
PK_API void pk_cdr_strict(Pocket lisp, int cons);
PK_API void pk_set_car(Pocket lisp, int cons, int newcar);
PK_API void pk_set_cdr(Pocket lisp, int cons, int newcdr);

PK_API void pk_add(Pocket lisp, int lhs, int rhs);
PK_API void pk_sub(Pocket lisp, int lhs, int rhs);
PK_API void pk_mul(Pocket lisp, int lhs, int rhs);
PK_API void pk_div(Pocket lisp, int lhs, int rhs);
PK_API void pk_mod(Pocket lisp, int lhs, int rhs);

PK_API void pk_let(Pocket lisp, PK_ENV env, int symbol, int value);
PK_API void pk_set(Pocket lisp, PK_ENV env, int symbol, int value);
PK_API void pk_fetch(Pocket lisp, PK_ENV env, int symbol);
PK_API void pk_fetch_or(Pocket lisp, PK_ENV env, int symbol, int or);
PK_API bool pk_is_bound(Pocket lisp, PK_ENV env, int symbol);
PK_API void pk_unbind(Pocket lisp, PK_ENV env, int symbol);

PK_API void pk_list_funs(Pocket lisp);
PK_API void pk_list_vars(Pocket lisp);
PK_API void pk_list_symbols(Pocket lisp);

PK_API void pk_print(Pocket lisp, int atom);
PK_API void pk_princ(Pocket lisp, int atom);
PK_API void pk_puts(Pocket lisp, int atom);
PK_API void pk_format(Pocket lisp, int atom);
PK_API void pk_hexdump(Pocket lisp, int atom);
PK_API void pk_parse(Pocket lisp, int string, PK_MODE mode);
PK_API void pk_parse_data(Pocket lisp, int string, PK_MODE mode);

PK_API bool pk_macroexpand1(Pocket lisp, int atom);
PK_API bool pk_macroexpand(Pocket lisp, int atom);

PK_API void pk_eval(Pocket lisp, int expr, PK_MODE mode);
PK_API void pk_apply(Pocket lisp, PK_CALL call, int fun, int args);
PK_API void pk_funcall(Pocket lisp, PK_CALL call, pk_u32 args);
PK_API void pk_fastcall(Pocket lisp, void *user_closure, PKFun fun, pk_u32 args);

PK_API PK_RES pk_protect(Pocket lisp, void *user_closure, PKFun fun, pk_u32 args);
PK_API PK_RES pk_catch(Pocket lisp, int symbol, void *user_closure, PKFun fun, pk_u32 args);

PK_API void pk_propagate(Pocket lisp);

PK_API void pk_push_throw_type(Pocket lisp);
PK_API void pk_push_throw_value(Pocket lisp);

PK_API void pk_throw(Pocket lisp, int symbol, int value);
PK_API void pk_error(Pocket lisp, int message);
PK_API void pk_errors(Pocket lisp, PKStr message);
PK_API PK_PRINTF_FMT(2, 3) void pk_errorf(Pocket lisp, const char *fmt, ...);
PK_API void pk_error_oom(Pocket lisp);

PK_API PK_TYPE pk_typeof(Pocket lisp, int stack_pointer);
PK_API void pk_type_check1(Pocket lisp, int stack_pointer, PK_TYPE a);
PK_API void pk_type_check2(Pocket lisp, int stack_pointer, PK_TYPE a, PK_TYPE b);
PK_API void pk_type_check3(Pocket lisp, int stack_pointer, PK_TYPE a, PK_TYPE b, PK_TYPE c);
PK_API void pk_type_check4(Pocket lisp, int stack_pointer, PK_TYPE a, PK_TYPE b, PK_TYPE c, PK_TYPE d);

PK_API void *pk_object_data(Pocket lisp, int object, int type);
PK_API pk_u64 pk_object_light_data(Pocket lisp, int object, int type);
PK_API void pk_object_type(Pocket lisp, int object);

PK_API void pk_properties(Pocket lisp, int stack_pointer);
PK_API void pk_set_props(Pocket lisp, int stack_pointer, int props);
PK_API void pk_put(Pocket lisp, int object, int key, int value);
PK_API void pk_get(Pocket lisp, int object, int key);
PK_API void pk_get_or(Pocket lisp, int object, int key, int or);
PK_API bool pk_is_property(Pocket lisp, int object, int key);
PK_API void pk_remove(Pocket lisp, int object, int key);

PK_API bool pk_lt(Pocket lisp, int lhs, int rhs);
PK_API bool pk_lte(Pocket lisp, int lhs, int rhs);
PK_API bool pk_gt(Pocket lisp, int lhs, int rhs);
PK_API bool pk_gte(Pocket lisp, int lhs, int rhs);
PK_API bool pk_eq(Pocket lisp, int lhs, int rhs);
PK_API bool pk_object_eq(Pocket lisp, int lhs, int rhs);
PK_API bool pk_struct_eq(Pocket lisp, int lhs, int rhs);

PK_API int pk_as_int(Pocket lisp, int number);
PK_API float pk_as_float(Pocket lisp, int number);
PK_API PKStr pk_as_string(Pocket lisp, int text);
PK_API PKBlob pk_as_blob(Pocket lisp, int blob);

PK_API void pk_map(Pocket lisp, int seq, int fun);
PK_API void pk_filter(Pocket lisp, int seq, int fun);
PK_API void pk_fap(Pocket lisp, int seq, int fun);
PK_API void pk_reduce(Pocket lisp, int seq, int fun, int init);

PK_API void pk_stacktrace(Pocket lisp, int reason);

PK_API void pk_gc_collect(Pocket lisp);
PK_API PK_GC pk_gc_mode_set(Pocket lisp, PK_GC mode);
PK_API PK_GC pk_gc_mode(Pocket lisp);


#endif // POCKET_LISP_H
