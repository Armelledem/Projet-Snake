# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-src"
  "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-build"
  "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix"
  "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/tmp"
  "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp"
  "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src"
  "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp${cfgdir}") # cfgdir has leading slash
endif()
