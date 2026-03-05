#include "camera_test.h"
#include "camera.h"
#include "camera_perspective.h"
#include "camera_orthographic.h"
#include <iostream>

namespace test {

    /**
     * @brief Tests the constructors of the TestCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_camera_constructors() {
        TestCamera camera;
        float nearPlane = camera.getNearPlane();
        assert(nearPlane > 0.0f);
        float farPlane = camera.getFarPlane();
        assert(farPlane > 0.0f);
        assert(camera.getProjection() == glm::mat4(1.0f));

        return true;
    }

    /**
     * @brief Tests projection matrix operations of the TestCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_camera_projection() {
        TestCamera camera;
        glm::mat4 projection = glm::mat4(1.0f);
        camera.setProjectionMatrix(projection);
        assert(camera.getProjection() == projection);
        return true;
    }

    /**
     * @brief Tests the constructor of the OrthographicCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_orthographic_camera_constructor() {
        OrthographicCamera camera(-1.0f, 1.0f, -1.0f, 1.0f, 0.1f, 100.0f);
        assert(camera.getLeft() == -1.0f);
        assert(camera.getRight() == 1.0f);
        assert(camera.getBottom() == -1.0f);
        assert(camera.getTop() == 1.0f);
        assert(camera.getNearPlane() == 0.1f);
        assert(camera.getFarPlane() == 100.0f);
        return true;
    }

    /**
     * @brief Tests the constructor of the PerspectiveCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_perspective_camera_constructor() {
        PerspectiveCamera camera(45.0f, 1.77f, 0.1f, 1000.0f);
        assert(camera.getFov() == 45.0f);
        assert(camera.getAspectRatio() == 1.77f);
        assert(camera.getNearPlane() == 0.1f);
        assert(camera.getFarPlane() == 1000.0f);
        return true;
    }

    /**
     * @brief Tests projection updates for the OrthographicCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_orthographic_camera_projection() {
        OrthographicCamera camera(-1.0f, 1.0f, -1.0f, 1.0f, 0.1f, 100.0f);
        camera.updateProjection();
        assert(camera.getProjection() != glm::mat4(1.0f));
        return true;
    }

    /**
     * @brief Tests projection updates for the PerspectiveCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_perspective_camera_projection() {
        PerspectiveCamera camera(45.0f, 1.77f, 0.1f, 1000.0f);
        camera.updateProjection();
        assert(camera.getProjection() != glm::mat4(1.0f));
        return true;
    }

    /**
     * @brief Tests setting a projection matrix in the TestCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_camera_set_projection() {
        TestCamera camera;
        glm::mat4 projection = glm::mat4(1.0f);
        camera.setProjectionMatrix(projection);
        assert(camera.getProjection() == projection);
        return true;
    }

    /**
     * @brief Tests setting near and far planes in the OrthographicCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_orthographic_camera_set_planes() {
        OrthographicCamera camera(-1.0f, 1.0f, -1.0f, 1.0f, 0.1f, 100.0f);
        camera.setNearPlane(0.2f);
        camera.setFarPlane(200.0f);
        assert(camera.getNearPlane() == 0.2f);
        assert(camera.getFarPlane() == 200.0f);
        return true;
    }

    /**
     * @brief Tests setting FOV and aspect ratio in the PerspectiveCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_perspective_camera_set_fov_aspect() {
        PerspectiveCamera camera(45.0f, 1.77f, 0.1f, 1000.0f);
        camera.setFov(60.0f);
        camera.setAspectRatio(1.33f);
        assert(camera.getFov() == 60.0f);
        assert(camera.getAspectRatio() == 1.33f);
        return true;
    }

    /**
     * @brief Tests the cloning functionality of the OrthographicCamera class.
     * @return true if the test passes, false otherwise.
     */
    bool test_camera_clone() {
        OrthographicCamera camera(-1.0f, 1.0f, -1.0f, 1.0f, 0.1f, 100.0f);
        camera.setNearPlane(0.2f);
        camera.setFarPlane(200.0f);
        camera.updateProjection();

        Node* clonedNode = camera.clone();
        Camera* clonedCamera = dynamic_cast<Camera*>(clonedNode);

        assert(clonedCamera != nullptr);

        assert(clonedCamera->getProjection() == camera.getProjection());
        assert(clonedCamera->getNearPlane() == camera.getNearPlane());
        assert(clonedCamera->getFarPlane() == camera.getFarPlane());

        delete clonedCamera;
        return true;
    }

    /**
     * @brief Runs all camera-related tests.
     * @return true if all tests pass, false otherwise.
     */
    bool run_camera_tests() {
        bool all_passed = true;

        all_passed &= test_camera_constructors();
        std::cout << "Camera constructors test passed\n";

        all_passed &= test_camera_projection();
        std::cout << "Camera projection test passed\n";

        all_passed &= test_orthographic_camera_constructor();
        std::cout << "Orthographic camera constructor test passed\n";

        all_passed &= test_perspective_camera_constructor();
        std::cout << "Perspective camera constructor test passed\n";

        all_passed &= test_orthographic_camera_projection();
        std::cout << "Orthographic camera projection test passed\n";

        all_passed &= test_perspective_camera_projection();
        std::cout << "Perspective camera projection test passed\n";

        all_passed &= test_camera_set_projection();
        std::cout << "Set projection matrix test passed\n";

        all_passed &= test_orthographic_camera_set_planes();
        std::cout << "Orthographic camera set planes test passed\n";

        all_passed &= test_perspective_camera_set_fov_aspect();
        std::cout << "Perspective camera FOV and aspect ratio test passed\n";

        all_passed &= test_camera_clone();
        std::cout << "Camera clone test passed\n";

        if (all_passed) {
            std::cout << "All Camera tests passed!" << std::endl;
        } else {
            std::cout << "Some Camera tests failed!" << std::endl;
        }

        return all_passed;
    }

}
