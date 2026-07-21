function(copy_runtime_dependencies target)

    get_filename_component(COMPILER_BIN
        "${CMAKE_CXX_COMPILER}"
        DIRECTORY
    )

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND}
            -Dtarget_file="$<TARGET_FILE:${target}>"
            -Dtarget_dir="$<TARGET_FILE_DIR:${target}>"
            -Dcompiler_bin="${COMPILER_BIN}"
            -P "${CMAKE_SOURCE_DIR}/cmake/CopyRuntimeDependenciesImpl.cmake"
    )

endfunction()