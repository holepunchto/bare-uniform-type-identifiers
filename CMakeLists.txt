cmake_minimum_required(VERSION 4.0)

find_package(cmake-bare REQUIRED PATHS node_modules/cmake-bare)

project(bare_uniform_type_identifiers C OBJC)

add_bare_module(bare_uniform_type_identifiers)

target_sources(
  ${bare_uniform_type_identifiers}
  PRIVATE
    binding.m
)

target_include_directories(
  ${bare_uniform_type_identifiers}
  PRIVATE
    node_modules/bare-foundation-registry/lib
)

target_link_libraries(
  ${bare_uniform_type_identifiers}
  PUBLIC
    "-framework Foundation"
    "-framework UniformTypeIdentifiers"
)
