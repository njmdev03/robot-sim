function(copy_runtime_dependencies target)
    if(WIN32)

        get_filename_component(
            COMPILER_BIN
            "${CMAKE_CXX_COMPILER}"
            DIRECTORY
        )

        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND}
                -Dtarget_dir="$<TARGET_FILE_DIR:${target}>"
                -Dcompiler_bin="${COMPILER_BIN}"
                -Dtarget_file="$<TARGET_FILE:${target}>"
                -P "${CMAKE_SOURCE_DIR}/cmake/CopyRuntimeDependenciesImpl.cmake"

            COMMAND_EXPAND_LISTS
        )

        if("$<TARGET_RUNTIME_DLLS:${target}>")

            add_custom_command(TARGET ${target} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    $<TARGET_RUNTIME_DLLS:${target}>
                    $<TARGET_FILE_DIR:${target}>
                COMMAND_EXPAND_LISTS
            )

        endif()

    endif()

endfunction()