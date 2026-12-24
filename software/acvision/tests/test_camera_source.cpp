/**
 * @file test_camera_source.cpp
 * @brief Regression tests for dropped frames from URL and device sources.
 */

#include <gtest/gtest.h>
#include <opencv2/opencv.hpp>

#include "camera/camera.hpp"

TEST(CameraSourceTest, UrlStreamFailureDoesNotThrow)
{
    ac::Camera camera("invalid://stream");
    cv::Mat frame;

    EXPECT_NO_THROW({
        EXPECT_FALSE(camera.capture_frame(frame));
    });
}

TEST(CameraSourceTest, DeviceStreamFailureDoesNotThrow)
{
    // A non-negative out-of-range index fails to open without selecting hardware.
    ac::Camera camera(9999, ac::Resolution::VGA);
    cv::Mat frame;

    EXPECT_NO_THROW({
        EXPECT_FALSE(camera.capture_frame(frame));
    });
}
