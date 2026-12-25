/* Blood 0.0.22 cannot name a Wasm import module, so a direct import lands in "env". These thunks go
 * through Shopify's own header, which names "shopify_function_v2". */
#include "shopify_function.h"

/* Tests run natively on sf.Host.Fake, but the linker still wants every symbol. Reaching one there traps. */
#ifdef __wasm__
#define HOST(call) return call
#else
#define HOST(call) __builtin_trap()
#endif

Val sf_input_get(void) { HOST(shopify_function_input_get()); }
size_t sf_input_get_val_len(Val scope) { HOST(shopify_function_input_get_val_len(scope)); }
void sf_input_read_utf8_str(size_t src, uint8_t* out, size_t len) { HOST(shopify_function_input_read_utf8_str(src, out, len)); }
Val sf_input_get_obj_prop(Val scope, const uint8_t* ptr, size_t len) { HOST(shopify_function_input_get_obj_prop(scope, ptr, len)); }
Val sf_input_get_interned_obj_prop(Val scope, InternedStringId interned_string_id) { HOST(shopify_function_input_get_interned_obj_prop(scope, interned_string_id)); }
Val sf_input_get_at_index(Val scope, size_t index) { HOST(shopify_function_input_get_at_index(scope, index)); }
Val sf_input_get_obj_key_at_index(Val scope, size_t index) { HOST(shopify_function_input_get_obj_key_at_index(scope, index)); }
WriteResult sf_output_new_bool(uint32_t value) { HOST(shopify_function_output_new_bool(value)); }
WriteResult sf_output_new_null(void) { HOST(shopify_function_output_new_null()); }
WriteResult sf_output_new_i32(int32_t value) { HOST(shopify_function_output_new_i32(value)); }
WriteResult sf_output_new_f64(double value) { HOST(shopify_function_output_new_f64(value)); }
WriteResult sf_output_new_utf8_str(const uint8_t* ptr, size_t len) { HOST(shopify_function_output_new_utf8_str(ptr, len)); }
WriteResult sf_output_new_interned_utf8_str(InternedStringId id) { HOST(shopify_function_output_new_interned_utf8_str(id)); }
WriteResult sf_output_new_object(size_t len) { HOST(shopify_function_output_new_object(len)); }
WriteResult sf_output_finish_object(void) { HOST(shopify_function_output_finish_object()); }
WriteResult sf_output_new_array(size_t len) { HOST(shopify_function_output_new_array(len)); }
WriteResult sf_output_finish_array(void) { HOST(shopify_function_output_finish_array()); }
InternedStringId sf_intern_utf8_str(const uint8_t* ptr, size_t len) { HOST(shopify_function_intern_utf8_str(ptr, len)); }
void sf_log_new_utf8_str(const uint8_t* ptr, size_t len) { HOST(shopify_function_log_new_utf8_str(ptr, len)); }
