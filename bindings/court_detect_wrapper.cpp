#include <opencv2/opencv.hpp>
#include "CourtLinePixelDetector.h"

extern "C" {
    
    CourtLinePixelDetector* create_detector() {
        return new CourtLinePixelDetector();
    }

    void process_image(CourtLinePixelDetector* detector, unsigned char* data, int width, int height, int channels, unsigned char* output) {
        if (!detector || !data || !output) return;

        // Convert raw image data into OpenCV Mat
        cv::Mat inputImage(height, width, channels == 3 ? CV_8UC3 : CV_8UC1, data);
        cv::Mat binaryImage = detector->run(inputImage, "white");

        // Copy result back to output buffer
        memcpy(output, binaryImage.data, width * height);
    }

    void free_detector(CourtLinePixelDetector* detector) {
        delete detector;
    }

}
