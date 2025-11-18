/**
 * @file   src/main.cpp
 * @brief  **Surginovi DICOM Viewer – Entry Point & Full Documentation Hub**
 *
 * @mainpage Surginovi Medical Imaging Tool v1.2.0
 *
 * @section intro_sec Introduction
 * Surginovi is a **desktop DICOM viewer** for **chest-CT lung analysis**.
 * It loads a series, segments lungs, computes volumes, renders 2D/3D views,
 * and generates a clinical PDF report.
 *
 * @section arch_sec Architecture
 * @dot
 * digraph Architecture {
 *     rankdir=LR;
 *     node [shape=box, style=filled, fontname="Helvetica", fontsize=10];
 *
 *     subgraph cluster_GUI {
 *         label = "Qt GUI"; fillcolor="#E3F2FD";
 *         MainWindow; InputTab; ViewsTab; Render3DTab; PDFReportGenerator; VTKWidget;
 *     }
 *
 *     subgraph cluster_Bridge {
 *         label = "Application Bridge"; fillcolor="#FFF3E0";
 *         App;
 *     }
 *
 *     subgraph cluster_Backend {
 *         label = "ITK / VTK Backend"; fillcolor="#E8F5E9";
 *         MedicalEngine -> DicomProcessor;
 *         MedicalEngine -> ImageAnalyzer;
 *         MedicalEngine -> VolumeCalculator;
 *         MedicalEngine -> Visualizer;
 *     }
 *
 *     App -> MedicalEngine [label="owns"];
 *     MainWindow -> App [label="uses"];
 *     Render3DTab -> VTKWidget [label="contains"];
 * }
 * @enddot
 *
 * @section hierarchy_sec Class Hierarchy (UML)
 * @dot
 * digraph ClassHierarchy {
 *     node [shape=record, fontname="Helvetica", fontsize=10];
 *     edge [arrowhead=empty];
 *
 *     IBackend [label="{IBackend|\l+ loadDicomSeries()\l+ processAndGenerateOutputs()\l}"];
 *     MedicalEngine [label="{MedicalEngine|\l- m_processor\l- m_image\l- m_lungMask\l}"];
 *
 *     IBackend -> MedicalEngine [label=" inherits"];
 *
 *     App [label="{App|\l- m_backend\l- m_outputDirectory\l}"];
 *     App -> IBackend [label="owns"];
 *
 *     DicomProcessor [label="{DicomProcessor|\l- m_image\l- m_metadata\l}"];
 *     ImageAnalyzer [label="{ImageAnalyzer|\l- m_lowerThreshold\l- m_upperThreshold\l}"];
 *     VolumeCalculator [label="{VolumeCalculator|\l- m_image\l- m_lungMask\l}"];
 *     Visualizer [label="{Visualizer|\l- m_windowMin\l- m_windowMax\l}"];
 *
 *     MedicalEngine -> DicomProcessor [label="uses"];
 *     MedicalEngine -> ImageAnalyzer [label="uses"];
 *     MedicalEngine -> VolumeCalculator [label="uses"];
 *     MedicalEngine -> Visualizer [label="uses"];
 * }
 * @enddot
 *
 * @section dependency_sec Include Dependency Graph
 * @dot
 * digraph IncludeGraph {
 *     node [shape=ellipse, style=filled, fillcolor="#BBDEFB"];
 *
 *     "main.cpp" -> "MainWindow.h";
 *     "MainWindow.h" -> "App.h";
 *     "MainWindow.h" -> "InputTab.h";
 *     "MainWindow.h" -> "ViewsTab.h";
 *     "MainWindow.h" -> "Render3DTab.h";
 *
 *     "App.h" -> "IBackend.h";
 *     "IBackend.h" -> <itkImage.h>;
 *     "MedicalEngine.h" -> "DicomProcessor.h";
 *     "MedicalEngine.h" -> "ImageAnalyzer.h";
 *     "MedicalEngine.h" -> "VolumeCalculator.h";
 *     "MedicalEngine.h" -> "Visualizer.h";
 *
 *     "Render3DTab.h" -> "VTKWidget.h";
 *     "Visualizer.h" -> <vtkSmartPointer.h>;
 * }
 * @enddot
 *
 * @section structure_sec Project Directory Structure
 * @dot
 * digraph ProjectStructure {
 *     node [shape=folder, fillcolor="#FFF9C4"];
 *     edge [style=dashed];
 *
 *     root [label="Surginovi (root)"];
 *     src [label="src/"];
 *     backend [label="backend/"];
 *     core [label="core/"];
 *     gui [label="GUI/"];
 *
 *     root -> src;
 *     src -> backend;
 *     src -> gui;
 *     backend -> core;
 *     core -> "DicomProcessor/";
 *     core -> "ImageAnalyzer/";
 *     core -> "VolumeCalculator/";
 *     core -> "Visualizer/";
 *     backend -> "IBackend/";
 *     backend -> "MedicalEngine/";
 *
 *     gui -> "InputTab/";
 *     gui -> "ViewsTab/";
 *     gui -> "Render3DTab/";
 *     gui -> "PDFReportGenerator/";
 *     gui -> "VTKWidget/";
 *     gui -> "MainWindow/";
 * }
 * @enddot
 *
 * @section alg_sec Core Algorithms
 * 1. **DICOM Loading**: `itk::GDCMSeriesFileNames` → `itk::ImageSeriesReader`
 * 2. **Lung Segmentation**: Binary threshold `-600 ≤ HU ≤ -100`
 * 3. **Volume**: `voxel_count × (spacing_x × spacing_y × spacing_z) / 1000`
 * 4. **3D Surface**: `vtkMarchingCubes(isovalue=127)` → `vtkWindowedSincPolyDataFilter` → `vtkPolyDataNormals`
 *
 * @section build_sec Build & Documentation
 * ```bash
 * cmake --preset msvc-debug
 * cmake --build build/msvc-debug --target document
 * ```
 * Opens `docs/html/index.html`
 *
 * @author  Surginovi Team
 * @date    2025-11-14
 * @version 1.2.0
 */

#include "GUI/MainWindow/MainWindow.h"
#include "App/App.h"
#include "backend/MedicalEngine/MedicalEngine.h"
#include <QApplication>
#include <memory>
#include <QIcon>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Set application info
    QApplication::setApplicationName("Surginovi Medical Imaging Tool");
    QApplication::setApplicationVersion("1.2.0");
    QApplication::setOrganizationName("Surginovi");
    
    // Create backend
    auto backend = std::make_unique<MedicalEngine>();
    
    // Create application bridge
    auto appBridge = std::make_shared<App>(std::move(backend));
    
    // Create and show main window
    MainWindow mainWindow(appBridge);
    mainWindow.show();
    
    return app.exec();
}