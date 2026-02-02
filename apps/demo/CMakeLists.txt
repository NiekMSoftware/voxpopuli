# ============================================================================
# demo - Voxel Raytracing demo
# ============================================================================

add_executable(demo)

set_target_properties(demo PROPERTIES
        FOLDER "Applications"
)

# ============================================================================
# SOURCE FILES
# ============================================================================

target_sources(demo PRIVATE
        # Application sources
        main.cpp
        renderer.cpp

        # ImGui sources
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_draw.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_tables.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_widgets.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_impl_glfw.cpp
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_impl_opengl3.cpp
)

# ============================================================================
# HEADER FILES
# ============================================================================

target_sources(demo PRIVATE
        # ImGui headers
        ${CMAKE_SOURCE_DIR}/lib/imgui/imconfig.h
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui.h
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_impl_glfw.h
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_impl_opengl3.h
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_impl_opengl3_loader.h
        ${CMAKE_SOURCE_DIR}/lib/imgui/imgui_internal.h
        ${CMAKE_SOURCE_DIR}/lib/imgui/imstb_rectpack.h
        ${CMAKE_SOURCE_DIR}/lib/imgui/imstb_textedit.h
        ${CMAKE_SOURCE_DIR}/lib/imgui/imstb_truetype.h

        # Application headers
        renderer.h
)

# ============================================================================
# INCLUDE DIRECTORIES
# ============================================================================

target_include_directories(demo PRIVATE
        .
        ${CMAKE_SOURCE_DIR}/tmpl8
        ${CMAKE_SOURCE_DIR}/lib
        ${CMAKE_SOURCE_DIR}/lib/imgui
        ${CMAKE_SOURCE_DIR}/lib/glad
        ${CMAKE_SOURCE_DIR}/lib/glfw/include
        ${CMAKE_SOURCE_DIR}/lib/OpenCL/inc
        ${CMAKE_SOURCE_DIR}/lib/zlib
        ${CMAKE_SOURCE_DIR}/lib/tmpl8/template
)

# ============================================================================
# LINK LIBRARIES
# ============================================================================

# Link against tmpl8 library
target_link_libraries(demo PRIVATE tmpl8)

# Find and link system libraries
target_link_libraries(demo PRIVATE
        winmm.lib
        advapi32.lib
        user32.lib
        gdi32.lib
        shell32.lib
        OpenGL32.lib
)

# Link library directories
target_link_directories(demo PRIVATE
        ${CMAKE_SOURCE_DIR}/lib/glfw/lib-vc2022
        ${CMAKE_SOURCE_DIR}/lib/zlib
        ${CMAKE_SOURCE_DIR}/lib/OpenCL/lib
)

# Link third-party libraries
target_link_libraries(demo PRIVATE
        glfw3.lib
        OpenCL.lib
        libz-static.lib
)

# ============================================================================
# COMPILER FLAGS
# ============================================================================

if(MSVC)
    # Common flags
    target_compile_options(demo PRIVATE
            /W4                    # Warning level 4
            /EHsc                  # Synchronous exception handling
            /MP                    # Multi-processor compilation
    )

    # Debug configuration
    target_compile_options(demo PRIVATE
            $<$<CONFIG:Debug>:/Zi>      # Debug information
            $<$<CONFIG:Debug>:/Od>      # Disable optimization
            $<$<CONFIG:Debug>:/RTC1>    # Enable runtime checks
    )

    # Release configuration
    target_compile_options(demo PRIVATE
            $<$<CONFIG:Release>:/O2>         # Full optimization
            $<$<CONFIG:Release>:/Oi>         # Inline intrinsics
            $<$<CONFIG:Release>:/Ot>         # Favor speed
            $<$<CONFIG:Release>:/arch:AVX2>  # Advanced Vector Extensions 2
            $<$<CONFIG:Release>:/fp:fast>    # Fast floating point
    )

    # Runtime library settings
    target_compile_options(demo PRIVATE
            $<$<CONFIG:Debug>:/MDd>     # Multithreaded Debug DLL
            $<$<CONFIG:Release>:/MD>    # Multithreaded DLL
    )

    # Disable buffer security check in release
    target_compile_options(demo PRIVATE
            $<$<CONFIG:Release>:/GS->
    )
endif()

# ============================================================================
# PREPROCESSOR DEFINITIONS
# ============================================================================

target_compile_definitions(demo PRIVATE
        _CRT_SECURE_NO_DEPRECATE
        _WINDOWS
        $<$<CONFIG:Debug>:WIN32>
        $<$<CONFIG:Debug>:_DEBUG>
        $<$<CONFIG:Release>:WIN64>
        $<$<CONFIG:Release>:NDEBUG>
)

# ============================================================================
# LINKER FLAGS
# ============================================================================

if(MSVC)
    # Subsystem configuration (template.cpp provides main(), not WinMain)
    target_link_options(demo PRIVATE /SUBSYSTEM:CONSOLE)

    # Disable ASLR for consistency
    target_link_options(demo PRIVATE /DYNAMICBASE:NO)

    # Release-specific link flags
    target_link_options(demo PRIVATE
            $<$<CONFIG:Release>:/OPT:REF>
            $<$<CONFIG:Release>:/OPT:ICF>
    )
endif()

# ============================================================================
# OUTPUT FILENAME CONFIGURATION
# ============================================================================

# Apply debug suffix for debug builds
set_target_properties(demo PROPERTIES
        DEBUG_POSTFIX "_debug"
)