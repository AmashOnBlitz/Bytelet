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

set(BYTELET_LLVM_ROOT "" CACHE PATH "Root directory of LLVM installation (auto-detected if empty)")

function(bytelet_find_llvm)
    if (BYTELET_LLVM_ROOT AND EXISTS "${BYTELET_LLVM_ROOT}/lib/cmake/llvm/LLVMConfig.cmake")
        set(LLVM_DIR "${BYTELET_LLVM_ROOT}/lib/cmake/llvm" CACHE PATH "LLVM CMake package directory" FORCE)
        set(Clang_DIR "${BYTELET_LLVM_ROOT}/lib/cmake/clang" CACHE PATH "Clang CMake package directory" FORCE)
        return()
    endif()

    find_package(LLVM QUIET CONFIG)
    if (LLVM_FOUND)
        get_filename_component(LLVM_CMAKE_DIR "${LLVM_CMAKE_DIR}" DIRECTORY)
        set(LLVM_DIR "${LLVM_CMAKE_DIR}" CACHE PATH "LLVM CMake package directory" FORCE)
        find_package(Clang QUIET CONFIG)
        if (Clang_FOUND)
            get_filename_component(Clang_CMAKE_DIR "${Clang_CMAKE_DIR}" DIRECTORY)
            set(Clang_DIR "${Clang_CMAKE_DIR}" CACHE PATH "Clang CMake package directory" FORCE)
            return()
        endif()
    endif()

    if (WIN32)
        set(LLVM_COMMON_PATHS
            "C:/Program Files/LLVM"
            "C:/Program Files (x86)/LLVM"
            "C:/LLVM"
            "$ENV{ProgramFiles}/LLVM"
            "$ENV{ProgramFiles(x86)}/LLVM"
            "$ENV{LOCALAPPDATA}/Programs/LLVM"
        )
        foreach(path ${LLVM_COMMON_PATHS})
            if (EXISTS "${path}/lib/cmake/llvm/LLVMConfig.cmake")
                set(LLVM_DIR "${path}/lib/cmake/llvm" CACHE PATH "LLVM CMake package directory" FORCE)
                set(Clang_DIR "${path}/lib/cmake/clang" CACHE PATH "Clang CMake package directory" FORCE)
                set(BYTELET_LLVM_ROOT "${path}" CACHE PATH "Root directory of LLVM installation" FORCE)
                return()
            endif()
        endforeach()
    else()
        set(LLVM_COMMON_PATHS
            "/usr/lib/llvm-17/cmake"
            "/usr/lib/llvm-18/cmake"
            "/usr/lib/llvm-19/cmake"
            "/usr/lib/llvm-20/cmake"
            "/usr/local/lib/llvm-17/cmake"
            "/usr/local/lib/llvm-18/cmake"
            "/usr/local/lib/llvm-19/cmake"
            "/usr/local/lib/llvm-20/cmake"
            "/opt/llvm/lib/cmake"
            "/opt/homebrew/opt/llvm/lib/cmake"
        )
        foreach(path ${LLVM_COMMON_PATHS})
            if (EXISTS "${path}/llvm/LLVMConfig.cmake" OR EXISTS "${path}/LLVMConfig.cmake")
                set(LLVM_DIR "${path}" CACHE PATH "LLVM CMake package directory" FORCE)
                set(Clang_DIR "${path}" CACHE PATH "Clang CMake package directory" FORCE)
                return()
            endif()
        endforeach()
    endif()

    message(FATAL_ERROR
        "LLVM/Clang not found.\n"
        "  Set BYTELET_LLVM_ROOT=/path/to/llvm\n"
        "  Or set CMAKE_PREFIX_PATH=/path/to/llvm/lib/cmake\n"
        "  Or install LLVM 17+ and ensure it's in your PATH\n"
        "  Windows: winget install LLVM.LLVM\n"
        "  Linux:   apt install llvm-17-dev clang-17 lld-17\n"
        "  macOS:   brew install llvm"
    )
endfunction()

bytelet_find_llvm()

