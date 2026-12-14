# Runs the codemap executable once and checks its observable behavior.
#
# Invoked by CTest as: cmake -D<var>=<value>... -P RunCodemap.cmake
#
# Required:
#   CODEMAP          path to the codemap executable
#   EXPECTED_EXIT    expected process exit code
# Optional:
#   ARGS_ESCAPED          |-separated arguments passed to codemap
#   WORKDIR          working directory for the run
#   EXPECTED_STDOUT  file whose content must equal stdout exactly
#   STDOUT_EMPTY     if TRUE, stdout must be empty
#   STDERR_REGEX_ESCAPED  |-separated regexes that must all match stderr
#   STDERR_EMPTY     if TRUE, stderr must be empty

foreach(required CODEMAP EXPECTED_EXIT)
    if(NOT DEFINED ${required})
        message(FATAL_ERROR "RunCodemap.cmake: ${required} is not set")
    endif()
endforeach()

# Lists arrive "|"-separated (see tests/CMakeLists.txt).
if(DEFINED ARGS_ESCAPED AND NOT ARGS_ESCAPED STREQUAL "")
    string(REPLACE "|" ";" ARGS "${ARGS_ESCAPED}")
endif()
if(DEFINED STDERR_REGEX_ESCAPED AND NOT STDERR_REGEX_ESCAPED STREQUAL "")
    string(REPLACE "|" ";" STDERR_REGEX "${STDERR_REGEX_ESCAPED}")
endif()

if(NOT DEFINED WORKDIR)
    set(WORKDIR "${CMAKE_CURRENT_LIST_DIR}")
endif()

execute_process(
    COMMAND "${CODEMAP}" ${ARGS}
    WORKING_DIRECTORY "${WORKDIR}"
    RESULT_VARIABLE actual_exit
    OUTPUT_VARIABLE actual_stdout
    ERROR_VARIABLE actual_stderr
)

set(failures "")

if(NOT actual_exit STREQUAL EXPECTED_EXIT)
    string(APPEND failures "exit code: expected ${EXPECTED_EXIT}, got ${actual_exit}\n")
endif()

if(DEFINED EXPECTED_STDOUT)
    file(READ "${EXPECTED_STDOUT}" expected_stdout)
    if(NOT actual_stdout STREQUAL expected_stdout)
        string(APPEND failures
            "stdout differs from ${EXPECTED_STDOUT}\n"
            "--- expected ---\n${expected_stdout}"
            "--- actual ---\n${actual_stdout}")
    endif()
endif()

if(STDOUT_EMPTY AND NOT actual_stdout STREQUAL "")
    string(APPEND failures "stdout: expected empty, got:\n${actual_stdout}")
endif()

foreach(pattern IN LISTS STDERR_REGEX)
    if(NOT actual_stderr MATCHES "${pattern}")
        string(APPEND failures "stderr does not match regex: ${pattern}\n")
    endif()
endforeach()

if(STDERR_EMPTY AND NOT actual_stderr STREQUAL "")
    string(APPEND failures "stderr: expected empty, got:\n${actual_stderr}")
endif()

if(failures)
    # NOTICE prints verbatim; FATAL_ERROR would reflow the record diff.
    message(NOTICE
        "codemap ${ARGS} (in ${WORKDIR})\n${failures}"
        "--- stderr ---\n${actual_stderr}")
    message(FATAL_ERROR "codemap test failed")
endif()
