#include "light_test.h"
#include "light_omnidirectional.h"
#include "light_spot.h"
#include "light_directional.h"
#include "light.h"
#include <iostream>

namespace test {

    /**
     * @brief Tests the constructors of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_constructors() {
        TestLight light("Test Light", 1, glm::vec4(0.5f), glm::vec4(0.5f), glm::vec4(0.5f));

        assert(light.getLightNumber() == 1);
        assert(light.getIntensity() == 1.0f);
        assert(light.getAmbient() == glm::vec4(0.5f));
        assert(light.getDiffuse() == glm::vec4(0.5f));
        assert(light.getSpecular() == glm::vec4(0.5f));

        return true;
    }

    /**
     * @brief Tests intensity-related operations of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_intensity() {
        TestLight light("Test Light", 1, glm::vec4(0.5f), glm::vec4(0.5f), glm::vec4(0.5f));

        light.setIntensity(2.0f);
        assert(light.getIntensity() == 2.0f);

        return true;
    }

    /**
     * @brief Tests color-related operations of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_color() {
        TestLight light("Test Light", 1, glm::vec4(0.5f), glm::vec4(0.5f), glm::vec4(0.5f));

        assert(light.getAmbient() == glm::vec4(0.5f));
        assert(light.getDiffuse() == glm::vec4(0.5f));
        assert(light.getSpecular() == glm::vec4(0.5f));

        return true;
    }

    /**
     * @brief Tests the rendering functionality of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_render() {
        TestLight light("Test Light", 1, glm::vec4(0.5f), glm::vec4(0.5f), glm::vec4(0.5f));

        glm::mat4 view = glm::mat4(1.0f);
        light.render(view, nullptr);

        return true;
    }

    /**
     * @brief Tests the cloning functionality of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_clone() {
        TestLight light("Test Light", 1, glm::vec4(0.5f), glm::vec4(0.5f), glm::vec4(0.5f));

        Light* clonedLight = dynamic_cast<Light*>(light.clone());

        assert(clonedLight != nullptr);
        assert(clonedLight->getLightNumber() == light.getLightNumber());
        assert(clonedLight->getAmbient() == light.getAmbient());
        assert(clonedLight->getDiffuse() == light.getDiffuse());
        assert(clonedLight->getSpecular() == light.getSpecular());

        delete clonedLight;
        return true;
    }

    /**
     * @brief Tests the rendering functionality of the DirectionalLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_directional_light() {
        DirectionalLight light("Directional Light", 1, glm::vec4(0.5f), glm::vec4(0.5f), glm::vec4(0.5f));

        light.render(glm::mat4(1.0f), nullptr);

        return true;
    }

    /**
     * @brief Tests the rendering functionality of the OmnidirectionalLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_omnidirectional_light() {
        OmnidirectionalLight light("Omni Light", 2, glm::vec4(0.5f), glm::vec4(0.5f), glm::vec4(0.5f));

        light.render(glm::mat4(1.0f), nullptr);

        return true;
    }

    /**
     * @brief Tests the rendering functionality of the SpotLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_spot_light() {
        SpotLight light("Spot Light", 3, glm::vec4(0.5f), glm::vec4(0.5f), glm::vec4(0.5f), 45.0f, glm::vec3(0.0f, -1.0f, 0.0f));

        light.render(glm::mat4(1.0f), nullptr);

        return true;
    }

    /**
     * @brief Runs all light-related tests.
     * @return true if all tests pass, false otherwise.
     */
    bool run_light_tests() {
        bool all_passed = true;

        all_passed &= test_light_constructors();
        std::cout << "Light constructor test passed\n";

        all_passed &= test_light_intensity();
        std::cout << "Light intensity test passed\n";

        all_passed &= test_light_color();
        std::cout << "Light color test passed\n";

        all_passed &= test_light_render();
        std::cout << "Light render test passed\n";

        all_passed &= test_light_clone();
        std::cout << "Light clone test passed\n";

        all_passed &= test_directional_light();
        std::cout << "Directional light test passed\n";

        all_passed &= test_omnidirectional_light();
        std::cout << "Omnidirectional light test passed\n";

        all_passed &= test_spot_light();
        std::cout << "Spot light test passed\n";

        if (all_passed) {
            std::cout << "All Light tests passed!\n";
        } else {
            std::cout << "Some Light tests failed!\n";
        }

        return all_passed;
    }

}
