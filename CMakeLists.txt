cmake_minimum_required(VERSION 3.16)

project(pinyinmatch VERSION 1.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(PkgConfig REQUIRED)
pkg_check_modules(LibPinyin REQUIRED IMPORTED_TARGET libpinyin)
pkg_get_variable(LIBPINYIN_PKG_DATA_DIR libpinyin pkgdatadir)

if(EXISTS "${LIBPINYIN_PKG_DATA_DIR}/table.conf")
    set(LIBPINYIN_DATA_DIR "${LIBPINYIN_PKG_DATA_DIR}")
elseif(EXISTS "${LIBPINYIN_PKG_DATA_DIR}/data/table.conf")
    set(LIBPINYIN_DATA_DIR "${LIBPINYIN_PKG_DATA_DIR}/data")
else()
    message(FATAL_ERROR
        "Cannot find table.conf under libpinyin pkgdatadir: ${LIBPINYIN_PKG_DATA_DIR}"
    )
endif()

qt_standard_project_setup()

qt_add_executable(pinyinmatch
    test.cpp
    pinyinmatch.cpp
)

target_compile_definitions(pinyinmatch PRIVATE
    LIBPINYIN_DATA_DIR="${LIBPINYIN_DATA_DIR}"
)

target_link_libraries(pinyinmatch PRIVATE
    Qt6::Core
    PkgConfig::LibPinyin
)

include(CTest)
if(BUILD_TESTING)
    add_test(NAME pinyinmatch COMMAND pinyinmatch)
endif()

install(TARGETS pinyinmatch DESTINATION bin)
