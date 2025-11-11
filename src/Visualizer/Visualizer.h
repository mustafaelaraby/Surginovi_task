#ifndef VISUALIZER_H
#define VISUALIZER_H

#include <itkImage.h>
#include <vtkSmartPointer.h>
#include <vtkImageData.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkImageImport.h>
#include <string>

class Visualizer {
public:
    using ImageType = itk::Image<short, 3>;
    using MaskType = itk::Image<unsigned char, 3>;
    
    Visualizer(ImageType::Pointer image, MaskType::Pointer lungMask);
    ~Visualizer() = default;
    
    void generate2DViews(const std::string& outputPrefix);
    void generate3DRendering();
    
    // Set lung window for visualization (-600 to -100 HU)
    void setLungWindow(double minHU = -600, double maxHU = -100) {
        m_windowMin = minHU;
        m_windowMax = maxHU;
    }
    
private:
    ImageType::Pointer m_image;
    MaskType::Pointer m_lungMask;
    double m_windowMin;
    double m_windowMax;
    
    void saveAxialView(const std::string& filename);
    void saveCoronalView(const std::string& filename);
    void saveSagittalView(const std::string& filename);
    void create3DSurface();
    
    // Helper function to convert ITK mask to VTK without ITKVtkGlue
    vtkSmartPointer<vtkImageData> convertITKtoVTK(MaskType::Pointer itkImage);
};

#endif // VISUALIZER_H