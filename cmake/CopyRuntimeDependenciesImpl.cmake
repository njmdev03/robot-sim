# Copy DLLs required by an executable.

set(DLLS)

# Copy CMake-known runtime DLLs
foreach(dll IN LISTS known_dlls)
    if(EXISTS "${dll}")
        list(APPEND DLLS "${dll}")
    endif()
endforeach()

# Discover imported DLLs using objdump
get_filename_component(compiler_dir "${compiler_bin}" DIRECTORY)

execute_process(
    COMMAND objdump -p "${target_file}"
    OUTPUT_VARIABLE objdump_output
    ERROR_QUIET
)

string(REGEX MATCHALL
    "DLL Name: ([^\r\n]+)"
    imported_dlls
    "${objdump_output}"
)

foreach(line IN LISTS imported_dlls)

    string(REGEX REPLACE
        "DLL Name: "
        ""
        dll_name
        "${line}"
    )

    # Ignore Windows system DLLs
    if(dll_name MATCHES "^(api-ms-|ext-ms-|kernel32|user32|advapi32|shell32|ole32|oleaut32)")
        continue()
    endif()

    # Search the compiler bin directory
    set(candidate "${compiler_bin}/${dll_name}")

    if(EXISTS "${candidate}")
        list(APPEND DLLS "${candidate}")
    endif()

endforeach()

# Remove duplicates
list(REMOVE_DUPLICATES DLLS)

# Copy everything found
if(DLLS)
    execute_process(
        COMMAND ${CMAKE_COMMAND}
            -E copy_if_different
            ${DLLS}
            "${target_dir}"
    )
endif()
