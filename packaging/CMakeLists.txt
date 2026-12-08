include(CPackComponent)  # `cpack_*`

# Set standard (shared) CPack variables
set(CPACK_PACKAGE_NAME                "opynsim")
set(CPACK_PACKAGE_VENDOR              "The OPynSim project maintainers")
set(CPACK_PACKAGE_CONTACT             "Adam Kewley <contact@adamkewley.com>")
set(CPACK_PACKAGE_HOMEPAGE_URL        "https://www.opynsim.eu")
set(CPACK_PACKAGE_DESCRIPTION         "Python-Native Musculoskeletal Modelling")

# Set custom (forwarded) CPack variables that are forwarded to `CPackOptions.cmake`
set(CPACK_OPYN_PROJECT_NAME             "${PROJECT_NAME}")
set(CPACK_OPYN_PROJECT_VERSION          "${PROJECT_VERSION}")
set(CPACK_OPYN_PROJECT_SOURCE_DIR       "${PROJECT_SOURCE_DIR}")
set(CPACK_OPYN_CMAKE_OSX_ARCHITECTURES  "${CMAKE_OSX_ARCHITECTURES}")
set(CPACK_OPYN_CMAKE_SYSTEM_PROCESSOR   "${CMAKE_SYSTEM_PROCESSOR}")
set(CPACK_OPYN_BUILD_PYTHON_BINDINGS    "${OPYN_BUILD_PYTHON_BINDINGS}")
set(CPACK_OPYN_BUILD_DOCS               "${OPYN_BUILD_DOCS}")
set(CPACK_OPYN_CMAKE_CURRENT_BINARY_DIR "${CMAKE_CURRENT_BINARY_DIR}")
if(OPYN_BUILD_PYTHON_BINDINGS)
    # CPACK_OPYN_PYTHON_INTERPRETER_TAG
    #
    # Read from the `OPYN_PYTHON_INTERPRETER_TAG` property on OPynSim's native module.
    get_target_property(CPACK_OPYN_PYTHON_INTERPRETER_TAG _core OPYN_PYTHON_INTERPRETER_TAG)
    if(CPACK_OPYN_PYTHON_INTERPRETER_TAG STREQUAL "CPACK_OPYN_PYTHON_INTERPRETER_TAG-NOTFOUND")
        message(FATAL_ERROR "OPYN_PYTHON_INTERPRETER_TAG property not set on _core (${CPACK_OPYN_PYTHON_INTERPRETER_TAG})")
    endif()

    # CPACK_OPYN_PYTHON_ABI_TAG
    #
    # Read from the `OPYN_PYTHON_ABI_TAG` property on OPynSim's native module.
    get_target_property(CPACK_OPYN_PYTHON_ABI_TAG _core OPYN_PYTHON_ABI_TAG)
    if(CPACK_OPYN_PYTHON_ABI_TAG STREQUAL "CPACK_OPYN_PYTHON_ABI_TAG-NOTFOUND")
        message(FATAL_ERROR "OPYN_PYTHON_ABI_TAG property not set on _core (${CPACK_OPYN_PYTHON_ABI_TAG})")
    endif()

    # CPACK_OPYN_PYTHON_EXECUTABLE
    find_package(Python REQUIRED COMPONENTS Interpreter)
    set(CPACK_OPYN_PYTHON_EXECUTABLE "${Python_EXECUTABLE}")


    # CPACK_OPYN_PYTHON_PLATFORM_TAG
    #
    # Set from Python itself or calculated for macOS (because macOS is more common for
    # cross-compilation, or different target OS versions, etc.).
    if(APPLE)
        if(CMAKE_OSX_ARCHITECTURES MATCHES "arm64")
            set(_mac_arch "arm64")
        elseif(CMAKE_OSX_ARCHITECTURES MATCHES "x86_64")
            set(_mac_arch "x86_64")
        elseif(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "arm64")  # fallback to host if not specified
            set(_mac_arch "arm64")
        elseif(CMAKE_HOST_SYSTEM_PROCESSOR MATCHES "x86_64")
            set(_mac_arch "x86_64")
        else()
            message(FATAL_ERROR "Cannot deduce macOS architecture (CMAKE_OSX_ARCHITECTURES=${CMAKE_OSX_ARCHITECTURES}, CMAKE_HOST_SYSTEM_PROCESSOR=${CMAKE_HOST_SYSTEM_PROCESSOR})")
        endif()

        if(CMAKE_OSX_DEPLOYMENT_TARGET)
            set(_mac_target "${CMAKE_OSX_DEPLOYMENT_TARGET}")
        elseif(CMAKE_SYSTEM_VERSION)
            set(_mac_target "${CMAKE_SYSTEM_VERSION}")
        else()
            message(FATAL_ERROR "Cannot deduce target macOS system version (CMAKE_OSX_DEPLOYMENT_TARGET=${CMAKE_OSX_DEPLOYMENT_TARGET}, CMAKE_SYSTEM_VERSION=${CMAKE_SYSTEM_VERSION})")
        endif()
        string(REPLACE "." "_" _mac_target_underscored "${_mac_target}")

        set(CPACK_OPYN_PYTHON_PLATFORM_TAG "macosx_${_mac_target_underscored}_${_mac_arch}")
        unset(_mac_target_underscored)
        unset(_mac_target)
        unset(_mac_arch)
    else()
        # Windows/Linux/other - get it from Python
        execute_process(
            COMMAND "${Python_EXECUTABLE}" -c "
from packaging.tags import sys_tags
# Try to find a manylinux tag first if on Linux, otherwise fallback
try:
    print(next(t for t in sys_tags() if 'manylinux' in t.platform).platform)
except StopIteration:
    print(next(sys_tags()).platform)
"
            OUTPUT_VARIABLE CPACK_OPYN_PYTHON_PLATFORM_TAG
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_VARIABLE PY_ERR
            RESULT_VARIABLE PY_RESULT
        )
        if(NOT PY_RESULT EQUAL 0)
            message(FATAL_ERROR
                "Failed to query Python platform with ${Python_EXECUTABLE}:\n"
                "Exit code: ${PY_RESULT}\n"
                "Error output:\n${PY_ERR}"
            )
        endif()
        unset(PY_ERR)
        unset(PY_RESULT)
    endif()
