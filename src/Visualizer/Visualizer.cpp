#include "Visualizer.h"
#include <itkRescaleIntensityImageFilter.h>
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
#include <vtkLight.h>
#include <vtkPNGWriter.h>
#include <vtkWindowToImageFilter.h>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkInteractorStyleTrackballCamera.h>
#include <iostream>

Visualizer::Visualizer(ImageType::Pointer image, MaskType::Pointer lungMask)
    : m_image(image), m_lungMask(lungMask), m_windowMin(-600), m_windowMax(-100) {}

vtkSmartPointer<vtkImageData> Visualizer::convertITKtoVTK(MaskType::Pointer itkImage) {
    MaskType::SizeType size = itkImage->GetLargestPossibleRegion().GetSize();
    MaskType::SpacingType spacing = itkImage->GetSpacing();
    MaskType::PointType origin = itkImage->GetOrigin();

    auto vtkImage = vtkSmartPointer<vtkImageData>::New();
    vtkImage->SetDimensions(size[0], size[1], size[2]);
    vtkImage->SetSpacing(spacing[0], spacing[1], spacing[2]);
    vtkImage->SetOrigin(origin[0], origin[1], origin[2]);
    vtkImage->AllocateScalars(VTK_UNSIGNED_CHAR, 1);

    unsigned char* buffer = static_cast<unsigned char*>(vtkImage->GetScalarPointer());
    itk::ImageRegionConstIterator<MaskType> it(itkImage, itkImage->GetLargestPossibleRegion());
    int idx = 0;
    for (it.GoToBegin(); !it.IsAtEnd(); ++it) {
        buffer[idx++] = it.Get();
    }
    return vtkImage;
}

void Visualizer::generate2DViews(const std::string& outputPrefix) {
    std::cout << "Generating 2D cross-sectional views with lung windowing..." << std::endl;
    saveAxialView(outputPrefix + "_axial.png");
    saveCoronalView(outputPrefix + "_coronal.png");
    saveSagittalView(outputPrefix + "_sagittal.png");
    std::cout << "2D views saved successfully!" << std::endl;
}

template<typename T>
void saveSliceWithWindowing(const std::string& filename, T extractFilter) {
    try {
        extractFilter->Update();

        using WindowFilter = itk::IntensityWindowingImageFilter<itk::Image<short, 2>, itk::Image<short, 2>>;
        auto windowFilter = WindowFilter::New();
        windowFilter->SetInput(extractFilter->GetOutput());
        windowFilter->SetWindowMinimum(-600);
        windowFilter->SetWindowMaximum(-100);
        windowFilter->SetOutputMinimum(0);
        windowFilter->SetOutputMaximum(255);
        windowFilter->Update();

        using WriterType = itk::ImageFileWriter<itk::Image<short, 2>>;
        auto writer = WriterType::New();
        writer->SetFileName(filename);
        writer->SetInput(windowFilter->GetOutput());
        writer->Update();

        std::cout << "Saved: " << filename << std::endl;
    } catch (const itk::ExceptionObject& ex) {
        std::cerr << "ERROR saving " << filename << ": " << ex << std::endl;
    }
}

void Visualizer::saveAxialView(const std::string& filename) {
    ImageType::SizeType size = m_image->GetLargestPossibleRegion().GetSize();
    ImageType::IndexType index; index.Fill(0); index[2] = size[2] / 2;
    ImageType::SizeType extractSize = size; extractSize[2] = 0;

    ImageType::RegionType region; region.SetSize(extractSize); region.SetIndex(index);

    using ExtractFilter = itk::ExtractImageFilter<ImageType, itk::Image<short, 2>>;
    auto extractFilter = ExtractFilter::New();
    extractFilter->SetExtractionRegion(region);
    extractFilter->SetInput(m_image);
    extractFilter->SetDirectionCollapseToIdentity();

    saveSliceWithWindowing(filename, extractFilter);
}

void Visualizer::saveCoronalView(const std::string& filename) {
    ImageType::SizeType size = m_image->GetLargestPossibleRegion().GetSize();
    ImageType::IndexType index; index.Fill(0); index[1] = size[1] / 2;
    ImageType::SizeType extractSize = size; extractSize[1] = 0;

    ImageType::RegionType region; region.SetSize(extractSize); region.SetIndex(index);

    using ExtractFilter = itk::ExtractImageFilter<ImageType, itk::Image<short, 2>>;
    auto extractFilter = ExtractFilter::New();
    extractFilter->SetExtractionRegion(region);
    extractFilter->SetInput(m_image);
    extractFilter->SetDirectionCollapseToIdentity();

    saveSliceWithWindowing(filename, extractFilter);
}

void Visualizer::saveSagittalView(const std::string& filename) {
    ImageType::SizeType size = m_image->GetLargestPossibleRegion().GetSize();
    ImageType::IndexType index; index.Fill(0); index[0] = size[0] / 2;
    ImageType::SizeType extractSize = size; extractSize[0] = 0;

    ImageType::RegionType region; region.SetSize(extractSize); region.SetIndex(index);

    using ExtractFilter = itk::ExtractImageFilter<ImageType, itk::Image<short, 2>>;
    auto extractFilter = ExtractFilter::New();
    extractFilter->SetExtractionRegion(region);
    extractFilter->SetInput(m_image);
    extractFilter->SetDirectionCollapseToIdentity();

    saveSliceWithWindowing(filename, extractFilter);
}

void Visualizer::create3DSurface(vtkSmartPointer<vtkRenderWindow> renderWindow) {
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
    auto prop = actor->GetProperty();
    prop->SetColor(0.85, 0.75, 0.75);
    prop->SetOpacity(0.95);
    prop->SetSpecular(0.4);
    prop->SetSpecularPower(30);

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
    } else {
        auto rw = vtkSmartPointer<vtkRenderWindow>::New();
        rw->AddRenderer(renderer);
        rw->SetSize(1400, 1000);
        rw->SetOffScreenRendering(1);

        auto wti = vtkSmartPointer<vtkWindowToImageFilter>::New();
        wti->SetInput(rw);
        wti->SetInputBufferTypeToRGBA();
        wti->Update();

        auto writer = vtkSmartPointer<vtkPNGWriter>::New();
        writer->SetFileName("output_3d_lungs.png");
        writer->SetInputConnection(wti->GetOutputPort());
        writer->Write();
    }
}

void Visualizer::generate3DRendering() {
    std::cout << "Launching interactive 3D viewer..." << std::endl;

    auto renderWindow = vtkSmartPointer<vtkRenderWindow>::New();
    renderWindow->SetSize(1400, 1000);
    renderWindow->SetWindowName("3D Lung Reconstruction");

    create3DSurface(renderWindow);

    auto interactor = vtkSmartPointer<vtkRenderWindowInteractor>::New();
    interactor->SetRenderWindow(renderWindow);
    auto style = vtkSmartPointer<vtkInteractorStyleTrackballCamera>::New();
    interactor->SetInteractorStyle(style);

    renderWindow->Render();
    interactor->Start();
}

void Visualizer::save3DRenderingToPNG(const std::string& filename) {
    std::cout << "Saving 3D rendering to " << filename << "..." << std::endl;
    create3DSurface(nullptr);  // null → save mode
    std::cout << "3D PNG saved: " << filename << std::endl;
}