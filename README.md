# bare-uniform-type-identifiers

UniformTypeIdentifiers bindings for Bare.

The module wraps `UTType`, a uniform type identifier, in a JavaScript class without the `UT` prefix. Each wrapper is registered with `bare-foundation-registry`, so you can pass it to any other addon that uses the registry. Each API maps to one UniformTypeIdentifiers API under the same name, as [`docs/conventions.md`](docs/conventions.md) describes.

```
npm i bare-uniform-type-identifiers
```

## Usage

Look up a type by its identifier, filename extension or MIME type, and check what it conforms to:

```js
const { Type, TypeImage } = require('bare-uniform-type-identifiers')

const type = Type.typeWithFilenameExtension('png')

type.identifier // 'public.png'
type.conformsToType(TypeImage) // true
```

The types that `UTCoreTypes.h` declares are exported under their names without the `UT` prefix, such as `TypePlainText` for `UTTypePlainText`. A type newer than the system is `null`.

## License

Apache-2.0
