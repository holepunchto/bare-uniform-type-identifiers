# Conventions

Each API maps to one UniformTypeIdentifiers API, under the same name, and does not combine calls or invent names. This document describes how UniformTypeIdentifiers' API is translated to JavaScript.

## Classes

A class keeps its name without the `UT` prefix, so `UTType` is `Type`.

```js
const { Type } = require('bare-uniform-type-identifiers')
```

An object lives as long as its wrapper, or as long as the system holds it, so nothing that manages memory is exposed.

An object has one wrapper, so reading the same object twice gives the same wrapper. A wrapper can be passed to any addon that uses `bare-foundation-registry`, and a `UTType` that another addon hands out comes back as a `Type`.

## Initializers

UniformTypeIdentifiers makes its types itself, so `Type` throws a `TypeError` when constructed. A type is found with a class method or read from a constant.

```js
new Type() // throws
```

## Properties

A property keeps its name and is a JavaScript property. A property whose getter UniformTypeIdentifiers names with `is` keeps the name of the property, not of the getter, so `isDynamic` is `dynamic`. Every property of a type is only read.

```js
const png = Type.typeWithFilenameExtension('png')

png.identifier // 'public.png'
png.preferredMIMEType // 'image/png'
png.dynamic // false
```

## Methods

A method is named after the first part of its selector, and its arguments keep their order. The labels of the other parts are dropped.

A class method is a static method of its class.

```js
// typeWithIdentifier:
Type.typeWithIdentifier('public.json')

// conformsToType:
png.conformsToType(TypeImage)
```

An argument of the wrong type throws a `TypeError` before UniformTypeIdentifiers is called. That includes an object of the wrong class, and `null` where UniformTypeIdentifiers does not take `nil`, which is wherever Swift's type for it is not optional. Only `null` stands for `nil`, so `undefined` throws.

```js
png.conformsToType(null) // throws
```

## Values

A value crosses like this:

- `nil` is `null`. A class method that finds no type returns `null`.
- An `NSString` is a JavaScript string.
- A `BOOL` is a boolean.
- A `UTType` is a `Type`.

A name keeps UniformTypeIdentifiers' casing, acronyms included, so `preferredMIMEType` keeps its upper case.

## Constants

A constant is exported by the module, named without its `UT` prefix. So `UTTypePlainText` is `TypePlainText`. Its value is the `Type` that UniformTypeIdentifiers gives it, and reading it twice gives the same wrapper.

```js
const { TypePlainText } = require('bare-uniform-type-identifiers')

TypePlainText.identifier // 'public.plain-text'
```

A constant that is newer than the system, such as `UTTypeCSS` before macOS 15 and iOS 18, is `null`.
