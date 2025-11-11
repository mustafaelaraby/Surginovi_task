#include "Visualizer.h"
#include <itkRescaleIntensityImageFilter.h>
#include <itkExtractImageFilter.h>
#include <itkImageFileWriter.h>
#include <itkImageRegionConstIterator.h>
#include <vtkImageActor.h>
#include <vtkImageMapper3D.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkMarchingCubes.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkCamera.h>
#include <vtkPNGWriter.h>
#include <vtkWindowToImageFilter.h>
#include <vtkImageImport.h>
#include <iostream>

Visualizer::Visualizer(ImageType::Pointer image, MaskType::Pointer lungMask)
    : m_image(image), m_lungMask(lungMask), m_windowMin(-600), m_windowMax(-100) {
}

// Manual conversion from ITK to VTK without ITKVtkGlue
vtkSmartPointer<vtkImageData> Visualizer::convertITKtoVTK(MaskType::Pointer itkImage) {
    // Get ITK image info
    MaskType::SizeType size = itkImage->GetLargestPossibleRegion().GetSize();
    MaskType::SpacingType spacing = itkImage->GetSpacing();
    MaskType::PointType origin = itkImage->GetOrigin();
    
    // Create VTK image
    vtkSmartPointer<vtkImageData> vtkImage = vtkSmartPointer<vtkImageData>::New();
    vtkImage->SetDimensions(size[0], size[1], size[2]);
    vtkImage->SetSpacing(spacing[0], spacing[1], spacing[2]);
    vtkImage->SetOrigin(origin[0], origin[1], origin[2]);
    vtkImage->AllocateScalars(VTK_UNSIGNED_CHAR, 1);
    
    // Copy pixel data
    unsigned char* vtkBuffer = static_cast<unsigned char*>(vtkImage->GetScalarPointer());
    itk::ImageRegionConstIterator<MaskType> it(itkImage, itkImage->GetLargestPossibleRegion());
    
    int idx = 0;
    for (it.GoToBegin(); !it.IsAtEnd(); ++it) {
        vtkBuffer[idx++] = it.Get();
    }
    
    return vtkImage;
}

void Visualizer::generate2DViews(const std::string& outputPrefix) {
    std::cout << "Generating 2D cross-sectional views..." << std::endl;
    
    saveAxialView(outputPrefix + "_axial.png");
    saveCoronalView(outputPrefix + "_coronal.png");
    saveSagittalView(outputPrefix + "_sagittal.png");
    
    std::cout << "2D views saved successfully!" << std::endl;
}

void Visualizer::saveAxialView(const std::string& filename) {
    try {
        // Get middle slice in Z direction (axial)
        ImageType::SizeType size = m_image->GetLargestPossibleRegion().GetSize();
        ImageType::IndexType sliceIndex;
        sliceIndex[0] = 0;
        sliceIndex[1] = 0;
        sliceIndex[2] = size[2] / 2;  // Middle slice
        
        ImageType::SizeType sliceSize = size;
        sliceSize[2] = 0;  // Extract single slice
        
        ImageType::RegionType sliceRegion;
        sliceRegion.SetSize(sliceSize);
        sliceRegion.SetIndex(sliceIndex);
        
        // Extract 2D slice
        using ExtractFilterType = itk::ExtractImageFilter<ImageType, itk::Image<short, 2>>;
        ExtractFilterType::Pointer extractFilter = ExtractFilterType::New();
        extractFilter->SetExtractionRegion(sliceRegion);
        extractFilter->SetInput(m_image);
        extractFilter->SetDirectionCollapseToIdentity();
        extractFilter->Update();
        
        // Rescale to 0-255 for visualization
        using RescaleFilterType = itk::RescaleIntensityImageFilter<itk::Image<short, 2>, 
                                                                     itk::Image<unsigned char, 2>>;
        RescaleFilterType::Pointer rescaler = RescaleFilterType::New();
        rescaler->SetInput(extractFilter->GetOutput());
        rescaler->SetOutputMinimum(0);
        rescaler->SetOutputMaximum(255);
        
        // Apply windowing
        rescaler->Update();
        
        // Write to file
        using WriterType = itk::ImageFileWriter<itk::Image<unsigned char, 2>>;
        WriterType::Pointer writer = WriterType::New();
        writer->SetFileName(filename);
        writer->SetInput(rescaler->GetOutput());
        writer->Update();
        
        std::cout << "Saved axial view: " << filename << std::endl;
        
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR saving axial view: " << ex << std::endl;
    }
}

