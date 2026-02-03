# ============================================================================
# Engine Library (Raytracing Engine)
# ============================================================================

add_library(engine STATIC)

set_target_properties(engine PROPERTIES
        FOLDER "Libraries"
)

# ============================================================================
# SOURCE FILES
# ============================================================================

target_sources(engine PRIVATE
        camera.cpp
        ray.cpp
        scene.cpp
        renderer.cpp
)

# ============================================================================
# PUBLIC HEADERS
# ============================================================================

target_sources(engine PUBLIC
        FILE_SET HEADERS
        BASE_DIRS .
        FILES
        camera.h
        ray.h
        scene.h
        renderer.h
)

# ============================================================================
# INCLUDE DIRECTORIES
# ============================================================================

target_include_directories(engine PUBLIC
        .
)

target_include_directories(engine PRIVATE
        ${CMAKE_SOURCE_DIR}/lib/imgui
        ${CMAKE_SOURCE_DIR}/lib/OpenCL/inc
        ${CMAKE_SOURCE_DIR}/lib/glad
        ${CMAKE_SOURCE_DIR}/lib/glfw/include
        ${CMAKE_SOURCE_DIR}/lib/zlib
)

target_link_libraries(engine PUBLIC
        tmpl8
)

# ============================================================================
# COMPILER FLAGS
# ============================================================================

if(MSVC)
    target_compile_options(engine PRIVATE
            /W4 /EHsc /MP
            $<$<CONFIG:Release>:/O2 /Oi /Ot /arch:AVX2 /fp:fast /GS->
    )
endif()
