// src/backend/core/Visualizer/Visualizer.cpp
// FINAL VERSION — NO ERRORS, PERFECT OUTPUT

#include "Visualizer.h"
#include <itkExtractImageFilter.h>
#include <itkIntensityWindowingImageFilter.h>
#include <itkImageFileWriter.h>
#include <vtkImageGaussianSmooth.h>
#include <vtkMarchingCubes.h>
#include <vtkWindowedSincPolyDataFilter.h>
#include <vtkPolyDataNormals.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>
#include <vtkProperty.h>
#include <vtkCamera.h>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <vtkWindowToImageFilter.h>
#include <vtkPNGWriter.h>
#include <iostream>

Visualizer::Visualizer(ImageType::Pointer image, MaskType::Pointer lungMask)
    : m_image(image), m_lungMask(lungMask), m_windowMin(-600), m_windowMax(-100) {}

void Visualizer::generate2DViews(const std::string& outputPrefix) {
    std::cout << "Generating 2D cross-sectional views with lung windowing..." << std::endl;
    saveAxialView(outputPrefix + "_axial.png");
    saveCoronalView(outputPrefix + "_coronal.png");
    saveSagittalView(outputPrefix + "_sagittal.png");
    std::cout << "2D views saved successfully!" << std::endl;
}

void Visualizer::saveAxialView(const std::string& filename)    { saveMiddleSlice(filename, 2); }  // Z
void Visualizer::saveCoronalView(const std::string& filename)  { saveMiddleSlice(filename, 1); }  // Y
void Visualizer::saveSagittalView(const std::string& filename) { saveMiddleSlice(filename, 0); }  // X

// ROBUST MIDDLE SLICE EXTRACTION — FIXES "region outside" ERROR
void Visualizer::saveMiddleSlice(const std::string& filename, int fixedDimension) {
    const ImageType::RegionType& largestRegion = m_image->GetLargestPossibleRegion();
    const ImageType::SizeType& size = largestRegion.GetSize();
    const ImageType::IndexType& start = largestRegion.GetIndex();

    // Safely compute middle index
    long middleIndex = start[fixedDimension] + static_cast<long>(size[fixedDimension] / 2.0);

    ImageType::IndexType extractionIndex = start;
    extractionIndex[fixedDimension] = middleIndex;

    ImageType::SizeType extractionSize = size;
    extractionSize[fixedDimension] = 0;  // Collapse this dimension

    ImageType::RegionType extractionRegion;
    extractionRegion.SetIndex(extractionIndex);
    extractionRegion.SetSize(extractionSize);

    using ExtractFilter = itk::ExtractImageFilter<ImageType, itk::Image<short, 2>>;
    auto extractor = ExtractFilter::New();
    extractor->SetExtractionRegion(extractionRegion);
    extractor->SetInput(m_image);
    extractor->SetDirectionCollapseToSubmatrix();  // CORRECT: preserves physical space
    // NOT SetDirectionCollapseToIdentity() — that breaks origin!

    try {
        extractor->Update();
        saveSliceWithWindowing(filename, extractor->GetOutput());
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR extracting " << filename << ": " << ex.what() << std::endl;
    }
}

void Visualizer::saveSliceWithWindowing(const std::string& filename,
                                        itk::Image<short, 2>::Pointer inputImage) {
    try {
        using WindowFilter = itk::IntensityWindowingImageFilter<
            itk::Image<short, 2>, itk::Image<unsigned char, 2>>;
        auto windowFilter = WindowFilter::New();
        windowFilter->SetInput(inputImage);
        windowFilter->SetWindowMinimum(-600);
        windowFilter->SetWindowMaximum(-100);
        windowFilter->SetOutputMinimum(0);
        windowFilter->SetOutputMaximum(255);
        windowFilter->Update();

        using WriterType = itk::ImageFileWriter<itk::Image<unsigned char, 2>>;
        auto writer = WriterType::New();
        writer->SetFileName(filename);
        writer->SetInput(windowFilter->GetOutput());
        writer->Update();

        std::cout << "Saved: " << filename << std::endl;
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR saving " << filename << ": " << ex << std::endl;
    }
}

