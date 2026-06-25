#include "detection.h"
#include <algorithm>
#include <cmath>

const int THRESHOLD_VALUE = 100;	//prog
const double MIN_AREA = 10000.0;	//powierchnia minim dla wietla
const double MIN_ASPECT_RATIO = 8.0; //stosunek minimalny dlugosci do szerokosci wiertla
const double PAIR_TOLERANCE = 3.0;	//roznica max dla wiertel tej samej dlugosci

cv::Mat createBinaryImage(const cv::Mat& image)
{
	cv::Mat gray, binary;
	cv::cvtColor(image, gray, cv::COLOR_BGR2GRAY);
	cv::threshold(gray, binary, THRESHOLD_VALUE, 255, cv::THRESH_BINARY_INV);

	cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(15, 15));
	cv::morphologyEx(binary, binary, cv::MORPH_CLOSE, kernel);

	//erozja
	/*cv::Mat morph_cross = cv::getStructuringElement(cv::MORPH_CROSS, cv::Size(1, 1));
	cv::erode(binary, binary, morph_cross, cv::Point(-1, -1), 3);*/

	return binary;
}

//licze szerokosc dla danej czesci obrazu wiertla, chyba tu lepiej minimum i maksimum oddawac i avg, na ich bazie decydowac

// to poprawic 

double calculateAverage(const cv::Mat& imagePart)
{
	double widthSum = 0;

	int rowCount = 0;

	for (int i = 0; i < imagePart.rows; ++i)
	{
		int currentWidth = cv::countNonZero(imagePart.row(i)); //liczymy biale pixele w danym wierszu

		if (currentWidth > 0)
		{
			widthSum += currentWidth;
			rowCount++;
		}
	}

	if (rowCount == 0)
		return 0;

	return widthSum / rowCount; //srednia szerokosc
}

double calculateMinimum(const cv::Mat& imagePart)
{
    int minWidth = imagePart.cols + 1; // wartość większa niż możliwa szerokość
    bool foundRow = false;

    for (int i = 0; i < imagePart.rows; ++i)
    {
        int currentWidth = cv::countNonZero(imagePart.row(i)); // białe piksele w danym wierszu

        if (currentWidth > 0)
        {
            if (currentWidth < minWidth)
            {
                minWidth = currentWidth;
            }

            foundRow = true;
        }
    }

    if (!foundRow)
        return 0;

    return minWidth;
}

DrillType determineDrillType(double width)
{
	if (width <= (32.0 + PAIR_TOLERANCE) && width >= (32.0 - PAIR_TOLERANCE))
		return DrillType::Thick;
	else if (width <= (23.0 + PAIR_TOLERANCE) && width >= (23.0 - PAIR_TOLERANCE))
		return DrillType::Medium;
	else
		return DrillType::Thin;
}


bool areSimilar(double firstValue, double secondValue, int type)
{
	if (type == 1) // thin pair

		return std::abs(firstValue - secondValue) <= PAIR_TOLERANCE;
	else if (type == 2) // medium pair
		return std::abs(firstValue - secondValue) <= (PAIR_TOLERANCE);
	else if (type == 3) // thick pair
		return std::abs(firstValue - secondValue) <= PAIR_TOLERANCE;
}

