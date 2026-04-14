#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    // Open the webcam (0 is your MacBook's built-in camera)
    cv::VideoCapture cap(0);

    if (!cap.isOpened()) {
        std::cerr << "Error: I cannot find your camera!" << std::endl;
        return -1;
    }

    std::cout << "Camera is starting... Press any key to exit." << std::endl;

    cv::Mat frame;
    while (true) {
        // Grab a frame from the camera
        cap >> frame;
        if (frame.empty()) break;

        // Draw a green box around the center (just to prove it works!)
        cv::rectangle(frame, cv::Rect(200, 150, 240, 180), cv::Scalar(0, 255, 0), 3);

        // Put a title on the window
        cv::putText(frame, "ANNAGURU VISION TEST", cv::Point(30, 50),
                    cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(255, 255, 255), 2);

        // Show the window
        cv::imshow("AnnaGuru Window", frame);

        // Wait 10ms for a key press to exit
        if (cv::waitKey(10) >= 0) break;
    }

    return 0;
}