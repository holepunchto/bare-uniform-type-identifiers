#pragma once

#import <assert.h>
#import <js.h>
#import <stdlib.h>

#import <Foundation/Foundation.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>

#import "registry.h"
#import "values.h"

// The constants of `UTCoreTypes.h`, in the order of the names that
// `CORE_TYPES` gives JavaScript.
#define BARE_UNIFORM_TYPE_IDENTIFIERS_CORE_TYPES(V) \
  V(UTTypeItem) \
  V(UTTypeContent) \
  V(UTTypeData) \
  V(UTTypeDirectory) \
  V(UTTypeFolder) \
  V(UTTypePackage) \
  V(UTTypeBundle) \
  V(UTTypeApplication) \
  V(UTTypeApplicationBundle) \
  V(UTTypeExecutable) \
  V(UTTypeSymbolicLink) \
  V(UTTypeAliasFile) \
  V(UTTypeVolume) \
  V(UTTypeDiskImage) \
  V(UTTypeURL) \
  V(UTTypeFileURL) \
  V(UTTypeText) \
  V(UTTypePlainText) \
  V(UTTypeUTF8PlainText) \
  V(UTTypeDelimitedText) \
  V(UTTypeCommaSeparatedText) \
  V(UTTypeTabSeparatedText) \
  V(UTTypeRTF) \
  V(UTTypeHTML) \
  V(UTTypeXML) \
  V(UTTypeYAML) \
  V(UTTypeJSON) \
  V(UTTypePropertyList) \
  V(UTTypeSourceCode) \
  V(UTTypeCSource) \
  V(UTTypeCHeader) \
  V(UTTypeObjectiveCSource) \
  V(UTTypeSwiftSource) \
  V(UTTypeJavaScript) \
  V(UTTypeShellScript) \
  V(UTTypePythonScript) \
  V(UTTypeMakefile) \
  V(UTTypePDF) \
  V(UTTypeEPUB) \
  V(UTTypeWebArchive) \
  V(UTTypeImage) \
  V(UTTypePNG) \
  V(UTTypeJPEG) \
  V(UTTypeGIF) \
  V(UTTypeTIFF) \
  V(UTTypeBMP) \
  V(UTTypeICNS) \
  V(UTTypeICO) \
  V(UTTypeSVG) \
  V(UTTypeWebP) \
  V(UTTypeHEIC) \
  V(UTTypeRAWImage) \
  V(UTTypeLivePhoto) \
  V(UTTypeAudiovisualContent) \
  V(UTTypeMovie) \
  V(UTTypeVideo) \
  V(UTTypeAudio) \
  V(UTTypeQuickTimeMovie) \
  V(UTTypeMPEG4Movie) \
  V(UTTypeMPEG4Audio) \
  V(UTTypeMP3) \
  V(UTTypeWAV) \
  V(UTTypeAIFF) \
  V(UTTypeMIDI) \
  V(UTTypeArchive) \
  V(UTTypeZIP) \
  V(UTTypeGZIP) \
  V(UTTypeSpreadsheet) \
  V(UTTypePresentation) \
  V(UTTypeDatabase) \
  V(UTTypeFont) \
  V(UTTypeContact) \
  V(UTTypeVCard) \
  V(UTTypeCalendarEvent) \
  V(UTTypeEmailMessage) \
  V(UTTypeLog)

// Constants newer than the deployment target are `null` on systems that
// predate them.
#define BARE_UNIFORM_TYPE_IDENTIFIERS_CORE_TYPES_AVAILABLE(V) \
  V(UTTypeCSS, 15.0, 18.0) \
  V(UTTypeTarArchive, 15.0, 18.0) \
  V(UTTypeGeoJSON, 15.0, 18.0)

static bool
bare_uniform_type_identifiers__read_string(js_env_t *env, js_value_t *value, const char *name, NSString **result) {
  int err;

  bool is;
  err = js_is_string(env, value, &is);
  assert(err == 0);

  if (!is) {
    err = js_throw_type_errorf(env, NULL, "Expected a string for '%s'", name);
    assert(err == 0);

    return false;
  }

  size_t len;
  err = js_get_value_string_utf16le(env, value, NULL, 0, &len);
  assert(err == 0);

  unichar *data = malloc((len > 0 ? len : 1) * sizeof(unichar));

  err = js_get_value_string_utf16le(env, value, (utf16_t *) data, len, NULL);
  assert(err == 0);

  *result = [[[NSString alloc] initWithCharactersNoCopy:data length:len freeWhenDone:YES] autorelease];

  return true;
}

