// src/backend/core/Visualizer/Visualizer.h
#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <itkImage.h>
#include <vtkSmartPointer.h>
#include <vtkImageData.h>
#include <vtkRenderWindow.h>
#include <string>

class Visualizer {
public:
    using ImageType = itk::Image<short, 3>;
    using MaskType = itk::Image<unsigned char, 3>;

    Visualizer(ImageType::Pointer image, MaskType::Pointer lungMask);
    ~Visualizer() = default;

    void generate2DViews(const std::string& outputPrefix);
    void generate3DRendering();
    void save3DRenderingToPNG(const std::string& filename);

    void setLungWindow(double minHU = -600, double maxHU = -100) {
        m_windowMin = minHU;
        m_windowMax = maxHU;
    }

private:
    ImageType::Pointer m_image;
    MaskType::Pointer m_lungMask;
    double m_windowMin;
    double m_windowMax;

    // FIXED: Unified robust middle slice extraction
    void saveMiddleSlice(const std::string& filename, int fixedDimension);

    // These now call saveMiddleSlice
    void saveAxialView(const std::string& filename);
    void saveCoronalView(const std::string& filename);
    void saveSagittalView(const std::string& filename);

    void saveSliceWithWindowing(const std::string& filename,
                                itk::Image<short, 2>::Pointer inputImage);

    void create3DSurface(vtkSmartPointer<vtkRenderWindow> renderWindow,
                         const std::string& saveFilename = "");

    vtkSmartPointer<vtkImageData> convertITKtoVTK(MaskType::Pointer itkImage);
};

#endif // VISUALIZER_H