if (NOT EXISTS "${Clang_DIR}/ClangConfig.cmake")
    message(WARNING "ClangConfig.cmake not found at ${Clang_DIR}. Some features may not work.")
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
    NAMES clang clang.exe
    PATHS "${LLVM_DIR}/../../bin" "${BYTELET_LLVM_ROOT}/bin"
    DOC "Path to clang executable"
)
find_program(BYTELET_CLANGXX_EXECUTABLE
    NAMES clang++ clang++.exe
    PATHS "${LLVM_DIR}/../../bin" "${BYTELET_LLVM_ROOT}/bin"
    DOC "Path to clang++ executable"
)
find_program(BYTELET_LLD_EXECUTABLE
    NAMES lld lld.exe ld.lld ld.lld.exe
    PATHS "${LLVM_DIR}/../../bin" "${BYTELET_LLVM_ROOT}/bin"
    DOC "Path to lld executable"
)
find_program(BYTELET_LLD_LINK_EXECUTABLE
    NAMES lld-link lld-link.exe
    PATHS "${LLVM_DIR}/../../bin" "${BYTELET_LLVM_ROOT}/bin"
    DOC "Path to lld-link executable (Windows)"
)

if (NOT BYTELET_CLANG_EXECUTABLE)
    message(WARNING "clang not found in LLVM bin directory. Some features may not work.")
endif()

message(STATUS "LLVM version: ${LLVM_PACKAGE_VERSION}")
message(STATUS "LLVM include directory: ${LLVM_INCLUDE_DIRS}")
message(STATUS "Clang include directory: ${CLANG_INCLUDE_DIRS}")
message(STATUS "Clang executable: ${BYTELET_CLANG_EXECUTABLE}")
message(STATUS "Clang++ executable: ${BYTELET_CLANGXX_EXECUTABLE}")
message(STATUS "LLD executable: ${BYTELET_LLD_EXECUTABLE}")
message(STATUS "LLD linker: ${BYTELET_LLD_LINK_EXECUTABLE}")

find_package(ZLIB CONFIG)
if (NOT ZLIB_FOUND)
    if (DEFINED ENV{VCPKG_ROOT} OR DEFINED ENV{VCPKG_INSTALLATION_ROOT})
        set(VCPKG_INSTALLED_ROOT "$ENV{VCPKG_ROOT}/installed/x64-windows-static"
            "$ENV{VCPKG_INSTALLATION_ROOT}/installed/x64-windows-static"
        )
        foreach(root ${VCPKG_INSTALLED_ROOT})
            if (EXISTS "${root}/share/zlib/zlib-config.cmake")
                find_package(ZLIB CONFIG REQUIRED PATHS "${root}/share/zlib" NO_DEFAULT_PATH)
                break()
            endif()
        endforeach()
    endif()
endif()

if (NOT ZLIB_FOUND)
    if (UNIX)
        find_package(PkgConfig QUIET)
        if (PKG_CONFIG_FOUND)
            pkg_check_modules(ZLIB QUIET zlib)
            if (ZLIB_FOUND)
                add_library(ZLIB::ZLIB INTERFACE IMPORTED)
                set_target_properties(ZLIB::ZLIB PROPERTIES
                    INTERFACE_INCLUDE_DIRECTORIES "${ZLIB_INCLUDE_DIRS}"
                    INTERFACE_LINK_LIBRARIES "${ZLIB_LIBRARIES}"
                    INTERFACE_LINK_DIRECTORIES "${ZLIB_LIBRARY_DIRS}"
                )
            endif()
        endif()
    endif()
endif()

if (NOT ZLIB_FOUND)
    message(FATAL_ERROR
        "zlib not found.\n"
        "  Set CMAKE_PREFIX_PATH=/path/to/zlib\n"
        "  Or set VCPKG_ROOT=/path/to/vcpkg (with zlib:x64-windows-static installed)\n"
        "  Linux:   apt install zlib1g-dev / dnf install zlib-devel\n"
        "  macOS:   brew install zlib\n"
        "  Windows: vcpkg install zlib:x64-windows-static"
    )
endif()

if (NOT TARGET ZLIB::ZLIB)
    add_library(ZLIB::ZLIB INTERFACE IMPORTED GLOBAL)
    set_property(TARGET ZLIB::ZLIB PROPERTY
        INTERFACE_LINK_LIBRARIES ZLIB::ZLIBSTATIC
    )
