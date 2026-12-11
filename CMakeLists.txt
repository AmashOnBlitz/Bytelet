cmake_minimum_required(VERSION 3.20)

# Hot Reload for MSVC
if (POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)

    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
        "$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>")
endif()


set(BYTELET_LANG_NAME "Bytelite")
set(BYTELET_FILE_EXT  ".byt")
set(BYTELET_CLI_NAME  "bytelite")


project(${BYTELET_LANG_NAME}
    VERSION 0.1.0
    LANGUAGES CXX
)


if (NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
    message(FATAL_ERROR
        "Bytelite requires a 64-bit build "
        "(got ${CMAKE_SIZEOF_VOID_P}-byte pointers). "
        "Open an x64 developer shell, or use the x64 preset.")
endif()


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BYTELET_LLVM_ROOT
    "C:/Amash/Programs/Environments/LLVM_CLANG"
    CACHE PATH
    "Root directory of the LLVM installation"
)

set(LLVM_DIR
    "${BYTELET_LLVM_ROOT}/lib/cmake/llvm"
    CACHE PATH
    "LLVM CMake package directory"
)

set(Clang_DIR
    "${BYTELET_LLVM_ROOT}/lib/cmake/clang"
    CACHE PATH
    "Clang CMake package directory"
)

if (NOT EXISTS "${LLVM_DIR}/LLVMConfig.cmake")
    message(FATAL_ERROR
        "LLVMConfig.cmake was not found.\n"
        "Expected location: ${LLVM_DIR}\n"
        "Check BYTELET_LLVM_ROOT.")
endif()

if (NOT EXISTS "${Clang_DIR}/ClangConfig.cmake")
    message(FATAL_ERROR
        "ClangConfig.cmake was not found.\n"
        "Expected location: ${Clang_DIR}\n"
        "Check your LLVM distribution.")
endif()

set(BYTELET_VCPKG_INSTALLED_ROOT
    "C:/Amash/Programs/Environments/vcpkg/installed/x64-windows-static"
)

find_package(ZLIB CONFIG REQUIRED
    COMPONENTS static
    PATHS "${BYTELET_VCPKG_INSTALLED_ROOT}/share/zlib"
    NO_DEFAULT_PATH
)

if(NOT TARGET ZLIB::ZLIB)
    add_library(ZLIB::ZLIB INTERFACE IMPORTED GLOBAL)

    set_property(TARGET ZLIB::ZLIB PROPERTY
        INTERFACE_LINK_LIBRARIES ZLIB::ZLIBSTATIC
    )
endif()

set(BYTELET_ZSTD_STATIC_ROOT
    "C:/Amash/Programs/Environments/vcpkg/installed/x64-windows-static"
)

if(NOT EXISTS "${BYTELET_ZSTD_STATIC_ROOT}/lib/zstd.lib")
    message(FATAL_ERROR "Static zstd library not found.")
endif()

if(NOT TARGET zstd::libzstd_static)
    add_library(zstd::libzstd_static STATIC IMPORTED)

    set_target_properties(zstd::libzstd_static PROPERTIES
        IMPORTED_LOCATION
            "${BYTELET_ZSTD_STATIC_ROOT}/lib/zstd.lib"
        INTERFACE_INCLUDE_DIRECTORIES
            "${BYTELET_ZSTD_STATIC_ROOT}/include"
    )
endif()

find_package(LLVM REQUIRED CONFIG)

llvm_map_components_to_libnames(
    BYTELET_LLVM_LIBS
    Core
    Support
    Passes
    Target
    native
)

find_program(BYTELET_CLANG_EXECUTABLE
    NAMES clang.exe
    PATHS "${BYTELET_LLVM_ROOT}/bin"
    NO_DEFAULT_PATH
)

find_program(BYTELET_CLANGXX_EXECUTABLE
    NAMES clang++.exe
    PATHS "${BYTELET_LLVM_ROOT}/bin"
    NO_DEFAULT_PATH
)

find_program(BYTELET_LLD_EXECUTABLE
    NAMES lld.exe
    PATHS "${BYTELET_LLVM_ROOT}/bin"
    NO_DEFAULT_PATH
)

