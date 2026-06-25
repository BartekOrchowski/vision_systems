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
* Image processing and contour analysis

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

## Project structure

```text
vision_systems_project/
│
├── photos/                    # Test images
├── test1/
│   ├── detection.cpp           # Main image processing algorithm
│   ├── detection.h             # Structures and function declarations
│   ├── test1.cpp               # Program entry point
│   └── test1.vcxproj           # Visual Studio project file
│
├── Raport_BartoszOrchowski.pdf # Final project report
├── midas_ogniskowa.png         # Lens calculation screenshot
├── midas_pole_widzenia.png     # Field of view calculation screenshot
├── test1.sln                   # Visual Studio solution
├── README.md
└── .gitignore
```

## Example results

The program displays the detected drills with colored bounding boxes:

* thin drills,
* medium drills,
* thick drills.

The final result is shown as:

* `COMPLETE` — when the set contains 2 thin, 2 medium, and 2 thick drills,
* `INCOMPLETE - WRONG COUNT` — when the number of detected drills is different than 6,
* `INCOMPLETE - not 2/2/2` — when 6 drills are detected, but the class distribution is incorrect.

## Hardware concept

The proposed vision system consists of:

* a monochrome industrial camera,
* an 8 mm lens,
* a backlight LED panel,
* a transparent working surface,
* a computer running the OpenCV application.

The camera is placed above the inspected objects, with its optical axis perpendicular to the working surface. Backlight illumination is used to improve contrast between the drills and the background.

## Limitations

The algorithm parameters were selected experimentally for the prepared image set.
The current version may require adjustment when using different lighting conditions, image scale, or object arrangement.

Possible future improvements include:

* adaptive thresholding,
* automatic calibration of thickness thresholds,
* rotating each detected drill to a common coordinate system before measurement,
* using additional shape features besides width.
