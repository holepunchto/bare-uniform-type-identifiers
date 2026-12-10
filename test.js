const test = require('brittle')
const registry = require('bare-foundation-registry')
const { Type, TypeGeoJSON, TypeImage, TypeItem, TypeLog, TypePlainText, TypeText } = require('.')

test('a type is found by its tags and conforms to its supertypes', (t) => {
  const png = Type.typeWithFilenameExtension('png')

  t.is(png.identifier, 'public.png')
  t.is(png.preferredMIMEType, 'image/png')
  t.ok(png.conformsToType(TypeImage), 'an image')
  t.absent(png.conformsToType(TypeText), 'not text')

  t.is(Type.typeWithMIMEType('application/json').identifier, 'public.json')
})

test('the core types are the constants they are named after', (t) => {
  t.is(TypeItem.identifier, 'public.item')
  t.is(TypePlainText.identifier, 'public.plain-text')
  t.is(TypeLog.identifier, 'public.log')
  t.is(TypeGeoJSON.identifier, 'public.geojson')
  t.is(TypeItem, TypeItem, 'one wrapper for a constant')
})

test('a type from another addon gets its wrapper back', (t) => {
  const type = Type.typeWithIdentifier('public.json')

  t.is(Type[registry.from](type[registry.handle]), type)
})

test('an argument of the wrong type throws, naming the argument', (t) => {
  t.exception.all(() => TypeImage.conformsToType(null), /Expected a Type for 'type'/)
  t.exception.all(() => TypeImage.conformsToType(undefined), /Expected a Type for 'type'/)
  t.exception.all(() => Type.typeWithIdentifier(undefined), /'identifier'/)
})
