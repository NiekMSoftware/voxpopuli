# ============================================================================
# TMPL8 - Template Engine Library (Static Library)
# ============================================================================

add_library(tmpl8 STATIC)

set_target_properties(tmpl8 PROPERTIES
        FOLDER "Libraries"
)

# ============================================================================
# SOURCE FILES
# ============================================================================

target_sources(tmpl8 PRIVATE
        # Template/Engine sources
        template/tmpl8math.cpp
        template/surface.cpp
        template/opengl.cpp
        template/opencl.cpp
        template/camera.cpp
        template/ray.cpp
        template/scene.cpp
)

# ============================================================================
# PUBLIC HEADERS (exposed to consumers)
# ============================================================================

target_sources(tmpl8 PUBLIC
        FILE_SET HEADERS
        BASE_DIRS .
        FILES
        template/common.h
        template/opencl.h
        template/opengl.h
        template/template.h
        template/surface.h
        template/tmpl8math.h
        template/camera.h
        template/ray.h
        template/scene.h
)

# ============================================================================
# INCLUDE DIRECTORIES
# ============================================================================

target_include_directories(tmpl8 PUBLIC
        .
        template
)

target_include_directories(tmpl8 PRIVATE
        ${CMAKE_SOURCE_DIR}/lib
        ${CMAKE_SOURCE_DIR}/lib/imgui
        ${CMAKE_SOURCE_DIR}/lib/glad
        ${CMAKE_SOURCE_DIR}/lib/glfw/include
        ${CMAKE_SOURCE_DIR}/lib/OpenCL/inc
        ${CMAKE_SOURCE_DIR}/lib/zlib
)

# ============================================================================
# COMPILER FLAGS
# ============================================================================

if(MSVC)
    # Common flags
    target_compile_options(tmpl8 PRIVATE
            /W4                    # Warning level 4
            /EHsc                  # Synchronous exception handling
            /MP                    # Multi-processor compilation
    )

    # Debug configuration
    target_compile_options(tmpl8 PRIVATE
            $<$<CONFIG:Debug>:/Zi>      # Debug information
            $<$<CONFIG:Debug>:/Od>      # Disable optimization
            $<$<CONFIG:Debug>:/RTC1>    # Enable runtime checks
    )

    # Release configuration
    target_compile_options(tmpl8 PRIVATE
            $<$<CONFIG:Release>:/O2>         # Full optimization
            $<$<CONFIG:Release>:/Oi>         # Inline intrinsics
            $<$<CONFIG:Release>:/Ot>         # Favor speed
            $<$<CONFIG:Release>:/arch:AVX2>  # Advanced Vector Extensions 2
            $<$<CONFIG:Release>:/fp:fast>    # Fast floating point
    )

    # Runtime library settings
    target_compile_options(tmpl8 PRIVATE
            $<$<CONFIG:Debug>:/MDd>     # Multithreaded Debug DLL
            $<$<CONFIG:Release>:/MD>    # Multithreaded DLL
    )

    # Disable buffer security check in release
    target_compile_options(tmpl8 PRIVATE
            $<$<CONFIG:Release>:/GS->
    )
endif()

# ============================================================================
# PREPROCESSOR DEFINITIONS
# ============================================================================

target_compile_definitions(tmpl8 PRIVATE
        _CRT_SECURE_NO_DEPRECATE
        _WINDOWS
        $<$<CONFIG:Debug>:WIN32>
        $<$<CONFIG:Debug>:_DEBUG>
        $<$<CONFIG:Release>:WIN64>
        $<$<CONFIG:Release>:NDEBUG>
)