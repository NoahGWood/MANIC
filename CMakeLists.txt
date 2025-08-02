cmake_minimum_required(VERSION 3.10)
project(MANIC)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fvisibility=default")

# Build shaders first (optionally)
option(MANIC_BUILD_SHADERS "Build BGFX shaders using shaderc" OFF)
set(BGFX_CONFIG_DEBUG 1)

if (MANIC_BUILD_SHADERS)
    find_program(SHADERC_EXECUTABLE NAMES shaderc)

    if (NOT SHADERC_EXECUTABLE)
        message(FATAL_ERROR "shaderc not found! Install BGFX's shaderc tool.")
    endif()

    file(GLOB SHADERS_SRC CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/shaders/*.sc")
    # Exclude ALL varying files
    list(FILTER SHADERS_SRC EXCLUDE REGEX "varying.*\\.def\\.sc$")
    
    foreach(SHADER ${SHADERS_SRC})
        get_filename_component(SHADER_NAME ${SHADER} NAME_WE)
        get_filename_component(EXT ${SHADER} EXT)
        string(REPLACE ".sc" "" STAGE ${EXT}) # vert or frag
        string(REPLACE "." "" STAGE ${STAGE}) # vert or frag
        message("SHADER: ${SHADER} NAME: ${SHADER_NAME} EXT:  ${EXT} STAGE: ${STAGE}")
        set(VARYING_FILE "${CMAKE_SOURCE_DIR}/shaders/varying.${SHADER_NAME}.def.sc")
        if (NOT EXISTS ${VARYING_FILE})
            set(VARYING_FILE "${CMAKE_SOURCE_DIR}/shaders/varying.def.sc")
            message("No varying found for: ${SHADER_NAME}, using default varying.")
        endif()
        add_custom_command(
            OUTPUT ${CMAKE_SOURCE_DIR}/shaders_bin/${SHADER_NAME}.${STAGE}.bin
            COMMAND ${SHADERC_EXECUTABLE}
                    -f ${SHADER}
                    -o ${CMAKE_SOURCE_DIR}/shaders_bin/${SHADER_NAME}.${STAGE}.bin
                    --type ${STAGE}
                    -i ${CMAKE_SOURCE_DIR}/vendor/bgfx/bgfx/src/
                    -i ${CMAKE_SOURCE_DIR}/vendor/bgfx/bgfx/examples/common
                    -i ${CMAKE_SOURCE_DIR}/shaders
                    --varyingdef ${VARYING_FILE}
                    --platform linux
                    --profile 430
                    --O 0
            DEPENDS ${SHADER}
        )

        list(APPEND COMPILED_SHADERS ${CMAKE_SOURCE_DIR}/shaders_bin/${SHADER_NAME}.${STAGE}.bin)
    endforeach()

    add_custom_target(build_shaders ALL DEPENDS ${COMPILED_SHADERS})
endif()

#spdlog
add_library(spdlog::spdlog_header_only INTERFACE IMPORTED GLOBAL)
add_library(spdlog INTERFACE)
target_include_directories(spdlog INTERFACE vendor/spdlog/include)
add_library(spdlog::spdlog ALIAS spdlog)

#DearImGui
# ImGui
file(GLOB IMGUI_SOURCES
    vendor/imgui/*.cpp
    vendor/imgui/backends/imgui_impl_sdl2.cpp
    vendor/imgui/misc/cpp/imgui_stdlib.cpp
    # vendor/imgui/backends/imgui_impl_opengl3.cpp
    # vendor/imnodes/*.cpp
    vendor/ImGuizmo/*.cpp
)

add_library(imgui STATIC ${IMGUI_SOURCES})
target_include_directories(imgui PUBLIC
    vendor/imgui
    vendor/imgui/backends
    vendor/SDL2/include
    # vendor/imnodes
    vendor/ImGuizmo
)

# GLM
# add_subdirectory(vendor/glm)

# BGFX
add_subdirectory(vendor/bgfx)

file(GLOB_RECURSE LIB_SOURCES src/*.cpp)
list(FILTER LIB_SOURCES EXCLUDE REGEX "src/editor/.*|src/main\\.cpp")
file(GLOB_RECURSE EDITOR_SOURCES src/editor/*.cpp)

# Library
add_library(libnmanic ${LIB_SOURCES})
target_include_directories(libnmanic PUBLIC
    include
    vendor/spdlog/include
    vendor/entt/single_include
    vendor/SDL2/include
    vendor/glm
    vendor/imgui
)
target_link_libraries(libnmanic PUBLIC
    spdlog::spdlog
    SDL2
    bgfx
    bimg
    bx
    imgui
)

# Main Application
add_executable(manic ${EDITOR_SOURCES})
target_include_directories(manic PRIVATE
    include/
    # vendor/spdlog/include
    # vendor/SDL2/include
    # vendor/imgui
    # vendor/json/single_include
    # vendor/entt/single_include
    # vendor/glm
)
target_link_libraries(manic PUBLIC
    libnmanic
)
