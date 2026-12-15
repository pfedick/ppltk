# FindPPL7.cmake - Locate PPL7 library and its transitive dependencies
#
# Defines:
#   PPL7_FOUND
#   PPL7_INCLUDE_DIRS
#   PPL7_LIBRARIES
#   PPL7::ppl7 (IMPORTED target)

include(FindPackageHandleStandardArgs)

set(_ppl7_search_hints
    "$ENV{PPL7_ROOT}"
    "$ENV{HOME}"
    "$ENV{USERPROFILE}"
)

if(WIN32 AND DEFINED ENV{USERNAME})
    list(APPEND _ppl7_search_hints "C:/msys64/home/$ENV{USERNAME}")
endif()

list(APPEND _ppl7_search_hints "/usr/local" "/usr")

find_path(PPL7_INCLUDE_DIR
    NAMES ppl7.h
    HINTS ${_ppl7_search_hints}
    PATH_SUFFIXES include
)

find_library(PPL7_LIBRARY_RELEASE
    NAMES ppl7
    HINTS ${_ppl7_search_hints}
    PATH_SUFFIXES lib lib64
)

find_library(PPL7_LIBRARY_DEBUG
    NAMES ppl7-debug ppl7
    HINTS ${_ppl7_search_hints}
    PATH_SUFFIXES lib lib64
)

if(PPL7_LIBRARY_RELEASE)
    set(PPL7_LIBRARY "${PPL7_LIBRARY_RELEASE}")
elseif(PPL7_LIBRARY_DEBUG)
    set(PPL7_LIBRARY "${PPL7_LIBRARY_DEBUG}")
endif()

find_package_handle_standard_args(PPL7
    REQUIRED_VARS PPL7_LIBRARY PPL7_INCLUDE_DIR
)

if(PPL7_FOUND)
    set(PPL7_INCLUDE_DIRS "${PPL7_INCLUDE_DIR}")
    set(_ppl7_deps "")

    find_package(Threads QUIET)
    if(Threads_FOUND)
        list(APPEND _ppl7_deps Threads::Threads)
    endif()

    find_package(ZLIB QUIET)
    if(ZLIB_FOUND)
        list(APPEND _ppl7_deps ZLIB::ZLIB)
    endif()

    find_package(BZip2 QUIET)
    if(BZip2_FOUND)
        list(APPEND _ppl7_deps BZip2::BZip2)
    endif()

    find_package(Iconv QUIET)
    if(Iconv_FOUND)
        list(APPEND _ppl7_deps Iconv::Iconv)
    endif()

    find_package(OpenSSL QUIET)
    if(OpenSSL_FOUND)
        list(APPEND _ppl7_deps OpenSSL::SSL OpenSSL::Crypto)
    endif()

    find_package(JPEG QUIET)
    if(JPEG_FOUND)
        list(APPEND _ppl7_deps JPEG::JPEG)
    endif()

    find_package(PNG QUIET)
    if(PNG_FOUND)
        list(APPEND _ppl7_deps PNG::PNG)
    endif()

    find_package(Freetype QUIET)
    if(Freetype_FOUND)
        list(APPEND _ppl7_deps Freetype::Freetype)
    endif()

    find_package(SQLite3 QUIET)
    if(SQLite3_FOUND)
        if(TARGET SQLite3::SQLite3)
            list(APPEND _ppl7_deps SQLite3::SQLite3)
        elseif(TARGET SQLite::SQLite3)
            list(APPEND _ppl7_deps SQLite::SQLite3)
        endif()
    endif()

    find_package(CURL QUIET)
    if(CURL_FOUND)
        list(APPEND _ppl7_deps CURL::libcurl)
    endif()

    foreach(_extra_lib IN ITEMS pcre2-8 pcre2-16 idn2 turbojpeg mpg123 mp3lame vorbisfile vorbisenc vorbis ogg)
        find_library(_ppl7_extra_${_extra_lib}
            NAMES ${_extra_lib}
            HINTS ${_ppl7_search_hints}
            PATH_SUFFIXES lib lib64
        )
        if(_ppl7_extra_${_extra_lib})
            list(APPEND _ppl7_deps "${_ppl7_extra_${_extra_lib}}")
        endif()
    endforeach()

    if(WIN32)
        list(APPEND _ppl7_deps ws2_32)
    endif()

    set(PPL7_LIBRARIES "${PPL7_LIBRARY}" ${_ppl7_deps})

    if(NOT TARGET PPL7::ppl7)
        add_library(PPL7::ppl7 STATIC IMPORTED)
        set_target_properties(PPL7::ppl7 PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${PPL7_INCLUDE_DIR}"
            INTERFACE_LINK_LIBRARIES "${_ppl7_deps}"
        )
        if(PPL7_LIBRARY_RELEASE)
            set_property(TARGET PPL7::ppl7 APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
            set_target_properties(PPL7::ppl7 PROPERTIES
                IMPORTED_LOCATION_RELEASE "${PPL7_LIBRARY_RELEASE}"
            )
        endif()
        if(PPL7_LIBRARY_DEBUG)
            set_property(TARGET PPL7::ppl7 APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
            set_target_properties(PPL7::ppl7 PROPERTIES
                IMPORTED_LOCATION_DEBUG "${PPL7_LIBRARY_DEBUG}"
            )
        endif()
        if(NOT PPL7_LIBRARY_RELEASE)
            set_target_properties(PPL7::ppl7 PROPERTIES
                IMPORTED_LOCATION "${PPL7_LIBRARY_DEBUG}"
            )
        elseif(NOT PPL7_LIBRARY_DEBUG)
            set_target_properties(PPL7::ppl7 PROPERTIES
                IMPORTED_LOCATION "${PPL7_LIBRARY_RELEASE}"
            )
        endif()
    endif()

    mark_as_advanced(PPL7_INCLUDE_DIR PPL7_LIBRARY PPL7_LIBRARY_RELEASE PPL7_LIBRARY_DEBUG)
endif()
