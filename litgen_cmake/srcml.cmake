# srcML uses CMAKE_SOURCE_DIR for its own sources, so configure it as a top-level project.
include(ExternalProject)
find_package(LibXml2 REQUIRED)
find_package(LibXslt REQUIRED)
find_package(Iconv REQUIRED)
find_package(Threads REQUIRED)

# Like upstream, leave the SDK's usr/include in its default position after libc++.
if(APPLE)
    foreach(dep LibXslt::LibXslt LibXslt::LibExslt)
        get_target_property(includes ${dep} INTERFACE_INCLUDE_DIRECTORIES)
        if(includes)
            list(FILTER includes EXCLUDE REGEX "/SDKs/[^/]+\\.sdk/usr/include/?$")
            set_property(TARGET ${dep} PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${includes}")
        endif()
    endforeach()
endif()

set(srcml_source "${CMAKE_CURRENT_SOURCE_DIR}/external/srcML")
set(srcml_build "${CMAKE_CURRENT_BINARY_DIR}/srcml")
set(srcml_args -DBUILD_CLIENT=OFF -DBUILD_CLIENT_TESTS=OFF -DBUILD_SHARED_LIBS=OFF -DCMAKE_INSTALL_PREFIX=<INSTALL_DIR>)
if(VCPKG_TARGET_TRIPLET)
    list(APPEND srcml_args -DVCPKG_MANIFEST_MODE=OFF)
endif()
foreach(var CMAKE_TOOLCHAIN_FILE VCPKG_TARGET_TRIPLET CMAKE_BUILD_TYPE CMAKE_OSX_ARCHITECTURES
            CMAKE_OSX_DEPLOYMENT_TARGET CMAKE_OSX_SYSROOT CMAKE_CXX_COMPILER CMAKE_C_COMPILER)
    if(DEFINED ${var})
        string(REPLACE ";" "|" value "${${var}}")
        list(APPEND srcml_args "-D${var}=${value}")
    endif()
endforeach()

# With libxml2 2.13, xmlwriter.h no longer provides XML_ERR_NO_MEMORY to srcMLOutput.cpp.
if(LIBXML2_VERSION_STRING MATCHES "^2[.]13[.]" AND NOT MSVC)
    list(APPEND srcml_args "-DCMAKE_PROJECT_srcML_INCLUDE=${CMAKE_CURRENT_LIST_DIR}/srcml_xmlerror.cmake")
endif()

if(MSVC)
    # Upstream's parser includes iconv.h without linking the Iconv target.
    list(APPEND srcml_args "-DCMAKE_CXX_FLAGS_INIT=/bigobj /DWIN32 /DNOMINMAX /I\"${Iconv_INCLUDE_DIR}\"")
    set(srcml_archive libsrcml_static.lib)
else()
    set(srcml_archive libsrcml.a)
endif()
if(CMAKE_CONFIGURATION_TYPES)
    set(srcml_archive "$<CONFIG>/${srcml_archive}")
endif()
set(srcml_archive "${srcml_build}/bin/${srcml_archive}")

ExternalProject_Add(srcml_build_project
    SOURCE_DIR "${srcml_source}"
    BINARY_DIR "${srcml_build}"
    LIST_SEPARATOR |
    CMAKE_ARGS ${srcml_args}
    BUILD_COMMAND ${CMAKE_COMMAND} --build <BINARY_DIR> --config $<CONFIG> --target libsrcml_static
    BUILD_ALWAYS ON
    BUILD_BYPRODUCTS "${srcml_archive}"
    INSTALL_COMMAND ""
)

add_library(libsrcml_static INTERFACE)
add_dependencies(libsrcml_static srcml_build_project)
target_include_directories(libsrcml_static INTERFACE
    "${srcml_source}/src/libsrcml" "${srcml_source}/src/parser"
    "${srcml_source}/src/antlr" "${srcml_build}/parser")
target_link_libraries(libsrcml_static INTERFACE "${srcml_archive}"
    LibXml2::LibXml2 LibXslt::LibXslt LibXslt::LibExslt Iconv::Iconv Threads::Threads)
