if(NOT DEFINED SHADER_ROOT OR NOT DEFINED SHADER_MANIFEST OR NOT DEFINED OUTPUT)
  message(FATAL_ERROR "需要 SHADER_ROOT、SHADER_MANIFEST 和 OUTPUT")
endif()

file(STRINGS "${SHADER_MANIFEST}" shader_entries)
set(raw_delimiter "ANON_SHADER")
set(raw_terminator ")${raw_delimiter}\"")
set(generated "#include \"aengine/render/builtin_shader.h\"\n\n#include <string_view>\n\nnamespace aengine::render {\n\nstd::string_view builtinShaderSource(BuiltinShader shader) {\n  switch (shader) {\n")

foreach(entry IN LISTS shader_entries)
  if(entry STREQUAL "")
    continue()
  endif()

  string(FIND "${entry}" "|" separator)
  if(separator LESS 0)
    message(FATAL_ERROR "内置 shader 清单格式错误: ${entry}")
  endif()

  string(SUBSTRING "${entry}" 0 ${separator} shader_id)
  math(EXPR path_offset "${separator} + 1")
  string(SUBSTRING "${entry}" ${path_offset} -1 shader_relative_path)

  set(shader_file "${SHADER_ROOT}/${shader_relative_path}")
  if(NOT EXISTS "${shader_file}")
    message(FATAL_ERROR "内置 shader 不存在: ${shader_file}")
  endif()

  file(READ "${shader_file}" shader_source)
  if("${shader_source}" STREQUAL "")
    message(FATAL_ERROR "内置 shader 为空: ${shader_file}")
  endif()

  string(FIND "${shader_source}" "${raw_terminator}" terminator_found)
  if(NOT terminator_found EQUAL -1)
    message(FATAL_ERROR "内置 shader 包含 raw string 结束标记: ${shader_file}")
  endif()

  string(APPEND generated "  case BuiltinShader::${shader_id}:\n    return R\"${raw_delimiter}(${shader_source})${raw_delimiter}\";\n")
endforeach()

string(APPEND generated "  }\n  return {};\n}\n\n} // namespace aengine::render\n")

get_filename_component(output_directory "${OUTPUT}" DIRECTORY)
file(MAKE_DIRECTORY "${output_directory}")
file(WRITE "${OUTPUT}" "${generated}")
