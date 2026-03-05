#pragma once
#include "light.h"
#include "light_omnidirectional.h"
#include "light_directional.h"
#include "light_spot.h"
#include <cassert>
#include <string>
#include <glm/gtc/matrix_transform.hpp>

namespace test {

    /**
     * @class TestLight
     * @brief A test implementation of the Light class for validating light functionalities.
     */
    class TestLight : public Light {
    public:
        /**
         * @brief Constructor for TestLight.
         * @param name The name of the light.
         * @param lightNumber The unique number identifying the light.
         * @param ambient The ambient light color.
         * @param diffuse The diffuse light color.
         * @param specular The specular light color.
         */
        TestLight(const std::string& name, int lightNumber, const glm::vec4& ambient,
                  const glm::vec4& diffuse, const glm::vec4& specular)
            : Light(name, lightNumber, ambient, diffuse, specular) {}

        /**
         * @brief Destructor for TestLight.
         */
        ~TestLight() override = default;

        /**
         * @brief Renders the light. This implementation does nothing.
         * @param view The view matrix.
         * @param ptr An optional pointer to additional data.
         */
        void render(const glm::mat4& view, void* ptr) override {}

        /**
         * @brief Creates a clone of the TestLight.
         * @return A dynamically allocated clone of the TestLight.
         */
        Node* clone() const override {
            TestLight* cloned = new TestLight(getName(), getLightNumber(), getAmbient(), getDiffuse(), getSpecular());
            cloned->setIntensity(getIntensity());
            cloned->setConstantAttenuation(getConstantAttenuation());
            cloned->setLinearAttenuation(getLinearAttenuation());
            cloned->setQuadraticAttenuation(getQuadraticAttenuation());
            return cloned;
        }

        /**
         * @brief Move constructor for TestLight.
         */
        TestLight(TestLight&&) noexcept = default;

        /**
         * @brief Move assignment operator for TestLight.
         * @return Reference to the assigned object.
         */
        TestLight& operator=(TestLight&&) noexcept = default;
    };

    /**
     * @brief Tests the constructors of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_constructors();

    /**
     * @brief Tests intensity-related operations of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_intensity();

    /**
     * @brief Tests color-related operations of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_color();

    /**
     * @brief Tests the render functionality of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_render();

    /**
     * @brief Tests the cloning functionality of the TestLight class.
     * @return true if the test passes, false otherwise.
     */
    bool test_light_clone();

    /**
     * @brief Tests the directional light functionality.
     * @return true if the test passes, false otherwise.
     */
    bool test_directional_light();

    /**
     * @brief Tests the omnidirectional light functionality.
     * @return true if the test passes, false otherwise.
     */
    bool test_omnidirectional_light();

    /**
     * @brief Tests the spot light functionality.
     * @return true if the test passes, false otherwise.
     */
    bool test_spot_light();

    /**
     * @brief Runs all light-related tests.
     * @return true if all tests pass, false otherwise.
     */
    bool run_light_tests();

}
