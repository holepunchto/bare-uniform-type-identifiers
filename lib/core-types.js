const binding = require('../binding')
const UniformTypeIdentifiersType = require('./type')

// Each constant is looked up when it is first read, so that loading the module
// does not make a wrapper for every type.
binding.CORE_TYPES.forEach((name, index) => {
  Object.defineProperty(exports, name.replace(/^UT/, ''), {
    enumerable: true,
    get() {
      const tag = binding.coreType(index)

      return tag === null ? null : (binding.wrapper(tag) ?? new UniformTypeIdentifiersType({ tag }))
    }
  })
})
