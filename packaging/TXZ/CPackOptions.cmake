set(CPACK_ARCHIVE_COMPONENT_INSTALL ON)
set(CPACK_COMPONENTS_GROUPING ONE_PER_GROUP)  # see `cpack_add_component_group` at top-level

# Naming: Platform
if(WIN32)
    set(_platform "windows")
elseif(APPLE)
    set(_platform "macos")
elseif(UNIX)
    set(_platform "linux")
else()
    set(_platform "unknown")
endif()

# Naming: Architecture
# - Uses `amd64` rather than `x86_64` to match other packages
string(TOLOWER "${CPACK_OPYN_CMAKE_SYSTEM_PROCESSOR}" _arch)
if(_arch STREQUAL "x86_64")
    set(_arch "amd64")
endif()

set(CPACK_ARCHIVE_EVERYTHING_FILE_NAME
    "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-${_platform}-${_arch}"
)
if(CPACK_OPYN_BUILD_DOCS)
    set(CPACK_ARCHIVE_DOCUMENTATION_FILE_NAME
        "${CPACK_PACKAGE_NAME}-${CPACK_PACKAGE_VERSION}-docs"
    )
endif()

unset(_platform)
unset(_arch)
