#include "./DicomProcessor/DicomProcessor.h"
#include "./ImageAnalyzer/ImageAnalyzer.h"
#include "./VolumeCalculator/VolumeCalculator.h"
#include "./Visualizer/Visualizer.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::cout << "========================================\n";
    std::cout << "  Surginovi Medical Imaging Tool v1.1.1\n";
    std::cout << "  Chest CT DICOM Analysis\n";
    std::cout << "========================================\n\n";

    std::string dicomDirectory = "./input/PAT002";
    if (argc > 1) dicomDirectory = argv[1];

    std::cout << "DICOM Directory: " << dicomDirectory << "\n\n";

    // Step 1: Load DICOM
    DicomProcessor processor(dicomDirectory);
    if (!processor.loadDicomSeries()) {
        std::cerr << "Failed to load DICOM series.\n";
        return 1;
    }
    processor.printMetadata();

    auto image = processor.getImage();

    // Step 2: Analyze
    ImageAnalyzer analyzer(image);
    auto stats = analyzer.calculateStatistics();
    auto lungMask = analyzer.segmentLungs();

    // Step 3: Volume
    VolumeCalculator volumeCalc(image, lungMask);
    auto metrics = volumeCalc.calculateVolumes();
    volumeCalc.printVolumeMetrics(metrics);

    // Step 4: Visualize
    Visualizer visualizer(image, lungMask);
    visualizer.generate2DViews("output");
    visualizer.save3DRenderingToPNG("output_3d_lungs.png");

    std::cout << "\nGenerate interactive 3D? (y/n): ";
    char c; std::cin >> c;
    if (c == 'y' || c == 'Y') {
        visualizer.generate3DRendering();
    }

    // Summary
    std::cout << "\n========================================\n";
    std::cout << "Analysis Complete!\n";
    std::cout << "========================================\n";
    std::cout << "Outputs:\n";
    std::cout << "  • output_axial.png\n";
    std::cout << "  • output_coronal.png\n";
    std::cout << "  • output_sagittal.png\n";
    std::cout << "  • output_3d_lungs.png\n\n";
    std::cout << "Key Results:\n";
    std::cout << "  • Patient ID: " << processor.getMetadata().at("PatientID") << "\n";
    std::cout << "  • Lung Volume: " << metrics.lungVolumeCm3 << " cm³\n";
    std::cout << "  • Total Volume: " << metrics.totalVolumeCm3 << " cm³\n";
    std::cout << "  • Mean HU: " << stats.mean << "\n";
    std::cout << "========================================\n";

    return 0;
}