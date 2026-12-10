#import <assert.h>
#import <bare.h>
#import <js.h>

#import "lib/type.h"

static js_value_t *
bare_uniform_type_identifiers_exports(js_env_t *env, js_value_t *exports) {
  int err;

  bare_foundation_registry_t *registry = bare_foundation_registry_create(env, exports);

#define V(name, fn) \
  { \
    js_value_t *val; \
    err = js_create_function(env, name, -1, fn, registry, &val); \
    assert(err == 0); \
    err = js_set_named_property(env, exports, name, val); \
    assert(err == 0); \
  }

  V("claim", bare_foundation_claim)
  V("wrapper", bare_foundation_wrapper)
  V("registrySize", bare_foundation_registry_size)
  V("handle", bare_foundation_handle)
  V("adopt", bare_foundation_adopt)

  V("coreType", bare_uniform_type_identifiers_core_type)
  V("typeTypeWithIdentifier", bare_uniform_type_identifiers_type_type_with_identifier)
  V("typeTypeWithFilenameExtension", bare_uniform_type_identifiers_type_type_with_filename_extension)
  V("typeTypeWithMIMEType", bare_uniform_type_identifiers_type_type_with_mime_type)
  V("typeIdentifier", bare_uniform_type_identifiers_type_identifier)
  V("typePreferredFilenameExtension", bare_uniform_type_identifiers_type_preferred_filename_extension)
  V("typePreferredMIMEType", bare_uniform_type_identifiers_type_preferred_mime_type)
  V("typeLocalizedDescription", bare_uniform_type_identifiers_type_localized_description)
  V("typeDynamic", bare_uniform_type_identifiers_type_dynamic)
  V("typeDeclared", bare_uniform_type_identifiers_type_declared)
  V("typePublicType", bare_uniform_type_identifiers_type_public_type)
  V("typeConformsToType", bare_uniform_type_identifiers_type_conforms_to_type)
#undef V

  err = js_set_named_property(env, exports, "CORE_TYPES", bare_uniform_type_identifiers_core_types(env));
  assert(err == 0);

  return exports;
}

BARE_MODULE(bare_uniform_type_identifiers, bare_uniform_type_identifiers_exports)