InspectionResult inspectImage(const cv::Mat& image)
{
	InspectionResult result;

	result.binaryImage = createBinaryImage(image);
	cv::Mat binaryCopy = result.binaryImage.clone();

	std::vector<std::vector<cv::Point>> contours;
	std::vector<cv::Vec4i> hierarchy;

	cv::findContours(binaryCopy, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);		//zewnetrzne kontury

	for (int i = 0; i < static_cast<int>(contours.size()); ++i)
	{
		double area = cv::contourArea(contours[i]);
		if (area < MIN_AREA)	//potrzebne dla 1 zdj
			continue;

		cv::RotatedRect box = cv::minAreaRect(contours[i]);

		//gdyby na zdjeciu mial się pojawic obiekt nie jak wiertlo
		double firstSide = box.size.width;
		double secondSide = box.size.height;

		double width = std::min(firstSide, secondSide);
		double length = std::max(firstSide, secondSide);

		double aspectRatio = length / width;

		if (aspectRatio < MIN_ASPECT_RATIO)	
			continue;

		cv::Rect boundingBox = cv::boundingRect(contours[i]);
		cv::Mat drillImage = result.binaryImage(boundingBox);

		int endHeight = drillImage.rows / 10;

		//gorna i dolna czesc danego wiertla
		cv::Mat topPart = drillImage(cv::Rect(0, 0, drillImage.cols, endHeight));
		cv::Mat bottomPart = drillImage(cv::Rect(0, drillImage.rows - endHeight, drillImage.cols, endHeight));

		double topWidth = calculateAverage(topPart);
		double bottomWidth = calculateAverage(bottomPart);

		double drillWidth = std::min(topWidth, bottomWidth);

		DrillInfo drill;

		drill.box = box;
		drill.width = drillWidth;
		
		result.drills.push_back(drill); //dodaje przeanalziowane wiertlo do wektor
	}

	result.detectedCount = static_cast<int>(result.drills.size());
	result.outputImage = image.clone();

	// sortuje
	std::sort(
		result.drills.begin(),
		result.drills.end(),
		[](const DrillInfo& firstDrill, const DrillInfo& secondDrill)
		{
			return firstDrill.width < secondDrill.width;
		}
	);

	for (DrillInfo& drill : result.drills)
	{
		drill.type = determineDrillType(drill.width);
	}

	int thinCount = 0;
	int mediumCount = 0;
	int thickCount = 0;

	for (const DrillInfo& drill : result.drills)
	{
		if (drill.type == DrillType::Thin)
			thinCount++;
		else if (drill.type == DrillType::Medium)
			mediumCount++;
		else if (drill.type == DrillType::Thick)
			thickCount++;
	}

	// co wypisac na obrazie
	std::string countText =
		"THIN: " + std::to_string(thinCount) +
		"  MEDIUM: " + std::to_string(mediumCount) +
		"  THICK: " + std::to_string(thickCount);

	if (result.detectedCount != 6)
	{
		cv::putText(
			result.outputImage,
			"INCOMPLETE - WRONG COUNT",
			cv::Point(30, 50),
			cv::FONT_HERSHEY_SIMPLEX,
			1.0,
			cv::Scalar(0, 0, 255),
			3
		);

		cv::putText(
			result.outputImage,
			countText,
			cv::Point(30, 90),
			cv::FONT_HERSHEY_SIMPLEX,
			0.8,
			cv::Scalar(0, 0, 255),
			2
		);

		return result;
	}

	if (result.drills[0].type == DrillType::Thin && result.drills[1].type == DrillType::Thin &&
		result.drills[2].type == DrillType::Medium && result.drills[3].type == DrillType::Medium &&
		result.drills[4].type == DrillType::Thick && result.drills[5].type == DrillType::Thick)
	{
		result.isComplete = true;
	}
	else
	{
		result.isComplete = false;
	}

	for (const DrillInfo& drill : result.drills)
	{
		cv::Scalar color;

		if (drill.type == DrillType::Thin)
			color = cv::Scalar(0, 255, 0);
		else if (drill.type == DrillType::Medium)
			color = cv::Scalar(0, 255, 255);
		else
			color = cv::Scalar(0, 0, 255);

		cv::Point2f points[4];
		drill.box.points(points);

		for (int i = 0; i < 4; i++)
			cv::line(result.outputImage, points[i], points[(i + 1) % 4], color, 3);

		std::string label = drillTypeToString(drill.type);

		cv::Point textPoint(static_cast<int>(drill.box.center.x - 35), static_cast<int>(drill.box.center.y));

		cv::putText(result.outputImage, label, textPoint, cv::FONT_HERSHEY_SIMPLEX, 0.6, color, 2);
	}

	std::string status = resultToString(result);
	cv::Scalar statusColor(0, 180, 0);

	if (!result.isComplete)
		statusColor = cv::Scalar(0, 0, 255);

	cv::putText(result.outputImage, status, cv::Point(30, 50), cv::FONT_HERSHEY_SIMPLEX, 1.2, statusColor, 3);

	cv::putText(
		result.outputImage,
		countText,
		cv::Point(30, 95),
		cv::FONT_HERSHEY_SIMPLEX,
		0.8,
		statusColor,
		2
	);

	return result;
}

std::string drillTypeToString(DrillType type)
{
	if (type == DrillType::Thin)
		return "THIN";

	if (type == DrillType::Medium)
		return "MEDIUM";

	return "THICK";
}

std::string resultToString(const InspectionResult& result)
{
	if (result.isComplete)
		return "COMPLETE";

	return "INCOMPLETE - not 2/2/2";
}


