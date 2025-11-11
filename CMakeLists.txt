cmake_minimum_required(VERSION 3.10)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(Surginovi
    VERSION 1.1.1
    DESCRIPTION "DICOM Viewer"
    LANGUAGES CXX
)

# Set the output directory for executables to a 'bin' directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# Collect all .cpp files in the src directory
file(GLOB_RECURSE SRC_FILES "src/*.cpp")

# Print source and library files for verification
message("=============================================================")
message(STATUS "SRC Files:")
foreach(SRC_FILE ${SRC_FILES})
    message(STATUS ${SRC_FILE})
endforeach()
message("=============================================================")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(fmt CONFIG REQUIRED)
find_package(VTK REQUIRED)
find_package(dicom CONFIG REQUIRED)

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

# Add executable
add_executable(${PROJECT_NAME} ${SRC_FILES})

# Link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE 
    fmt::fmt-header-only
    ${ITK_LIBRARIES}
    ${VTK_LIBRARIES}
    VTK::DICOM
)

# VTK module initialization (required for VTK 9.x)
vtk_module_autoinit(
    TARGETS ${PROJECT_NAME}
    MODULES ${VTK_LIBRARIES}
)