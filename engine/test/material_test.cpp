/**
 * @file material_test.cpp
 * @brief Implementation of Material class tests.
 */

#include "material_test.h"
#include "material.h"
#include <iostream>

namespace test {
    /**
     * @brief Tests the default constructor of the Material class.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_default_constructor() {
        Material material;
        assert(material.getEmission() == glm::vec4(0.0f));
        assert(material.getAmbient() == glm::vec4(0.0f));
        assert(material.getDiffuse() == glm::vec4(0.0f));
        assert(material.getSpecular() == glm::vec4(0.0f));
        assert(material.getShininess() == 0.0f);
        assert(material.getTexture() == nullptr);
        return true;
    }
    /**
     * @brief Tests the parameterized constructor of the Material class.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_parameterized_constructor() {
        glm::vec4 emission(1.0f, 0.5f, 0.0f, 1.0f);
        glm::vec4 ambient(0.1f, 0.1f, 0.1f, 1.0f);
        glm::vec4 diffuse(0.8f, 0.7f, 0.6f, 1.0f);
        glm::vec4 specular(0.9f, 0.9f, 0.9f, 1.0f);
        float shininess = 32.0f;

        Material material("TestMaterial", emission, ambient, diffuse, specular, shininess);
        assert(material.getEmission() == emission);
        assert(material.getAmbient() == ambient);
        assert(material.getDiffuse() == diffuse);
        assert(material.getSpecular() == specular);
        assert(material.getShininess() == shininess);
        return true;
    }
    /**
     * @brief Tests the set and get methods for material properties.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_property_setters_getters() {
        Material material;
        glm::vec4 emission(0.2f, 0.3f, 0.4f, 1.0f);
        glm::vec4 ambient(0.1f, 0.1f, 0.1f, 1.0f);
        glm::vec4 diffuse(0.5f, 0.5f, 0.5f, 1.0f);
        glm::vec4 specular(1.0f, 1.0f, 1.0f, 1.0f);
        float shininess = 16.0f;
        material.setEmission(emission);
        material.setAmbient(ambient);
        material.setDiffuse(diffuse);
        material.setSpecular(specular);
        material.setShininess(shininess);

        assert(material.getEmission() == emission);
        assert(material.getAmbient() == ambient);
        assert(material.getDiffuse() == diffuse);
        assert(material.getSpecular() == specular);
        assert(material.getShininess() == shininess);
        return true;
    }
    /**
     * @brief Tests the alpha (transparency) property of a material.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_alpha() {
        Material material;
        material.setAlpha(0.5f);
        assert(material.getAlpha() == 0.5f);
        return true;
    }
    /**
     * @brief Tests the apply method of the Material class.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_apply() {
        Material material("TestMaterial", glm::vec4(1.0f), glm::vec4(0.5f), glm::vec4(0.5f), glm::vec4(0.5f), 32.0f);
        material.apply();
        return true;
    }
    /**
     * @brief Runs all tests for the Material class.
     * @return true if all tests pass, false otherwise.
     */
    bool run_material_tests() {
        bool all_passed = true;

        all_passed &= test_material_default_constructor();
        std::cout << "Default constructor test passed\n";

        all_passed &= test_material_parameterized_constructor();
        std::cout << "Parameterized constructor test passed\n";

        all_passed &= test_material_property_setters_getters();
        std::cout << "Property setters/getters test passed\n";

        all_passed &= test_material_alpha();
        std::cout << "Alpha test passed\n";

        all_passed &= test_material_apply();
        std::cout << "Apply method test passed\n";

        if (all_passed) {
            std::cout << "All Material tests passed!\n";
        } else {
            std::cout << "Some Material tests failed!\n";
        }
        return all_passed;
    }

}
