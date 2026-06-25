#pragma once
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

//enum dla wiertel
enum class DrillType
{
	Thin,
	Medium,
	Thick
};

//struktura jednego wiertla
struct DrillInfo
{
	cv::RotatedRect box;

	double width;
	DrillType type;
};

//wyniki inspekcji
struct InspectionResult
{
	std::vector<DrillInfo> drills;

	int detectedCount = 0; 
	bool isComplete = false;

	int thinCount = 0;
	int mediumCount = 0;
	int thickCount = 0;
	
	cv::Mat binaryImage; 
	cv::Mat outputImage;
};

cv::Mat createBinaryImage(const cv::Mat& image);
bool areSimilar(double firstValue, double secondValue, int type);
InspectionResult inspectImage(const cv::Mat& image);

//potrzebne do wypisywania wynikow
std::string drillTypeToString(DrillType type);
std::string resultToString(const InspectionResult& result);