endif()

find_package(zstd CONFIG)
if (NOT zstd_FOUND)
    if (DEFINED ENV{VCPKG_ROOT} OR DEFINED ENV{VCPKG_INSTALLATION_ROOT})
        set(VCPKG_INSTALLED_ROOT "$ENV{VCPKG_ROOT}/installed/x64-windows-static"
            "$ENV{VCPKG_INSTALLATION_ROOT}/installed/x64-windows-static"
        )
        foreach(root ${VCPKG_INSTALLED_ROOT})
            if (EXISTS "${root}/share/zstd/zstd-config.cmake")
                find_package(zstd CONFIG REQUIRED PATHS "${root}/share/zstd" NO_DEFAULT_PATH)
                break()
            endif()
        endforeach()
    endif()
endif()

if (NOT zstd_FOUND)
    if (UNIX)
        find_package(PkgConfig QUIET)
        if (PKG_CONFIG_FOUND)
            pkg_check_modules(ZSTD QUIET zstd)
            if (ZSTD_FOUND)
                add_library(zstd::libzstd_static STATIC IMPORTED)
                set_target_properties(zstd::libzstd_static PROPERTIES
                    IMPORTED_LOCATION "${ZSTD_LIBRARIES}"
                    INTERFACE_INCLUDE_DIRECTORIES "${ZSTD_INCLUDE_DIRS}"
                )
            endif()
        endif()
    endif()
endif()

if (NOT zstd_FOUND)
    message(FATAL_ERROR
        "zstd not found.\n"
        "  Set CMAKE_PREFIX_PATH=/path/to/zstd\n"
        "  Or set VCPKG_ROOT=/path/to/vcpkg (with zstd:x64-windows-static installed)\n"
        "  Linux:   apt install libzstd-dev / dnf install zstd-devel\n"
        "  macOS:   brew install zstd\n"
        "  Windows: vcpkg install zstd:x64-windows-static"
    )
endif()

if (NOT TARGET zstd::libzstd_static)
    add_library(zstd::libzstd_static STATIC IMPORTED)
    set_target_properties(zstd::libzstd_static PROPERTIES
        IMPORTED_LOCATION "${zstd_LIBRARIES}"
        INTERFACE_INCLUDE_DIRECTORIES "${zstd_INCLUDE_DIRS}"
    )
endif()

# Build runtime as static library (self-contained, no runtime source needed)
add_library(bytelite_runtime STATIC
    src/backend/runtime/Runtime.cpp
)

target_include_directories(bytelite_runtime PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src/backend/runtime
)