endif()

# Declare components and their grouping, so that `ONE_PER_GROUP` works as expected.
set(CPACK_COMPONENTS_ALL
    "opynsim_cpp"
    "opensimcreator_cpp"
    "osim_cpp"
    "opensimcreator_exe"
)
if(OPYN_BUILD_DOCS)
    list(APPEND CPACK_COMPONENTS_ALL "opynsim_docs")
endif()
if(OPYN_BUILD_PYTHON_BINDINGS)
    list(APPEND CPACK_COMPONENTS_ALL "opynsim_python")
endif()
if(TRUE)
    cpack_add_component_group(Everything
        DISPLAY_NAME "OPynSim (Everything)"
        DESCRIPTION  "All runtime components in OPynSim"
        EXPANDED
    )
    cpack_add_component("opynsim_cpp" GROUP Everything)
    cpack_add_component("opensimcreator_cpp" GROUP Everything)
    cpack_add_component("osim_cpp" GROUP Everything)
    cpack_add_component("opensimcreator_exe" GROUP Everything)
    if(OPYN_BUILD_PYTHON_BINDINGS)
        cpack_add_component("opynsim_python" GROUP Everything)
    endif()
endif()
if(OPYN_BUILD_DOCS)
    cpack_add_component_group(Documentation
        DISPLAY_NAME "OPynSim Documentation"
        DESCRIPTION  "Documentation files (web-based)"
        EXPANDED
    )
    cpack_add_component("opynsim_docs" GROUP Documentation)
endif()

# Specify how to package source files.
#
# Parses `.gitignore` into `CPACK_SOURCE_IGNORE_FILES`
set(CPACK_SOURCE_GENERATOR "TXZ")
set(CPACK_SOURCE_PACKAGE_FILE_NAME "${CPACK_PACKAGE_NAME}-${PROJECT_VERSION}-src")
set(CPACK_SOURCE_IGNORE_FILES "/.git/")
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/../.gitignore" GIT_IGNORE_LINES)
foreach(LINE IN LISTS GIT_IGNORE_LINES)
    string(STRIP "${LINE}" LINE)

    # Ignore comments and empty lines
    if(NOT LINE MATCHES "^#" AND NOT LINE STREQUAL "")
        string(REPLACE "." "\\\\." LINE_REGEX "${LINE}")        # Escape dots (e.g., .obj -> \.obj)
        string(REPLACE "*" ".*" LINE_REGEX "${LINE_REGEX}")     # Convert git wildcards (*) to regex wildcards (.*)
        list(APPEND CPACK_SOURCE_IGNORE_FILES "${LINE_REGEX}")  # Append to the CPack ignore list
    endif()
endforeach()

# Figure out `CPACK_GENERATOR` defaults.
if(UNIX AND NOT APPLE)
    set(CPACK_GENERATOR "TXZ")  # Linux packages the whole platform, plus docs, in a txz - handy for devs
endif()
if(OPYN_BUILD_PYTHON_BINDINGS)
    list(APPEND CPACK_GENERATOR "External")  # Wheels (.whl) are built via an `External` generator.
endif()

# Specify top-level `CPackOptions.cmake` script that `CPack` should use at package-time.
set(CPACK_PROJECT_CONFIG_FILE "${CMAKE_CURRENT_SOURCE_DIR}/CPackOptions.cmake")

# Include CPack (uses `CPACK_PROJECT_CONFIG_FILE`).
include(CPack)
