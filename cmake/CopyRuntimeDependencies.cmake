function(copy_runtime_dependencies target)

    # get_target_property(libs ${target} LINK_LIBRARIES)

    # set(target_dlls)

    # foreach(lib IN LISTS libs)

    #     if(TARGET ${lib})

    #         get_target_property(is_imported ${lib} IMPORTED)

    #         if(is_imported)

    #             foreach(prop
    #                 IMPORTED_LOCATION
    #                 IMPORTED_LOCATION_RELEASE
    #                 IMPORTED_LOCATION_DEBUG
    #                 IMPORTED_LOCATION_RELWITHDEBINFO
    #                 IMPORTED_LOCATION_MINSIZEREL
    #             )

    #                 get_target_property(loc ${lib} ${prop})

    #                 if(loc AND EXISTS "${loc}")
    #                     list(APPEND target_dlls "${loc}")
    #                 endif()

    #             endforeach()

    #         endif()

    #     endif()

    # endforeach()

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
            # "-Dknown_dlls=${target_dlls}"
            -P "${CMAKE_SOURCE_DIR}/cmake/CopyRuntimeDependenciesImpl.cmake"

        COMMAND_EXPAND_LISTS
    )

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:${target}>
            $<TARGET_FILE_DIR:${target}>
        COMMAND_EXPAND_LISTS
    )

endfunction()