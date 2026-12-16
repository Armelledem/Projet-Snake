# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

if(EXISTS "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/terminal_ctrl-populate-gitclone-lastrun.txt" AND EXISTS "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/terminal_ctrl-populate-gitinfo.txt" AND
  "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/terminal_ctrl-populate-gitclone-lastrun.txt" IS_NEWER_THAN "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/terminal_ctrl-populate-gitinfo.txt")
  message(STATUS
    "Avoiding repeated git clone, stamp file is up to date: "
    "'/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/terminal_ctrl-populate-gitclone-lastrun.txt'"
  )
  return()
endif()

execute_process(
  COMMAND ${CMAKE_COMMAND} -E rm -rf "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-src"
  RESULT_VARIABLE error_code
)
if(error_code)
  message(FATAL_ERROR "Failed to remove directory: '/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-src'")
endif()

# try the clone 3 times in case there is an odd git clone issue
set(error_code 1)
set(number_of_tries 0)
while(error_code AND number_of_tries LESS 3)
  execute_process(
    COMMAND "/usr/bin/git"
            clone --no-checkout --config "advice.detachedHead=false" "https://github.com/dsmtE/terminal_ctrl" "terminal_ctrl-src"
    WORKING_DIRECTORY "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps"
    RESULT_VARIABLE error_code
  )
  math(EXPR number_of_tries "${number_of_tries} + 1")
endwhile()
if(number_of_tries GREATER 1)
  message(STATUS "Had to git clone more than once: ${number_of_tries} times.")
endif()
if(error_code)
  message(FATAL_ERROR "Failed to clone repository: 'https://github.com/dsmtE/terminal_ctrl'")
endif()

execute_process(
  COMMAND "/usr/bin/git"
          checkout "a911d289c86f812f02de5e16b4d39992b1d117cd" --
  WORKING_DIRECTORY "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-src"
  RESULT_VARIABLE error_code
)
if(error_code)
  message(FATAL_ERROR "Failed to checkout tag: 'a911d289c86f812f02de5e16b4d39992b1d117cd'")
endif()

set(init_submodules TRUE)
if(init_submodules)
  execute_process(
    COMMAND "/usr/bin/git" 
            submodule update --recursive --init 
    WORKING_DIRECTORY "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-src"
    RESULT_VARIABLE error_code
  )
endif()
if(error_code)
  message(FATAL_ERROR "Failed to update submodules in: '/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-src'")
endif()

# Complete success, update the script-last-run stamp file:
#
execute_process(
  COMMAND ${CMAKE_COMMAND} -E copy "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/terminal_ctrl-populate-gitinfo.txt" "/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/terminal_ctrl-populate-gitclone-lastrun.txt"
  RESULT_VARIABLE error_code
)
if(error_code)
  message(FATAL_ERROR "Failed to copy script-last-run stamp file: '/home/armelle/Documents/IMAC/Projet Snake S1/build/_deps/terminal_ctrl-subbuild/terminal_ctrl-populate-prefix/src/terminal_ctrl-populate-stamp/terminal_ctrl-populate-gitclone-lastrun.txt'")
endif()