find_program(BYTELET_LLD_LINK_EXECUTABLE
    NAMES lld-link.exe
    PATHS "${BYTELET_LLVM_ROOT}/bin"
    NO_DEFAULT_PATH
)

message(STATUS "LLVM version: ${LLVM_PACKAGE_VERSION}")
message(STATUS "LLVM include directory: ${LLVM_INCLUDE_DIRS}")
message(STATUS "Clang include directory: ${CLANG_INCLUDE_DIRS}")
message(STATUS "Clang executable: ${BYTELET_CLANG_EXECUTABLE}")
message(STATUS "Clang++ executable: ${BYTELET_CLANGXX_EXECUTABLE}")
message(STATUS "LLD executable: ${BYTELET_LLD_EXECUTABLE}")
message(STATUS "LLD linker: ${BYTELET_LLD_LINK_EXECUTABLE}")

set(BYTELET_INSTALL_DIR
    "${CMAKE_INSTALL_PREFIX}/share/bytelite"
    CACHE PATH
    "Installation directory for stdlib and user modules"
)

configure_file(
    src/BuildInfo.h.in
    generated/BuildInfo.h
    @ONLY
)

add_executable(${BYTELET_CLI_NAME}
    src/main.cpp
    src/SelfTest.h
    src/frontend/Lexer.cpp
    src/frontend/Lexer.h
    src/frontend/Parser.cpp
    src/frontend/Parser.h
    src/frontend/Token.h
    src/frontend/Ast.h
    src/backend/Backend.h
    src/backend/Backend.cpp
    src/backend/CodeGen.h
    src/backend/CodeGen.cpp
    src/backend/Shim.h
    src/backend/Shim.cpp
    src/semantic/Type.h
    src/semantic/TypeTable.h
    src/semantic/TypeTable.cpp
    src/semantic/Scope.h
    src/semantic/Scope.cpp
    src/semantic/FunctionTable.h
    src/semantic/FunctionTable.cpp
    src/semantic/SemanticAnalyzer.h
    src/semantic/SemanticAnalyzer.cpp
    src/diagnostics/Diagnostic.h
    src/diagnostics/Diagnostic.cpp
    src/runtime/Value.h
    src/runtime/NativeRegistry.h
    src/runtime/NativeRegistry.cpp
    src/runtime/NativeLibrary.h
    src/runtime/NativeLibrary.cpp
    src/stdlib/StdLib.h
    src/stdlib/StdLib.cpp
    src/stdlib/prelude/PreludeLibrary.h
    src/stdlib/prelude/PreludeLibrary.cpp
    src/stdlib/prelude/PreludeNative.h
    src/stdlib/maths/MathLibrary.h
    src/stdlib/maths/MathLibrary.cpp
    src/stdlib/maths/MathNative.h
    src/stdlib/random/RandomLibrary.h
    src/stdlib/random/RandomLibrary.cpp
    src/stdlib/random/RandomNative.h
    src/sandbox/NT_Graphic/NTPreprocessor.h
    src/sandbox/NT_Graphic/NTGraphics.h
    src/sandbox/NT_Graphic/Common/Types/Color.h
    src/sandbox/NT_Graphic/Common/Types/Point.h
    src/sandbox/NT_Graphic/Common/Types/Size.h
    src/sandbox/NT_Graphic/Common/Types/Rect.h
    src/sandbox/NT_Graphic/Common/Types/Line.h
    src/sandbox/NT_Graphic/Common/Types/RoundedRect.h
    src/sandbox/NT_Graphic/Common/Types/Circle.h
    src/sandbox/NT_Graphic/Common/geometryAlgorithms/Algos.h
)

