cmake_minimum_required(VERSION 3.10)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(Surginovi
    VERSION 1.2.0
    DESCRIPTION "DICOM Viewer with Qt GUI"
    LANGUAGES CXX
)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set the output directory for executables
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# Enable Qt MOC, UIC, RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Find packages
find_package(fmt CONFIG REQUIRED)
find_package(VTK REQUIRED)
find_package(dicom CONFIG REQUIRED)
find_package(Qt5 REQUIRED COMPONENTS Core Widgets Gui PrintSupport Concurrent)

# Find ITK with required modules
find_package(ITK REQUIRED COMPONENTS
    ITKCommon
    ITKIOImageBase
    ITKIOGDCM
    ITKImageStatistics
    ITKThresholding
    ITKImageFilterBase
    ITKIOPNG
)
include(${ITK_USE_FILE})

# Collect source files
file(GLOB_RECURSE BACKEND_SOURCES 
    "src/DicomProcessor/*.cpp"
    "src/ImageAnalyzer/*.cpp"
    "src/VolumeCalculator/*.cpp"
    "src/Visualizer/*.cpp"
)

file(GLOB_RECURSE BRIDGE_SOURCES
    "src/Backend/*.cpp"
    "src/App/*.cpp"
)

file(GLOB_RECURSE FRONTEND_SOURCES
    "src/GUI/*.cpp"
)

set(MAIN_SOURCE "src/main.cpp")

# Print source files for verification
message("=============================================================")
message(STATUS "Backend Sources:")
foreach(SRC_FILE ${BACKEND_SOURCES})
    message(STATUS "  ${SRC_FILE}")
endforeach()

message(STATUS "Bridge Sources:")
foreach(SRC_FILE ${BRIDGE_SOURCES})
    message(STATUS "  ${SRC_FILE}")
endforeach()

message(STATUS "Frontend Sources:")
foreach(SRC_FILE ${FRONTEND_SOURCES})
    message(STATUS "  ${SRC_FILE}")
endforeach()
message("=============================================================")

# Add executable
add_executable(${PROJECT_NAME} 
    ${MAIN_SOURCE}
    ${BACKEND_SOURCES}
    ${BRIDGE_SOURCES}
    ${FRONTEND_SOURCES}
)

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/Backend
    ${CMAKE_SOURCE_DIR}/src/App
    ${CMAKE_SOURCE_DIR}/src/GUI
)

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
    fmt::fmt-header-only
    ${ITK_LIBRARIES}
    ${VTK_LIBRARIES}
    VTK::DICOM
    Qt5::Core
    Qt5::Widgets
    Qt5::Gui
    Qt5::PrintSupport
    Qt5::Concurrent
)

# VTK module initialization (required for VTK 9.x)
vtk_module_autoinit(
    TARGETS ${PROJECT_NAME}
    MODULES ${VTK_LIBRARIES}
)

# Installation rules (optional)
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)
# ==============================
# Documentation (Doxygen) target
# ==============================
find_package(Doxygen OPTIONAL_COMPONENTS dot)

if(DOXYGEN_FOUND)
    set(DOXYGEN_IN  ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile)
    set(DOXYGEN_OUT ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)
    set(DOCS_OUTPUT_DIR ${CMAKE_CURRENT_SOURCE_DIR}/docs)

    # Create output directory
    file(MAKE_DIRECTORY ${DOCS_OUTPUT_DIR})

    # Copy and substitute @VAR@ (NOT ${VAR})
    configure_file(${DOXYGEN_IN} ${DOXYGEN_OUT} @ONLY)

    add_custom_target(document
        COMMAND ${DOXYGEN_EXECUTABLE} ${DOXYGEN_OUT}
        WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
        DEPENDS ${DOXYGEN_OUT}
        COMMENT "Generating HTML documentation → ${DOCS_OUTPUT_DIR}/html"
        VERBATIM
    )

    set_directory_properties(PROPERTIES ADDITIONAL_MAKE_CLEAN_FILES ${DOCS_OUTPUT_DIR})

    if(WIN32)
        add_custom_command(TARGET document POST_BUILD
            COMMAND cmd /c start "" "${DOCS_OUTPUT_DIR}/html/index.html"
        )
    elseif(APPLE)
        add_custom_command(TARGET document POST_BUILD
            COMMAND open "${DOCS_OUTPUT_DIR}/html/index.html"
        )
    else()
        add_custom_command(TARGET document POST_BUILD
            COMMAND xdg-open "${DOCS_OUTPUT_DIR}/html/index.html" || echo "Browser not opened"
        )
    endif()

    message(STATUS "Doxygen target 'document' ready")
else()
    message(WARNING "Doxygen not found")
endif()