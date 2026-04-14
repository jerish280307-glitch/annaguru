#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <iostream>
#include <fstream>

using namespace cv;
using namespace std;

int main() {

    // 🔥 Load YOLO Model SAFELY
    dnn::Net net;

    try {
        net = dnn::readNet("yolov5s.onnx");
        cout << "✅ YOLO Model Loaded Successfully\n";
    } catch (const exception& e) {
        cout << "❌ Error loading model:\n" << e.what() << endl;
        cout << "👉 Check if yolov5s.onnx is in project folder\n";
        return -1;
    }

    // 🔥 Load class names
    vector<string> classNames;
    ifstream ifs("coco.names");

    if (!ifs.is_open()) {
        cout << "❌ coco.names file not found\n";
        return -1;
    }

    string line;
    while (getline(ifs, line)) {
        classNames.push_back(line);
    }

    // 📷 Open Camera
    VideoCapture cap(0);

    if (!cap.isOpened()) {
        cout << "❌ Camera not working\n";
        return -1;
    }

    Mat frame;

    while (true) {
        cap >> frame;
        if (frame.empty()) break;

        // 🔥 Convert to blob
        Mat blob;
        dnn::blobFromImage(frame, blob, 1/255.0, Size(640, 640), Scalar(), true, false);

        net.setInput(blob);

        vector<Mat> outputs;
        net.forward(outputs, net.getUnconnectedOutLayersNames());

        vector<string> detectedObjects;

        // 🔥 SIMPLE parsing
        for (int i = 0; i < outputs.size(); i++) {

            float* data = (float*)outputs[i].data;

            for (int j = 0; j < outputs[i].rows; j++, data += outputs[i].cols) {

                float confidence = data[4];

                if (confidence > 0.5) {

                    int classId = max_element(data + 5, data + outputs[i].cols) - (data + 5);

                    string label = classNames[classId];

                    // Only show food items
                    if (label == "apple" || label == "banana" || label == "orange" || label == "sandwich") {
                        detectedObjects.push_back(label);

                        putText(frame, label,
                                Point(50, 50 + 30 * j),
                                FONT_HERSHEY_SIMPLEX,
                                1, Scalar(0, 255, 0), 2);
                    }
                }
            }
        }

        // 🧾 Print detections
        if (!detectedObjects.empty()) {
            cout << "\n📷 Detected:\n";
            for (string obj : detectedObjects) {
                cout << "- " << obj << endl;
            }
        }

        imshow("ANNAGURU AI", frame);

        if (waitKey(1) == 27) break; // ESC to exit
    }

    return 0;
}