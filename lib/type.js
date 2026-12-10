const binding = require('../binding')
const registry = require('bare-foundation-registry')

module.exports = exports = class UniformTypeIdentifiersType {
  constructor(opts = {}) {
    const { tag } = opts

    this._tag = tag

    this._token = binding.claim(this._tag, this)
  }

  get [registry.tag]() {
    return this._tag
  }

  get [registry.handle]() {
    return binding.handle(this._tag)
  }

  static [registry.from](handle) {
    return wrap(binding.adopt(handle))
  }

  static typeWithIdentifier(identifier) {
    return wrap(binding.typeTypeWithIdentifier(identifier))
  }

  static typeWithFilenameExtension(filenameExtension) {
    return wrap(binding.typeTypeWithFilenameExtension(filenameExtension))
  }

  static typeWithMIMEType(mimeType) {
    return wrap(binding.typeTypeWithMIMEType(mimeType))
  }

  get identifier() {
    return binding.typeIdentifier(this._tag)
  }

  get preferredFilenameExtension() {
    return binding.typePreferredFilenameExtension(this._tag)
  }

  get preferredMIMEType() {
    return binding.typePreferredMIMEType(this._tag)
  }

  get localizedDescription() {
    return binding.typeLocalizedDescription(this._tag)
  }

  get dynamic() {
    return binding.typeDynamic(this._tag)
  }

  get declared() {
    return binding.typeDeclared(this._tag)
  }

  get publicType() {
    return binding.typePublicType(this._tag)
  }

  conformsToType(type) {
    if (type === null || typeof type !== 'object') {
      throw new TypeError("Expected a Type for 'type'")
    }

    return binding.typeConformsToType(this._tag, registry.adopt(binding, type, 'type'))
  }

  [Symbol.for('bare.inspect')]() {
    return {
      __proto__: { constructor: UniformTypeIdentifiersType },

      identifier: this.identifier
    }
  }
}

function wrap(tag) {
  if (tag === null) return null

  return binding.wrapper(tag) ?? new exports({ tag })
}
