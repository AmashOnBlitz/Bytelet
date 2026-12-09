cmake_minimum_required(VERSION 3.20)

# Hot Reload for MSVC (kept from the VS template)
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

set(BYTELET_LANG_NAME "Bytelite")
set(BYTELET_FILE_EXT  ".byt")
set(BYTELET_CLI_NAME  "bytelite")  

project(${BYTELET_LANG_NAME} VERSION 0.1.0 LANGUAGES CXX)

if (NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR
        "Bytelet requires a 64-bit build (got ${CMAKE_SIZEOF_VOID_P}-byte pointers). "
        "Open an x64 developer shell, or use the x64 preset in Visual Studio.")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

configure_file(src/BuildInfo.h.in generated/BuildInfo.h @ONLY)

add_executable(${BYTELET_CLI_NAME} 
src/main.cpp
src/frontend/lexer.cpp
src/frontend/lexer.h
src/frontend/Parser.cpp
src/frontend/Parser.h
src/frontend/Ast.h
src/semantic/Type.h
src/semantic/TypeTable.h
src/semantic/TypeTable.cpp
src/diagnostics/Diagnostic.h
src/diagnostics/Diagnostic.cpp
src/semantic/Scope.h
src/semantic/Scope.cpp
src/runtime/Value.h
src/runtime/NativeRegistry.h
src/runtime/NativeRegistry.cpp
src/runtime/NativeLibrary.h
src/runtime/NativeLibrary.cpp
src/SelfTest.h
src/stdlib/maths/MathLibrary.h
src/stdlib/maths/MathLibrary.cpp
src/stdlib/prelude/PreludeLibrary.h
src/stdlib/prelude/PreludeLibrary.cpp
src/stdlib/StdLib.h
src/stdlib/StdLib.cpp
src/semantic/FunctionTable.h
src/semantic/FunctionTable.cpp
src/semantic/SemanticAnalyzer.h
src/semantic/SemanticAnalyzer.cpp
src/sandbox/NT_Graphic/Common/Types/Color.h
src/sandbox/NT_Graphic/NTPreprocessor.h
src/sandbox/NT_Graphic/Common/Types/Point.h
src/sandbox/NT_Graphic/Common/Types/Size.h
src/sandbox/NT_Graphic/Common/Types/Rect.h
src/sandbox/NT_Graphic/Common/Types/Line.h
src/sandbox/NT_Graphic/Common/Types/RoundedRect.h
src/sandbox/NT_Graphic/Common/Types/Circle.h
src/sandbox/NT_Graphic/Common/geometryAlgorithms/algos.h
 "src/semantic/Type.h")
target_include_directories(${BYTELET_CLI_NAME} PRIVATE
    ${CMAKE_CURRENT_BINARY_DIR}/generated
    ${CMAKE_CURRENT_SOURCE_DIR}/src)

if (MSVC)
    target_compile_options(${BYTELET_CLI_NAME} PRIVATE /W4 /permissive-)
else()
    target_compile_options(${BYTELET_CLI_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# ---- Tests (CTest) ----
enable_testing()

add_test(NAME version_flag COMMAND ${BYTELET_CLI_NAME} --version)
set_tests_properties(version_flag PROPERTIES
    PASS_REGULAR_EXPRESSION "${BYTELET_CLI_NAME} ${PROJECT_VERSION}")

add_test(NAME help_flag COMMAND ${BYTELET_CLI_NAME} --help)
set_tests_properties(help_flag PROPERTIES PASS_REGULAR_EXPRESSION "Usage:")

add_test(NAME unknown_option_fails COMMAND ${BYTELET_CLI_NAME} --bogus)
set_tests_properties(unknown_option_fails PROPERTIES WILL_FAIL TRUE)

add_test(NAME no_args_fails COMMAND ${BYTELET_CLI_NAME})
set_tests_properties(no_args_fails PROPERTIES WILL_FAIL TRUE)

add_test(NAME selftest COMMAND ${BYTELET_CLI_NAME} --selftest)
set_tests_properties(selftest PROPERTIES PASS_REGULAR_EXPRESSION "ALL PASSED")

add_test(NAME sem_ok COMMAND ${BYTELET_CLI_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/sem_ok.byt --check)
set_tests_properties(sem_ok PROPERTIES PASS_REGULAR_EXPRESSION "ok: no semantic errors")

add_test(NAME sem_err COMMAND ${BYTELET_CLI_NAME} ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/sem_err.byt --check)
set_tests_properties(sem_err PROPERTIES PASS_REGULAR_EXPRESSION "unknown library 'maths'; did you mean 'math'?")