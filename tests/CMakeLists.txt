set(CODEMAP_FIXTURES "${CMAKE_CURRENT_SOURCE_DIR}/fixtures")
set(CODEMAP_EXPECTED "${CMAKE_CURRENT_SOURCE_DIR}/expected")
set(CODEMAP_RUNNER   "${CMAKE_CURRENT_SOURCE_DIR}/RunCodemap.cmake")

# codemap_test(<name> EXIT <code> [ARGS ...] [WORKDIR <dir>] [STDOUT <file>]
#              [STDOUT_EMPTY] [STDERR_REGEX ...] [STDERR_EMPTY] [LABELS ...])
function(codemap_test name)
    cmake_parse_arguments(T "STDOUT_EMPTY;STDERR_EMPTY" "EXIT;WORKDIR;STDOUT" "ARGS;STDERR_REGEX;LABELS" ${ARGN})

    if(NOT T_WORKDIR)
        set(T_WORKDIR "${CODEMAP_FIXTURES}")
    endif()

    # Lists are passed to the runner with "|" separators and rebuilt there,
    # because ";" would split the -D argument.
    string(REPLACE ";" "|" args_escaped "${T_ARGS}")
    string(REPLACE ";" "|" regex_escaped "${T_STDERR_REGEX}")

    set(defines
        "-DCODEMAP=$<TARGET_FILE:codemap>"
        "-DEXPECTED_EXIT=${T_EXIT}"
        "-DWORKDIR=${T_WORKDIR}"
        "-DARGS_ESCAPED=${args_escaped}"
        "-DSTDERR_REGEX_ESCAPED=${regex_escaped}"
    )
    if(T_STDOUT)
        list(APPEND defines "-DEXPECTED_STDOUT=${CODEMAP_EXPECTED}/${T_STDOUT}")
    endif()
    if(T_STDOUT_EMPTY)
        list(APPEND defines "-DSTDOUT_EMPTY=TRUE")
    endif()
    if(T_STDERR_EMPTY)
        list(APPEND defines "-DSTDERR_EMPTY=TRUE")
    endif()

    add_test(NAME "codemap.${name}" COMMAND "${CMAKE_COMMAND}" ${defines} -P "${CODEMAP_RUNNER}")
    if(T_LABELS)
        set_tests_properties("codemap.${name}" PROPERTIES LABELS "${T_LABELS}")
    endif()
endfunction()

# ---- Command-line handling ------------------------------------------------

codemap_test(cli.no_arguments
    EXIT 2 STDOUT_EMPTY
    STDERR_REGEX "Usage: .* <source-file>"
    LABELS cli)

codemap_test(cli.help
    EXIT 0 ARGS --help STDOUT_EMPTY
    STDERR_REGEX "Usage: .* <source-file>"
    LABELS cli)

codemap_test(cli.missing_source_file
    EXIT 2 ARGS does_not_exist.cpp STDOUT_EMPTY
    STDERR_REGEX "source file not found: does_not_exist.cpp"
    LABELS cli)

codemap_test(cli.directory_is_not_a_source_file
    EXIT 2 ARGS include STDOUT_EMPTY
    STDERR_REGEX "source file not found: include"
    LABELS cli)

codemap_test(cli.relative_path
    EXIT 0 ARGS direct_call.cpp STDOUT direct_call.txt STDERR_EMPTY
    LABELS cli)

codemap_test(cli.absolute_path_from_other_directory
    EXIT 0 ARGS "${CODEMAP_FIXTURES}/direct_call.cpp" WORKDIR "${CMAKE_CURRENT_BINARY_DIR}"
    STDOUT direct_call.txt STDERR_EMPTY
    LABELS cli)

codemap_test(cli.compiler_args_forwarded
    EXIT 0 ARGS requires_define.cpp -DCODEMAP_FLAG STDOUT requires_define.txt STDERR_EMPTY
    LABELS cli)

codemap_test(cli.compiler_args_required
    EXIT 1 ARGS requires_define.cpp
    STDERR_REGEX "requires_define.cpp:3:2: error: \"CODEMAP_FLAG is not defined\""
    LABELS cli)

# ---- Extraction ------------------------------------------------------------

codemap_test(extract.direct_call
    EXIT 0 ARGS direct_call.cpp STDOUT direct_call.txt STDERR_EMPTY
    LABELS extract)

codemap_test(extract.indirect_call_skipped
    EXIT 0 ARGS indirect_call.cpp STDOUT indirect_call.txt STDERR_EMPTY
    LABELS extract)

codemap_test(extract.global_initializer_call_skipped
    EXIT 0 ARGS global_initializer.cpp STDOUT global_initializer.txt STDERR_EMPTY
    LABELS extract)

codemap_test(extract.records
    EXIT 0 ARGS records.cpp STDOUT records.txt STDERR_EMPTY
    LABELS extract)

# Currently fails: CodemapVisitor overrides TraverseFunctionDecl only, and
# methods are dispatched through TraverseCXXMethodDecl, so no caller is set.
codemap_test(extract.method_call
    EXIT 0 ARGS method_call.cpp STDOUT method_call.txt STDERR_EMPTY
    LABELS extract known-bug)

# ---- Parse failures --------------------------------------------------------

codemap_test(failure.missing_header
    EXIT 1 ARGS missing_header.cpp STDOUT missing_header.txt
    STDERR_REGEX
        "missing_header.cpp:3:10: fatal error: 'codemap_missing_header.h' file not found"
        " - in \"[^\"]*missing_header.cpp\""
    LABELS failure)

codemap_test(failure.error_in_included_header
    EXIT 1 ARGS header_error.cpp STDOUT header_error.txt
    STDERR_REGEX
        "include/broken.h:4:23: error: use of undeclared identifier 'undeclared_identifier'"
        " - in \"[^\"]*header_error.cpp\""
    LABELS failure)
