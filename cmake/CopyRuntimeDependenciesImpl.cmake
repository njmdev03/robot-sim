set(DLLS)

# Get imported DLL names from executable
execute_process(
    COMMAND "objdump"
        -p
        "${target_file}"

    OUTPUT_VARIABLE objdump_output
)

string(REGEX MATCHALL
    "DLL Name: [^\r\n]+"
    imported_dlls
    "${objdump_output}"
)

# Search locations
set(search_paths
    "${compiler_bin}"
)

# message("Imported DLLs:")
# foreach(line IN LISTS imported_dlls)
#     message("  ${line}")
# endforeach()

# message("Search paths:")
# foreach(path IN LISTS search_paths)
#     message("  ${path}")
# endforeach()

foreach(line IN LISTS imported_dlls)

    string(REPLACE
        "DLL Name: "
        ""
        dll
        "${line}"
    )

    # Ignore Windows system DLLs
    if(dll MATCHES
        "^(api-ms-|ext-ms-|KERNEL32|USER32|ADVAPI32|SHELL32|OLE32)")
        continue()
    endif()

    message("Searching for ${dll}")

    foreach(path IN LISTS search_paths)
        message("  checking ${path}/${dll}")

        if(EXISTS "${path}/${dll}")
            message("FOUND ${path}/${dll}")
        endif()
    endforeach()

    foreach(path IN LISTS search_paths)

        if(EXISTS "${path}/${dll}")

            list(APPEND DLLS "${path}/${dll}")
            break()

        endif()

    endforeach()

endforeach()

list(REMOVE_DUPLICATES DLLS)

if(DLLS)

    execute_process(
        COMMAND ${CMAKE_COMMAND}
            -E copy_if_different
            ${DLLS}
            "${target_dir}"
    )

endif()
