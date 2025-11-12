# Surginovi Medical Imaging Tool

Professional chest CT analysis using **ITK + VTK**.

## Features
- DICOM series loading with GDCM
- Lung segmentation via HU thresholding
- Volume calculation in cm³
- 2D cross-sections with **lung windowing**
- 3D surface rendering (interactive + PNG export)
- Full Doxygen documentation

## Build
```bash
cmake --preset default
cmake --build build/msvc-debug