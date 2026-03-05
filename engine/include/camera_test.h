#pragma once
#include "camera.h"
#include "camera_orthographic.h"
#include "camera_perspective.h"
#include <cassert>
#include <string>
#include <glm/gtc/matrix_transform.hpp>

namespace test {

    /**
     * @class TestCamera
     * @brief A test implementation of the Camera class for validating camera functionalities.
     */
    class TestCamera : public Camera {
    public:
        /**
         * @brief Default constructor for TestCamera.
         */
        TestCamera() : Camera() {}

        /**
         * @brief Constructor for TestCamera with a specified name.
         * @param name The name of the camera.
         */
        TestCamera(const std::string& name) : Camera() { setName(name); }

        /**
         * @brief Destructor for TestCamera.
         */
        ~TestCamera() override = default;

        /**
         * @brief Updates the projection matrix of the camera.
         *
         * This implementation sets the projection matrix to an identity matrix for testing purposes.
         */
        void updateProjection() override {
            glm::mat4 projection = glm::mat4(1.0f);
            setProjectionMatrix(projection);
        }

        /**
         * @brief Creates a clone of the TestCamera.
         * @return A dynamically allocated clone of the TestCamera.
         */
        Node* clone() const override {
            TestCamera* cloned = new TestCamera(getName());
            cloned->setProjectionMatrix(getProjection());
            cloned->setNearPlane(getNearPlane());
            cloned->setFarPlane(getFarPlane());
            return cloned;
        }

        /**
         * @brief Move constructor for TestCamera.
         */
        TestCamera(TestCamera&&) noexcept = default;

        /**
         * @brief Move assignment operator for TestCamera.
         * @return Reference to the assigned object.
         */
        TestCamera& operator=(TestCamera&&) noexcept = default;
    };

    /**
     * @brief Tests the constructors of the TestCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_camera_constructors();

    /**
     * @brief Tests projection matrix operations of the TestCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_camera_projection();

    /**
     * @brief Tests the constructor of the OrthographicCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_orthographic_camera_constructor();

    /**
     * @brief Tests the constructor of the PerspectiveCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_perspective_camera_constructor();

    /**
     * @brief Tests projection updates for the OrthographicCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_orthographic_camera_projection();

    /**
     * @brief Tests projection updates for the PerspectiveCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_perspective_camera_projection();

    /**
     * @brief Tests setting a projection matrix in the TestCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_camera_set_projection();

    /**
     * @brief Tests setting near and far planes in the OrthographicCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_orthographic_camera_set_planes();

    /**
     * @brief Tests setting FOV and aspect ratio in the PerspectiveCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_perspective_camera_set_fov_aspect();

    /**
     * @brief Tests the cloning functionality of the TestCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_camera_clone();

    /**
     * @brief Runs all camera-related tests.
     * @return true if all tests pass, false otherwise.
     */
    bool run_camera_tests();

}