void Visualizer::saveCoronalView(const std::string& filename) {
    try {
        // Get middle slice in Y direction (coronal)
        ImageType::SizeType size = m_image->GetLargestPossibleRegion().GetSize();
        ImageType::IndexType sliceIndex;
        sliceIndex[0] = 0;
        sliceIndex[1] = size[1] / 2;  // Middle slice
        sliceIndex[2] = 0;
        
        ImageType::SizeType sliceSize = size;
        sliceSize[1] = 0;  // Extract single slice
        
        ImageType::RegionType sliceRegion;
        sliceRegion.SetSize(sliceSize);
        sliceRegion.SetIndex(sliceIndex);
        
        // Extract 2D slice
        using ExtractFilterType = itk::ExtractImageFilter<ImageType, itk::Image<short, 2>>;
        ExtractFilterType::Pointer extractFilter = ExtractFilterType::New();
        extractFilter->SetExtractionRegion(sliceRegion);
        extractFilter->SetInput(m_image);
        extractFilter->SetDirectionCollapseToIdentity();
        extractFilter->Update();
        
        // Rescale to 0-255
        using RescaleFilterType = itk::RescaleIntensityImageFilter<itk::Image<short, 2>, 
                                                                     itk::Image<unsigned char, 2>>;
        RescaleFilterType::Pointer rescaler = RescaleFilterType::New();
        rescaler->SetInput(extractFilter->GetOutput());
        rescaler->SetOutputMinimum(0);
        rescaler->SetOutputMaximum(255);
        rescaler->Update();
        
        // Write to file
        using WriterType = itk::ImageFileWriter<itk::Image<unsigned char, 2>>;
        WriterType::Pointer writer = WriterType::New();
        writer->SetFileName(filename);
        writer->SetInput(rescaler->GetOutput());
        writer->Update();
        
        std::cout << "Saved coronal view: " << filename << std::endl;
        
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR saving coronal view: " << ex << std::endl;
    }
}

void Visualizer::saveSagittalView(const std::string& filename) {
    try {
        // Get middle slice in X direction (sagittal)
        ImageType::SizeType size = m_image->GetLargestPossibleRegion().GetSize();
        ImageType::IndexType sliceIndex;
        sliceIndex[0] = size[0] / 2;  // Middle slice
        sliceIndex[1] = 0;
        sliceIndex[2] = 0;
        
        ImageType::SizeType sliceSize = size;
        sliceSize[0] = 0;  // Extract single slice
        
        ImageType::RegionType sliceRegion;
        sliceRegion.SetSize(sliceSize);
        sliceRegion.SetIndex(sliceIndex);
        
        // Extract 2D slice
        using ExtractFilterType = itk::ExtractImageFilter<ImageType, itk::Image<short, 2>>;
        ExtractFilterType::Pointer extractFilter = ExtractFilterType::New();
        extractFilter->SetExtractionRegion(sliceRegion);
        extractFilter->SetInput(m_image);
        extractFilter->SetDirectionCollapseToIdentity();
        extractFilter->Update();
        
        // Rescale to 0-255
        using RescaleFilterType = itk::RescaleIntensityImageFilter<itk::Image<short, 2>, 
                                                                     itk::Image<unsigned char, 2>>;
        RescaleFilterType::Pointer rescaler = RescaleFilterType::New();
        rescaler->SetInput(extractFilter->GetOutput());
        rescaler->SetOutputMinimum(0);
        rescaler->SetOutputMaximum(255);
        rescaler->Update();
        
        // Write to file
        using WriterType = itk::ImageFileWriter<itk::Image<unsigned char, 2>>;
        WriterType::Pointer writer = WriterType::New();
        writer->SetFileName(filename);
        writer->SetInput(rescaler->GetOutput());
        writer->Update();
        
        std::cout << "Saved sagittal view: " << filename << std::endl;
        
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR saving sagittal view: " << ex << std::endl;
    }
}

void Visualizer::generate3DRendering() {
    std::cout << "Generating 3D surface rendering of lungs..." << std::endl;
    
    if (!m_lungMask) {
        std::cerr << "ERROR: No lung mask available for 3D rendering" << std::endl;
        return;
    }
    
    try {
        create3DSurface();
    } catch (const std::exception& ex) {
        std::cerr << "ERROR in 3D rendering: " << ex.what() << std::endl;
    }
}

void Visualizer::create3DSurface() {
    // Convert ITK mask to VTK image manually
    vtkSmartPointer<vtkImageData> vtkImage = convertITKtoVTK(m_lungMask);
    
    // Create surface using Marching Cubes
    vtkSmartPointer<vtkMarchingCubes> surface = vtkSmartPointer<vtkMarchingCubes>::New();
    surface->SetInputData(vtkImage);
    surface->SetValue(0, 128);  // Threshold value
    surface->Update();
    
    // Create mapper
    vtkSmartPointer<vtkPolyDataMapper> mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(surface->GetOutputPort());
    mapper->ScalarVisibilityOff();
    
    // Create actor
    vtkSmartPointer<vtkActor> actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(1.0, 0.8, 0.8);  // Light pink color for lungs
    actor->GetProperty()->SetOpacity(0.8);
    
    // Create renderer
    vtkSmartPointer<vtkRenderer> renderer = vtkSmartPointer<vtkRenderer>::New();
    renderer->AddActor(actor);
    renderer->SetBackground(0.1, 0.1, 0.2);  // Dark blue background
    renderer->ResetCamera();
    
    // Create render window
    vtkSmartPointer<vtkRenderWindow> renderWindow = vtkSmartPointer<vtkRenderWindow>::New();
    renderWindow->AddRenderer(renderer);
    renderWindow->SetSize(800, 600);
    renderWindow->SetWindowName("3D Lung Surface Rendering");
    
    // Create interactor
    vtkSmartPointer<vtkRenderWindowInteractor> interactor = 
        vtkSmartPointer<vtkRenderWindowInteractor>::New();
    interactor->SetRenderWindow(renderWindow);
    
    // Set interactor style
    vtkSmartPointer<vtkInteractorStyleTrackballCamera> style = 
        vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
    interactor->SetInteractorStyle(style);
    
    std::cout << "3D rendering window created. Rotate with mouse, close window to continue." << std::endl;
    
    // Start interaction
    renderWindow->Render();
    interactor->Start();
}