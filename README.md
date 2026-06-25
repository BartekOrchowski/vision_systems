# Vision System for Drill Set Completeness Inspection

This project was created as a final project for the *Systemy wizyjne* course.
The aim of the project is to inspect the completeness of a drill set using image processing methods implemented in C++ with OpenCV.

## Project goal

The system analyzes an input image containing a set of metal drills and checks whether the set is complete.

A correct set should contain:

* 2 thin drills,
* 2 medium drills,
* 2 thick drills.

The orientation of the drills is not important. The program detects drills, measures their thickness, classifies them into one of three classes, and returns the final inspection result.

## Used technologies

* C++
* OpenCV
* Visual Studio
* image thresholding
* morphological operations
* contour detection
* object classification based on measured width

## Main algorithm steps

The algorithm performs the following operations:

1. Loads the input image.
2. Converts the image to grayscale.
3. Applies inverse binary thresholding.
4. Performs morphological closing to fill small gaps in detected objects.
5. Detects external contours using `findContours()`.
6. Filters objects based on contour area and elongation ratio.
7. Measures the thickness of each detected drill.
8. Classifies drills as thin, medium, or thick.
9. Checks whether the final set follows the 2/2/2 rule.
10. Displays the result on the output image.

## Classification logic

Detected drills are classified into three categories:

* `THIN`,
* `MEDIUM`,
* `THICK`.

The final set is marked as complete only when exactly six drills are detected and the class distribution is:

```text
THIN: 2
MEDIUM: 2
THICK: 2
```

If the number of detected drills is different than six, the program returns:

```text
INCOMPLETE - WRONG COUNT
```

If six drills are detected, but the distribution is different than 2/2/2, the program returns:

```text
INCOMPLETE - not 2/2/2
```

## Example results

### Complete drill set

The program correctly detects six drills and classifies them as 2 thin, 2 medium and 2 thick.

![Complete drill set](results/1.png)

### Incomplete drill set — wrong count

In this case, the number of detected drills is different than six, so the set is classified as incomplete.

![Incomplete drill set - wrong count](results/2.png)

### Incomplete drill set — wrong class distribution

In this case, six drills are detected, but the distribution of drill types is incorrect.
The set does not satisfy the required 2/2/2 rule.

![Incomplete drill set - not 2/2/2](results/3.png)

## Project structure

```text
vision_systems_project/
│
├── photos/                     # Input test images
├── results/                    # Example output images
│   ├── 1.png
│   ├── 2.png
│   └── 3.png
│
├── test1/
│   ├── detection.cpp            # Main image processing algorithm
│   ├── detection.h              # Structures and function declarations
│   ├── test1.cpp                # Program entry point
│   └── test1.vcxproj            # Visual Studio project file
│
├── Raport_BartoszOrchowski.pdf  # Final project report
├── midas_ogniskowa.png          # Lens calculation screenshot
├── midas_pole_widzenia.png      # Field of view calculation screenshot
├── test1.slnx                   # Visual Studio solution
├── README.md
└── .gitignore
```

## Hardware concept

The proposed vision system consists of:

* a monochrome industrial camera,
* an 8 mm lens,
* a backlight LED panel,
* a transparent working surface,
* a computer running the OpenCV application.

The camera is placed above the inspected objects, with its optical axis perpendicular to the working surface. Backlight illumination is used to improve contrast between the drills and the background.

## Selected camera and lens

The proposed camera is a monochrome Basler dart daA1920-30um industrial camera.
A monochrome camera is sufficient because the algorithm does not use color information. The inspection is based mainly on contrast, object contours and measured object width.

For the assumed working distance and field of view, an 8 mm lens was selected.

## Limitations

The algorithm parameters were selected experimentally for the prepared image set.
The current version may require adjustment when using different lighting conditions, image scale, or object arrangement.

The main limitations are:

* fixed threshold value,
* sensitivity to lighting changes,
* width measurement dependent on image scale,
* limited test image set.

Possible future improvements include:

* adaptive thresholding,
* automatic calibration of thickness thresholds,
* rotating each detected drill to a common coordinate system before measurement,
* using additional shape features besides width.
