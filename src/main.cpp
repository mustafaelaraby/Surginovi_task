#include "./DicomProcessor/DicomProcessor.h"
#include "./ImageAnalyzer/ImageAnalyzer.h"
#include "./VolumeCalculator/VolumeCalculator.h"
#include "./Visualizer/Visualizer.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << "Medical Imaging Analysis Tool" << std::endl;
    std::cout << "Chest CT DICOM Analysis" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    // Default DICOM directory
    std::string dicomDirectory = "./input/PAT002";
    
    // Allow command line argument for directory
    if (argc > 1) {
        dicomDirectory = argv[1];
    }
    
    std::cout << "DICOM Directory: " << dicomDirectory << "\n" << std::endl;
    
    // Step 1: Load DICOM Series
    std::cout << "Step 1: Loading DICOM series..." << std::endl;
    DicomProcessor processor(dicomDirectory);
    
    if (!processor.loadDicomSeries()) {
        std::cerr << "Failed to load DICOM series. Exiting." << std::endl;
        return 1;
    }
    
    // Print metadata
    processor.printMetadata();
    
    // Get the loaded image
    DicomProcessor::ImageType::Pointer image = processor.getImage();
    
    // Step 2: Image Analysis
    std::cout << "Step 2: Analyzing image..." << std::endl;
    ImageAnalyzer analyzer(image);
    
    // Calculate statistics
    ImageAnalyzer::Statistics stats = analyzer.calculateStatistics();
    
    // Segment lungs
    ImageAnalyzer::MaskType::Pointer lungMask = analyzer.segmentLungs();
    
    if (!lungMask) {
        std::cerr << "Failed to segment lungs. Continuing without lung mask." << std::endl;
    }
    
    // Step 3: Volume Calculations
    std::cout << "Step 3: Calculating volumes..." << std::endl;
    VolumeCalculator volumeCalc(image, lungMask);
    VolumeCalculator::VolumeMetrics metrics = volumeCalc.calculateVolumes();
    volumeCalc.printVolumeMetrics(metrics);
    
    // Step 4: Visualization
    std::cout << "Step 4: Generating visualizations..." << std::endl;
    Visualizer visualizer(image, lungMask);
    
    // Generate 2D views
    visualizer.generate2DViews("output");
    
    // Generate 3D rendering (interactive)
    std::cout << "\nGenerating 3D surface rendering..." << std::endl;
    std::cout << "Note: This will open an interactive window." << std::endl;
    std::cout << "Use mouse to rotate, zoom. Close window to continue." << std::endl;
    
    char response;
    std::cout << "\nGenerate 3D rendering? (y/n): ";
    std::cin >> response;
    
    if (response == 'y' || response == 'Y') {
        visualizer.generate3DRendering();
    }
    
    // Summary
    std::cout << "\n========================================" << std::endl;
    std::cout << "Analysis Complete!" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nOutput files generated:" << std::endl;
    std::cout << "  - output_axial.png (Axial view)" << std::endl;
    std::cout << "  - output_coronal.png (Coronal view)" << std::endl;
    std::cout << "  - output_sagittal.png (Sagittal view)" << std::endl;
    std::cout << "\nKey Results:" << std::endl;
    std::cout << "  Patient ID: " << processor.getMetadata().at("PatientID") << std::endl;
    std::cout << "  Lung Volume: " << metrics.lungVolumeCm3 << " cm³" << std::endl;
    std::cout << "  Total Volume: " << metrics.totalVolumeCm3 << " cm³" << std::endl;
    std::cout << "  Mean HU: " << stats.mean << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    return 0;
}