target_compile_options(bytelite_runtime PRIVATE
    -std=c++20
    -O2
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
    bytelite_runtime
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

enable_testing()

add_test(NAME version_flag COMMAND ${BYTELET_CLI_NAME} --version)
set_tests_properties(version_flag PROPERTIES PASS_REGULAR_EXPRESSION "${BYTELET_CLI_NAME} ${PROJECT_VERSION}")

add_test(NAME help_flag COMMAND ${BYTELET_CLI_NAME} --help)
set_tests_properties(help_flag PROPERTIES PASS_REGULAR_EXPRESSION "Usage:")

add_test(NAME unknown_option_fails COMMAND ${BYTELET_CLI_NAME} --bogus)
set_tests_properties(unknown_option_fails PROPERTIES WILL_FAIL TRUE)

add_test(NAME no_args_fails COMMAND ${BYTELET_CLI_NAME})
set_tests_properties(no_args_fails PROPERTIES WILL_FAIL TRUE)

add_test(NAME selftest COMMAND ${BYTELET_CLI_NAME} --selftest)
set_tests_properties(selftest PROPERTIES PASS_REGULAR_EXPRESSION "ALL PASSED")

add_test(NAME shadow_math_warns
    COMMAND ${BYTELET_CLI_NAME} build ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/shadow/shadow_math.byt --emit-ir
)
set_tests_properties(shadow_math_warns PROPERTIES
    PASS_REGULAR_EXPRESSION "User-defined function sin\\(Float\\) shadows a native function from math"
)

add_test(NAME shadow_prelude_warns
    COMMAND ${BYTELET_CLI_NAME} build ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/shadow/shadow_prelude.byt --emit-ir
)
set_tests_properties(shadow_prelude_warns PROPERTIES
    PASS_REGULAR_EXPRESSION "User-defined function print\\(Int\\) shadows a native function from prelude"
)

add_test(NAME shadow_overload_silent
    COMMAND ${BYTELET_CLI_NAME} build ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/shadow/shadow_overload.byt --emit-ir
)
set_tests_properties(shadow_overload_silent PROPERTIES FAIL_REGULAR_EXPRESSION "shadows")

add_test(NAME shadow_no_import_silent
    COMMAND ${BYTELET_CLI_NAME} build ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/shadow/shadow_no_import.byt --emit-ir
)
set_tests_properties(shadow_no_import_silent PROPERTIES FAIL_REGULAR_EXPRESSION "shadows")

# Build-and-run tests
function(bytelite_build_run_test name source expected_exit expected_output)
    set(test_obj_dir "${CMAKE_CURRENT_BINARY_DIR}/br_${name}")
    add_test(NAME ${name}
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
    "src/tests/build_run/arrays_dynamic.byt" 0
    "3\n4\n40\n5\n5\n20\n4\n40\n2\n4\n3\n0\n99\n"
)

bytelite_build_run_test(br_classes_basic
    "src/tests/build_run/classes_basic.byt" 0
    "Amash\n100\n105\n108\n118\n118\n18\n3\n"
)

bytelite_build_run_test(br_structs_basic
    "src/tests/build_run/structs_basic.byt" 0
    "(1, 2)\n(4, 6)\n99\n"
)

bytelite_build_run_test(br_strings_basic
    "src/tests/build_run/strings_basic.byt" 0
    "hello world\nn = 42\npi = 3.14\nflag = true\n"
)

# ===================================================================
# Installation Rules
# ===================================================================

# Install the main executable
install(TARGETS ${BYTELET_CLI_NAME}
    RUNTIME DESTINATION bin
    )

# Install standard library files
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src/stdlib/
    DESTINATION share/bytelite/stdlib
    FILES_MATCHING PATTERN "*.byt"
    PATTERN ".git" EXCLUDE
    )

# Install standard library source files (for reference)
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src/stdlib/
    DESTINATION share/bytelite/stdlib
    FILES_MATCHING PATTERN "*.h" PATTERN "*.cpp" PATTERN "*.hpp"
    PATTERN ".git" EXCLUDE
    )

# Install test files as examples
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/src/tests/
    DESTINATION share/bytelite/examples
    FILES_MATCHING PATTERN "*.byt"
    PATTERN ".git" EXCLUDE
    PATTERN "build_run" EXCLUDE
    PATTERN "shadow" EXCLUDE
    PATTERN "braceTraceErr" EXCLUDE
    )

# Install documentation
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/docs/
    DESTINATION share/bytelite/docs
    FILES_MATCHING PATTERN "*.md"
    PATTERN ".git" EXCLUDE
    )

# Install license file
install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/LICENSE
    DESTINATION licenses
    )

# Install VS Code extension (if built)
if (EXISTS "${CMAKE_CURRENT_BINARY_DIR}/vscode-extension/bytelite-${PROJECT_VERSION}.vsix")
    install(FILES ${CMAKE_CURRENT_BINARY_DIR}/vscode-extension/bytelite-${PROJECT_VERSION}.vsix
        DESTINATION share/bytelite/vscode
        )
endif()

# Install CPack configuration for packaging
include(InstallRequiredSystemLibraries)
set(CPACK_PACKAGE_NAME "${BYTELET_LANG_NAME}")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "A statically typed, compiled systems language")
set(CPACK_PACKAGE_VENDOR "Bytelite Project")
set(CPACK_PACKAGE_CONTACT "https://github.com/bytelite/bytelite")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "${BYTELET_LANG_NAME}")
set(CPACK_GENERATOR "ZIP;TGZ")
set(CPACK_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")
include(CPack)