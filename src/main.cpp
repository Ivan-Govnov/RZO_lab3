#include <opencv2/opencv.hpp>
using namespace cv;
using namespace std;

int main()
{
    Mat img = imread("image_png.png");
    if (img.empty()) return -1;

    imshow("Original", img);

    Mat hsv;
    cvtColor(img, hsv, COLOR_BGR2HSV);


    Scalar lower(80, 70, 70);
    Scalar upper(100, 255, 255);

    Mat mask;
    inRange(hsv, lower, upper, mask);


    Mat kernel = getStructuringElement(MORPH_ELLIPSE, Size(5,5));
    morphologyEx(mask, mask, MORPH_OPEN, kernel);
    morphologyEx(mask, mask, MORPH_CLOSE, kernel);

    imshow("Mask", mask);
    imwrite("mask.jpg", mask);

    Scalar lower1(95, 50, 10);
    Scalar upper1(115, 255, 120);

    Mat mask1;
    inRange(hsv, lower1, upper1, mask1);


    Mat kernel1 = getStructuringElement(MORPH_ELLIPSE, Size(5,5));
    morphologyEx(mask1, mask1, MORPH_OPEN, kernel1);
    morphologyEx(mask1, mask1, MORPH_CLOSE, kernel1);

    imshow("Mask1", mask1);
    imwrite("mask1.jpg", mask1);


    waitKey(0);
    return 0;
}