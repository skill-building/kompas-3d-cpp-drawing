# KOMPAS-3D Drawing Automation

**Automated 2D engineering drawing generation using C++, COM automation, and the KOMPAS-3D API5 interface.**

A Windows C++ application that communicates with **KOMPAS-3D V20** through its API5 COM interface to programmatically create a dimensioned 2D engineering drawing.

---

## Overview

This project demonstrates how to automate technical drawing creation in KOMPAS-3D using C++.

The application connects to the KOMPAS-3D application, creates a standard A4 drawing document, and generates a mechanical part directly through API calls — without manually drawing the geometry.

The generated part consists of an elongated plate with two circular holes, including its geometric contours, center marks, and dimension annotations.

## Drawing Specifications

| Parameter | Value |
|---|---:|
| Drawing format | A4 |
| Orientation | Portrait |
| Hole diameter | Ø42 mm |
| Distance between hole centers | 70 mm |
| Outer end radius | R30 mm |
| Drawing position | Sheet center |
| Drawing type | 2D engineering drawing |
<img width="1005" height="531" alt="image" src="https://github.com/user-attachments/assets/0631b4aa-fc02-476d-a2d9-8ea9c4d125b8" />

### Generated Geometry

The application automatically creates:

- The outer contour using straight lines and semicircular arcs.
- Two circular holes with a diameter of 42 mm.
- Center marks for both holes.
- Extension lines and a dimension line for the 70 mm center distance.
- A diameter leader annotation (Ø42).
- A radius leader annotation (R30).

---

## Technology Stack

| Technology | Purpose |
|---|---|
| C++20 | Application development |
| KOMPAS-3D V20 | CAD environment |
| KOMPAS API5 | CAD automation interface |
| COM Automation | Communication with KOMPAS-3D |
| Windows API | Windows and COM integration |
| Visual Studio | Project configuration and compilation |

---

## Project Structure

```text
kompas-3d-cpp-drawing/
│
├── KompassProject/
│   │
│   ├── KompassProject.slnx
│   │
│   └── KompassProject/
│       ├── main.cpp
│       ├── KompassProject.vcxproj
│       └── KompassProject.vcxproj.filters
│
├── main.cpp
├── .gitignore
└── README.md
```

**Main application:** `KompassProject/KompassProject/main.cpp`

This file contains the drawing logic, geometry construction functions, dimension annotations, and KOMPAS-3D COM integration.

The root-level `main.cpp` contains a minimal KOMPAS-3D COM connection example.

---

## Prerequisites

Before building the project, make sure you have:

1. **Windows 10 or later**
2. **KOMPAS-3D V20** installed.
3. **KOMPAS-3D SDK/API5** files available.
4. **Visual Studio** with the Desktop development with C++ workload.
5. A compatible Windows C++ compiler with C++20 support.

### Required KOMPAS-3D SDK files

The project references the following SDK components:

```text
KOMPAS-3D v20/
├── Bin/
│   └── kAPI5.tlb
│
└── SDK/
    └── Include/
        ├── ksConstants.h
        └── ldefin2D.h
```

The project currently expects KOMPAS-3D to be installed in:

```text
C:\Program Files\ASCON\KOMPAS-3D v20\
```

If your installation is in a different directory, update the SDK include paths in the Visual Studio project settings and the `#import` path in `main.cpp`.

---

## Build and Run

### 1. Clone the repository

```bash
git clone https://github.com/skill-building/kompas-3d-cpp-drawing.git
```

### 2. Open the Visual Studio solution

Navigate to:

```text
KompassProject/KompassProject.slnx
```

Open the solution in Visual Studio.

### 3. Configure the build

Select the following configuration:

- **Configuration:** Debug
- **Platform:** x64

The project uses the C++20 language standard.

### 4. Build the application

In Visual Studio, select:

```text
Build → Build Solution
```

### 5. Run

Press `F5` to start debugging or `Ctrl + F5` to run without debugging.

Make sure KOMPAS-3D V20 is installed and available on your system.

The application will attempt to connect to KOMPAS-3D, open the CAD application, create an A4 portrait drawing document, and generate the part geometry and annotations.

---

<img width="1912" height="1015" alt="image" src="https://github.com/user-attachments/assets/1732eb46-c8dc-454c-9b8a-f706df8ed654" />

<img width="462" height="656" alt="image" src="https://github.com/user-attachments/assets/f4e4f367-28d9-45a4-8cf1-5319ab5b51a8" />


## How It Works

The application follows this sequence:

1. Initializes the Windows COM library.
2. Connects to KOMPAS-3D using the API5 COM object.
3. Configures the drawing document and A4 sheet parameters.
4. Creates a new 2D drawing document.
5. Draws the outer contour and circular holes.
6. Adds center marks and dimension annotations.
7. Reports the result in the console.
8. Releases the COM initialization.

### Main Drawing Functions

| Function | Responsibility |
|---|---|
| `AddLine()` | Draws line segments |
| `AddText()` | Adds text annotations |
| `AddArrow()` | Constructs dimension arrowheads |
| `DrawCenterDimension()` | Adds the 70 mm center-distance dimension |
| `DrawDiameterDimension()` | Adds the Ø42 diameter annotation |
| `DrawRadiusDimension()` | Adds the R30 radius annotation |
| `DrawPart()` | Creates the complete part geometry |
| `CreateDrawing()` | Connects to KOMPAS and creates the drawing document |

---

## Current Scope and Limitations

- The application generates one predefined mechanical part.
- Geometry and dimensions are defined directly in the C++ source code.
- KOMPAS-3D V20 and its API5 components are required.
- The current implementation creates the drawing in KOMPAS-3D but does not include an automatic save-to-file operation.
- The project is configured for a local Windows development environment.

---

## Future Improvements

Potential extensions include:

- Configurable geometry and dimensions.
- Automatic saving of generated drawings.
- Support for additional mechanical components.
- User input for drawing parameters.
- More advanced dimensioning and annotation tools.
- Generation of multiple drawing views.

---

## License and Disclaimer

This project is intended for educational and demonstration purposes.

KOMPAS-3D is a product and trademark of ASCON. This project is an independent educational project and is not affiliated with or endorsed by ASCON.

---

**Developed in C++ | KOMPAS-3D V20 | API5 COM Automation**
