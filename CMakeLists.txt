# Copyright 2019-2025 namazso <admin@namazso.eu>
# This file is part of OpenHashTab.
#
# OpenHashTab is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
#
# OpenHashTab is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with OpenHashTab.  If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 3.31)

project(OpenHashTab LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Pass /Zi manually below; CMake's default debug flag breaks when clang-cl assembles .S files.
set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "")

option(OHT_DEBUG_SYMBOLS "Generate debug symbols and PDB files" ON)
add_compile_options(
        "$<$<COMPILE_LANGUAGE:C,CXX>:-flto;/guard:cf>"
)
if (OHT_DEBUG_SYMBOLS)
    add_compile_options("$<$<COMPILE_LANGUAGE:C,CXX>:/Zi>")
    add_link_options(/DEBUG /PDBALTPATH:%_PDB%)
endif ()

add_link_options(
        /BREPRO
        /FILEALIGN:0x1000
        /cetcompat
        /guard:cf
        /OPT:REF
        /OPT:ICF=10
        # Static CRT with dynamic UCRT (hybrid CRT)
        /NODEFAULTLIB:libucrt$<$<CONFIG:Debug>:d>.lib
        /DEFAULTLIB:ucrt$<$<CONFIG:Debug>:d>.lib
)

set(PACKAGED_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

enable_testing()

add_subdirectory(OpenHashTab)