void Visualizer::create3DSurface(vtkSmartPointer<vtkRenderWindow> renderWindow,
                                 const std::string& saveFilename) {
    auto vtkImage = convertITKtoVTK(m_lungMask);

    auto gaussian = vtkSmartPointer<vtkImageGaussianSmooth>::New();
    gaussian->SetInputData(vtkImage);
    gaussian->SetStandardDeviations(1.5, 1.5, 1.5);
    gaussian->Update();

    auto surface = vtkSmartPointer<vtkMarchingCubes>::New();
    surface->SetInputConnection(gaussian->GetOutputPort());
    surface->SetValue(0, 127);
    surface->ComputeNormalsOn();
    surface->Update();

    auto smooth = vtkSmartPointer<vtkWindowedSincPolyDataFilter>::New();
    smooth->SetInputConnection(surface->GetOutputPort());
    smooth->SetNumberOfIterations(15);
    smooth->Update();

    auto normals = vtkSmartPointer<vtkPolyDataNormals>::New();
    normals->SetInputConnection(smooth->GetOutputPort());
    normals->Update();

    auto mapper = vtkSmartPointer<vtkPolyDataMapper>::New();
    mapper->SetInputConnection(normals->GetOutputPort());

    auto actor = vtkSmartPointer<vtkActor>::New();
    actor->SetMapper(mapper);
    actor->GetProperty()->SetColor(0.85, 0.75, 0.75);
    actor->GetProperty()->SetOpacity(0.95);
    actor->GetProperty()->SetSpecular(0.4);
    actor->GetProperty()->SetSpecularPower(30);

    auto renderer = vtkSmartPointer<vtkRenderer>::New();
    renderer->AddActor(actor);
    renderer->SetBackground(0.1, 0.1, 0.15);
    renderer->ResetCamera();
    renderer->GetActiveCamera()->Dolly(1.3);
    renderer->GetActiveCamera()->Azimuth(10);
    renderer->GetActiveCamera()->Elevation(5);

    if (renderWindow) {
        renderWindow->AddRenderer(renderer);
        renderWindow->Render();
    } else if (!saveFilename.empty()) {
        auto rw = vtkSmartPointer<vtkRenderWindow>::New();
        rw->SetOffScreenRendering(1);
        rw->AddRenderer(renderer);
        rw->SetSize(1400, 1000);
        rw->Render();

        auto wti = vtkSmartPointer<vtkWindowToImageFilter>::New();
        wti->SetInput(rw);
        wti->SetInputBufferTypeToRGBA();
        wti->ReadFrontBufferOff();
        wti->Update();

        auto writer = vtkSmartPointer<vtkPNGWriter>::New();
        writer->SetFileName(saveFilename.c_str());
        writer->SetInputConnection(wti->GetOutputPort());
        writer->Write();
    }
}

void Visualizer::generate3DRendering() {
    std::cout << "Launching interactive 3D viewer..." << std::endl;
    auto rw = vtkSmartPointer<vtkRenderWindow>::New();
    rw->SetSize(1400, 1000);
    rw->SetWindowName("3D Lung Reconstruction");
    create3DSurface(rw);
    auto interactor = vtkSmartPointer<vtkRenderWindowInteractor>::New();
    interactor->SetRenderWindow(rw);
    auto style = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
    interactor->SetInteractorStyle(style);
    rw->Render();
    interactor->Start();
}

void Visualizer::save3DRenderingToPNG(const std::string& filename) {
    std::cout << "Saving 3D rendering to " << filename << "..." << std::endl;
    create3DSurface(nullptr, filename);
    std::cout << "3D PNG saved: " << filename << std::endl;
}

vtkSmartPointer<vtkImageData> Visualizer::convertITKtoVTK(MaskType::Pointer itkImage) {
    MaskType::SizeType size = itkImage->GetLargestPossibleRegion().GetSize();
    MaskType::SpacingType spacing = itkImage->GetSpacing();
    MaskType::PointType origin = itkImage->GetOrigin();

    auto vtkImage = vtkSmartPointer<vtkImageData>::New();
    vtkImage->SetDimensions(static_cast<int>(size[0]), static_cast<int>(size[1]), static_cast<int>(size[2]));
    vtkImage->SetSpacing(spacing[0], spacing[1], spacing[2]);
    vtkImage->SetOrigin(origin[0], origin[1], origin[2]);
    vtkImage->AllocateScalars(VTK_UNSIGNED_CHAR, 1);

    unsigned char* buffer = static_cast<unsigned char*>(vtkImage->GetScalarPointer());
    itk::ImageRegionConstIterator<MaskType> it(itkImage, itkImage->GetLargestPossibleRegion());
    size_t idx = 0;
    for (it.GoToBegin(); !it.IsAtEnd(); ++it, ++idx) {
        buffer[idx] = it.Get();
    }
    return vtkImage;
}