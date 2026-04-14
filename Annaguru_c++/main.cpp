#include <opencv2/opencv.hpp>
#include <iostream>
#include <fstream>
#include <vector>

using namespace std;
using namespace cv;
using namespace cv::dnn;

// --- CONFIGURATION ---
// PASTE YOUR COPIED PATHS HERE
const string MODEL_PATH = "/Users/selvikoilraj/Downloads/yolo11n.onnx";
const string CLASS_PATH = "/Users/selvikoilraj/CLionProjects/Annaguru_c++/classes.txt";
int main() {
    // 1. Check if files exist before doing anything
    ifstream f_model(MODEL_PATH);
    ifstream f_class(CLASS_PATH);

    if (!f_model.good() || !f_class.good()) {
        cout << "❌ ERROR: Cannot find yolo11n.onnx or classes.txt!" << endl;
        cout << "Path searched: " << MODEL_PATH << endl;
        return -1;
    }

    // 2. Load the Names
    vector<string> class_list;
    string line;
    while (getline(f_class, line)) {
        class_list.push_back(line);
    }

    // 3. Load the YOLO11 Brain
    Net net = readNetFromONNX(MODEL_PATH);

    // Use the Mac CPU (Optimized for Apple Silicon)
    net.setPreferableBackend(DNN_BACKEND_OPENCV);
    net.setPreferableTarget(DNN_TARGET_CPU);

    // 4. Open Camera
    VideoCapture cap(0);
    if (!cap.isOpened()) {
        cout << "❌ ERROR: Camera not found!" << endl;
        return -1;
    }

    Mat frame;
    cout << "✅ Annaguru is running! Press 'Esc' to quit." << endl;

    while (waitKey(1) != 27) {
        cap >> frame;
        if (frame.empty()) break;

        // 5. Image Pre-processing (YOLO11 needs 640x640)
        Mat blob = blobFromImage(frame, 1/255.0, Size(640, 640), Scalar(), true, false);
        net.setInput(blob);

        // 6. Run Detection
        vector<Mat> outputs;
        net.forward(outputs, net.getUnconnectedOutLayersNames());

        // 7. Process Detections (Unscramble YOLO11 format)
        Mat output = outputs[0];
        // YOLO11 outputs [1, 84, 8400]. We reshape to [84, 8400]
        int rows = output.size[1]; // 84
        int dimensions = output.size[2]; // 8400
        output = output.reshape(1, rows);
        cv::transpose(output, output); // Now [8400, 84]

        float *data = (float *)output.data;
        for (int i = 0; i < dimensions; ++i) {
            float *row = data + (i * rows);
            float score = 0;
            int class_id = -1;

            // Find best class match (Classes start at index 4)
            for (int j = 4; j < rows; ++j) {
                if (row[j] > score) {
                    score = row[j];
                    class_id = j - 4;
                }
            }

            // Only show if sure (Confidence > 40%)
            if (score > 0.40) {
                float x = row[0];
                float y = row[1];
                float w = row[2];
                float h = row[3];

                // Scale boxes to match camera window size
                int left = int((x - 0.5 * w) * (frame.cols / 640.0));
                int top = int((y - 0.5 * h) * (frame.rows / 640.0));
                int width = int(w * (frame.cols / 640.0));
                int height = int(h * (frame.rows / 640.0));

                // Draw Box
                rectangle(frame, Rect(left, top, width, height), Scalar(0, 255, 0), 2);

                // Draw Label
                string label = class_list[class_id] + " (" + to_string(int(score * 100)) + "%)";
                putText(frame, label, Point(left, top - 10), FONT_HERSHEY_SIMPLEX, 0.6, Scalar(0, 255, 0), 2);
            }
        }

        // 8. Show everything
        imshow("Annaguru: Real-Time Grocery Recognition", frame);
    }

    return 0;
}