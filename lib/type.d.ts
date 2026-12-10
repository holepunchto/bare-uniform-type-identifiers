import { tag, handle, from, Handle } from 'bare-foundation-registry'

/** A uniform type identifier, as a `UTType`. */
interface UniformTypeIdentifiersType {
  readonly [tag]: number

  readonly [handle]: Handle

  readonly identifier: string

  readonly preferredFilenameExtension: string | null

  readonly preferredMIMEType: string | null

  readonly localizedDescription: string | null

  readonly dynamic: boolean

  readonly declared: boolean

  readonly publicType: boolean

  conformsToType(type: UniformTypeIdentifiersType): boolean
}

declare class UniformTypeIdentifiersType {
  protected constructor()

  static [from](handle: Handle): UniformTypeIdentifiersType

  static typeWithIdentifier(identifier: string): UniformTypeIdentifiersType | null

  static typeWithFilenameExtension(filenameExtension: string): UniformTypeIdentifiersType | null

  static typeWithMIMEType(mimeType: string): UniformTypeIdentifiersType | null
}

export = UniformTypeIdentifiersType
