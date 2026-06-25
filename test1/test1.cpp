#include <iostream>
#include <opencv2/opencv.hpp>
#include <vector>
#include "detection.h"

#define PHOTOS_PATH R"(C:\Users\HP\OneDrive\Pulpit\vision_systems\vision_systems_project\photos)"

//funkcja potrzebna do zmiany rozmiaru obrazu
void showSmall(const std::string& windowName, const cv::Mat& image, double scale = 0.45)
{
    // Tworzymy macierz na pomniejszony obraz.
    cv::Mat smallImage;

    // Zmieniamy rozmiar obrazu.
    cv::resize(image, smallImage, cv::Size(), scale, scale);

    // Wyswietlamy pomniejszony obraz.
    cv::imshow(windowName, smallImage);
}

int main()
{
    setlocale(LC_ALL, "Polish");

    std::vector<cv::String> imagePaths;
    cv::glob(std::string(PHOTOS_PATH) + "\\*.jpg", imagePaths, false);

    for (const cv::String& path : imagePaths)
    {
        cv::Mat image = cv::imread(path);

        InspectionResult result = inspectImage(image);

        std::cout << "========================================" << std::endl;
        std::cout << "Plik: " << path << std::endl;
        std::cout << "Liczba wykrytych wiertel: " << result.detectedCount << std::endl;

        if (result.detectedCount == 6)
        {
            for (int i = 0; i < static_cast<int>(result.drills.size()); i++)
            {
                std::cout << "Wiertlo " << i + 1;
                std::cout << " - " << drillTypeToString(result.drills[i].type);
                std::cout << ", grubosc: " << result.drills[i].width << " px" << std::endl;
            }
        }

        // Wypisujemy koncowy wynik kontroli.
        std::cout << "Wynik: " << resultToString(result) << std::endl;

		showSmall("Binary Image", result.binaryImage);
        showSmall("Result", result.outputImage);

        char key = static_cast<char>(cv::waitKey(0));
        if (key == 'q' || key == 'Q')
            break;
    }
}