static js_value_t *
bare_uniform_type_identifiers_core_types(js_env_t *env) {
  int err;

  const char *names[] = {
#define V(constant) #constant,
    BARE_UNIFORM_TYPE_IDENTIFIERS_CORE_TYPES(V)
#undef V
#define V(constant, macos, ios) #constant,
      BARE_UNIFORM_TYPE_IDENTIFIERS_CORE_TYPES_AVAILABLE(V)
#undef V
  };

  size_t len = sizeof(names) / sizeof(names[0]);

  js_value_t *result;
  err = js_create_array_with_length(env, len, &result);
  assert(err == 0);

  for (size_t i = 0; i < len; i++) {
    js_value_t *name;
    err = js_create_string_utf8(env, (const utf8_t *) names[i], -1, &name);
    assert(err == 0);

    err = js_set_element(env, result, (uint32_t) i, name);
    assert(err == 0);
  }

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_core_type(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  uint32_t index;
  err = js_get_value_uint32(env, argv[0], &index);
  assert(err == 0);

  UTType *type = nil;
  uint32_t i = 0;

#define V(constant) \
  if (i++ == index) type = constant;
  BARE_UNIFORM_TYPE_IDENTIFIERS_CORE_TYPES(V)
#undef V
#define V(constant, macos, ios) \
  if (i++ == index) { \
    if (@available(macOS macos, iOS ios, *)) type = constant; \
  }
  BARE_UNIFORM_TYPE_IDENTIFIERS_CORE_TYPES_AVAILABLE(V)
#undef V

  return bare_foundation_bridge(env, registry, type);
}

static js_value_t *
bare_uniform_type_identifiers_type_type_with_identifier(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  js_value_t *result;

  @autoreleasepool {
    NSString *string;
    if (!bare_uniform_type_identifiers__read_string(env, argv[0], "identifier", &string)) return NULL;

    result = bare_foundation_bridge(env, registry, [UTType typeWithIdentifier:string]);
  }

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_type_with_filename_extension(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  js_value_t *result;

  @autoreleasepool {
    NSString *string;
    if (!bare_uniform_type_identifiers__read_string(env, argv[0], "filenameExtension", &string)) return NULL;

    result = bare_foundation_bridge(env, registry, [UTType typeWithFilenameExtension:string]);
  }

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_type_with_mime_type(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  js_value_t *result;

  @autoreleasepool {
    NSString *string;
    if (!bare_uniform_type_identifiers__read_string(env, argv[0], "mimeType", &string)) return NULL;

    result = bare_foundation_bridge(env, registry, [UTType typeWithMIMEType:string]);
  }

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_identifier(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "type", [UTType class], &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    UTType *type = (__bridge UTType *) handle;

    result = bare_foundation_from_string(env, type.identifier);
  }

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_preferred_filename_extension(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "type", [UTType class], &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    UTType *type = (__bridge UTType *) handle;

    result = bare_foundation_from_string(env, type.preferredFilenameExtension);
  }

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_preferred_mime_type(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "type", [UTType class], &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    UTType *type = (__bridge UTType *) handle;

    result = bare_foundation_from_string(env, type.preferredMIMEType);
  }

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_localized_description(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "type", [UTType class], &handle) < 0) return NULL;

  js_value_t *result;

  @autoreleasepool {
    UTType *type = (__bridge UTType *) handle;

    result = bare_foundation_from_string(env, type.localizedDescription);
  }

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_dynamic(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "type", [UTType class], &handle) < 0) return NULL;

  js_value_t *result;

  UTType *type = (__bridge UTType *) handle;

  err = js_get_boolean(env, type.dynamic, &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_declared(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "type", [UTType class], &handle) < 0) return NULL;

  js_value_t *result;

  UTType *type = (__bridge UTType *) handle;

  err = js_get_boolean(env, type.declared, &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_public_type(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 1;
  js_value_t *argv[1];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 1);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "type", [UTType class], &handle) < 0) return NULL;

  js_value_t *result;

  UTType *type = (__bridge UTType *) handle;

  err = js_get_boolean(env, type.publicType, &result);
  assert(err == 0);

  return result;
}

static js_value_t *
bare_uniform_type_identifiers_type_conforms_to_type(js_env_t *env, js_callback_info_t *info) {
  int err;

  size_t argc = 2;
  js_value_t *argv[2];

  bare_foundation_registry_t *registry;
  err = js_get_callback_info(env, info, &argc, argv, NULL, (void **) &registry);
  assert(err == 0);

  assert(argc == 2);

  void *handle;
  if (bare_foundation_read_type(env, registry, argv[0], "this", [UTType class], &handle) < 0) return NULL;

  void *other;
  if (bare_foundation_read_type(env, registry, argv[1], "type", [UTType class], &other) < 0) return NULL;

  UTType *type = (__bridge UTType *) handle;

  js_value_t *result;
  err = js_get_boolean(env, [type conformsToType:(__bridge UTType *) other], &result);
  assert(err == 0);

  return result;
}