target_include_directories(${BYTELET_CLI_NAME} PRIVATE

    "${CMAKE_CURRENT_BINARY_DIR}/generated"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_include_directories(${BYTELET_CLI_NAME} SYSTEM PRIVATE
    ${LLVM_INCLUDE_DIRS}
)


target_link_libraries(${BYTELET_CLI_NAME} PRIVATE
    ${BYTELET_LLVM_LIBS}
    ZLIB::ZLIB
    zstd::libzstd_static
)

if (MSVC)
    target_compile_options(${BYTELET_CLI_NAME} PRIVATE
        /W4
        /permissive-
    )
else()
    target_compile_options(${BYTELET_CLI_NAME} PRIVATE
        -Wall
        -Wextra
        -Wpedantic
    )
endif()


# ---- Tests (CTest) ----

enable_testing()

add_test(
    NAME version_flag
    COMMAND ${BYTELET_CLI_NAME} --version
)

set_tests_properties(version_flag PROPERTIES
    PASS_REGULAR_EXPRESSION
    "${BYTELET_CLI_NAME} ${PROJECT_VERSION}"
)


add_test(
    NAME help_flag
    COMMAND ${BYTELET_CLI_NAME} --help
)

set_tests_properties(help_flag PROPERTIES
    PASS_REGULAR_EXPRESSION "Usage:"
)


add_test(
    NAME unknown_option_fails
    COMMAND ${BYTELET_CLI_NAME} --bogus
)

set_tests_properties(unknown_option_fails PROPERTIES
    WILL_FAIL TRUE
)


add_test(
    NAME no_args_fails
    COMMAND ${BYTELET_CLI_NAME}
)

set_tests_properties(no_args_fails PROPERTIES
    WILL_FAIL TRUE
)


add_test(
    NAME selftest
    COMMAND ${BYTELET_CLI_NAME} --selftest
)

set_tests_properties(selftest PROPERTIES
    PASS_REGULAR_EXPRESSION "ALL PASSED"
)


# ---- Shadow warning tests ----
# A user function with the same signature as an imported one warns; other cases stay silent.

add_test(
    NAME shadow_math_warns
    COMMAND ${BYTELET_CLI_NAME} build ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/shadow/shadow_math.byt --emit-ir
)

set_tests_properties(shadow_math_warns PROPERTIES
    PASS_REGULAR_EXPRESSION "User-defined function sin\\(Float\\) shadows a native function from math"
)


add_test(
    NAME shadow_prelude_warns
    COMMAND ${BYTELET_CLI_NAME} build ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/shadow/shadow_prelude.byt --emit-ir
)

set_tests_properties(shadow_prelude_warns PROPERTIES
    PASS_REGULAR_EXPRESSION "User-defined function print\\(Int\\) shadows a native function from prelude"
)


add_test(
    NAME shadow_overload_silent
    COMMAND ${BYTELET_CLI_NAME} build ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/shadow/shadow_overload.byt --emit-ir
)

set_tests_properties(shadow_overload_silent PROPERTIES
    FAIL_REGULAR_EXPRESSION "shadows"
)


add_test(
    NAME shadow_no_import_silent
    COMMAND ${BYTELET_CLI_NAME} build ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/shadow/shadow_no_import.byt --emit-ir
)

set_tests_properties(shadow_no_import_silent PROPERTIES
    FAIL_REGULAR_EXPRESSION "shadows"
)


# ---- Build-and-run tests ----
# Each test builds a .byt file to an exe, runs it, and checks the exit code and stdout.

function(bytelite_build_run_test name source expected_exit expected_output)
    set(test_obj_dir "${CMAKE_CURRENT_BINARY_DIR}/br_${name}")
    add_test(
        NAME ${name}
        COMMAND ${CMAKE_COMMAND}
            -DCLI=$<TARGET_FILE:${BYTELET_CLI_NAME}>
            -DSOURCE=${CMAKE_CURRENT_SOURCE_DIR}/${source}
            -DEXPECTED_EXIT=${expected_exit}
            -DEXPECTED_OUTPUT=${expected_output}
            -DOBJECT_DIR=${test_obj_dir}
            -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/RunByteliteTest.cmake
    )
endfunction()

bytelite_build_run_test(br_arrays_dynamic
    "src/tests/build_run/arrays_dynamic.byt"
    0
    "3
4
40
5
5
20
4
40
2
4
3
0
99
")

bytelite_build_run_test(br_classes_basic
    "src/tests/build_run/classes_basic.byt"
    0
    "Amash
100
105
108
118
118
18
3
")

bytelite_build_run_test(br_structs_basic
    "src/tests/build_run/structs_basic.byt"
    0
    "(1, 2)
(4, 6)
99
")

bytelite_build_run_test(br_strings_basic
    "src/tests/build_run/strings_basic.byt"
    0
    "hello world
n = 42
pi = 3.14
flag = true
")