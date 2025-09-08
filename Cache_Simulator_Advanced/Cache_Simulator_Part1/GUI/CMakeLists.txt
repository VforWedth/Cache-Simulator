cmake_minimum_required(VERSION 3.16)
project(CacheSimulatorGUI)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenGL
find_package(OpenGL REQUIRED)

# Manual dependency paths
set(DEPS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/deps)

# Dependency directories
set(GLFW_DIR ${DEPS_DIR}/glfw/glfw-3.4.bin.WIN64)
set(IMGUI_DIR ${DEPS_DIR}/imgui)
set(IMPLOT_DIR ${DEPS_DIR}/implot)

# Check if dependencies exist
if(NOT EXISTS ${GLFW_DIR})
    message(FATAL_ERROR "GLFW not found at ${GLFW_DIR}. Please extract GLFW to GUI/deps/glfw/")
endif()

if(NOT EXISTS ${IMGUI_DIR})
    message(FATAL_ERROR "Dear ImGui not found at ${IMGUI_DIR}. Please extract ImGui to GUI/deps/imgui/")
endif()

if(NOT EXISTS ${IMPLOT_DIR})
    message(FATAL_ERROR "ImPlot not found at ${IMPLOT_DIR}. Please extract ImPlot to GUI/deps/implot/")
endif()

# Dear ImGui source files
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp
)

# ImPlot source files
set(IMPLOT_SOURCES
    ${IMPLOT_DIR}/implot.cpp
    ${IMPLOT_DIR}/implot_items.cpp
)

# Include directories
include_directories(${IMGUI_DIR})
include_directories(${IMGUI_DIR}/backends)
include_directories(${IMPLOT_DIR})
include_directories(${GLFW_DIR}/include)
include_directories(../Source_files)

# Source files from your cache simulator
set(CACHE_SOURCES
    ../Source_files/AdvancedCache.cpp
    ../Source_files/CacheConfig.cpp
    ../Source_files/CacheStatistics.cpp
    ../Source_files/CacheSimulator.cpp
    ../Source_files/TraceProcessor.cpp
    ../Source_files/ReplacementPolicies.cpp
    ../Source_files/MainMemory.cpp
)

# GUI source files
set(GUI_SOURCES
    main.cpp
    CacheSimulatorGUI.cpp
    CacheSimulatorGUI.h
)

# Create executable
add_executable(${PROJECT_NAME}
    ${GUI_SOURCES}
    ${CACHE_SOURCES}
    ${IMGUI_SOURCES}
    ${IMPLOT_SOURCES}
)

# Link libraries
if(WIN32)
    # Windows-specific linking
    target_link_libraries(${PROJECT_NAME} 
        OpenGL::GL
        ${GLFW_DIR}/lib-vc2022/glfw3.lib
    )
    
    # Copy GLFW DLL to output directory
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${GLFW_DIR}/lib-vc2022/glfw3.dll"
        $<TARGET_FILE_DIR:${PROJECT_NAME}>)
        
elseif(UNIX AND NOT APPLE)
    # Linux linking
    target_link_libraries(${PROJECT_NAME} 
        OpenGL::GL
        glfw
    )
else()
    # macOS linking  
    target_link_libraries(${PROJECT_NAME}
        OpenGL::GL
        glfw
    )
endif()

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)