#pragma once
#include "material.h"
#include <cassert>
#include <string>
#include <glm/vec4.hpp>

namespace test {

    /**
     * @brief Tests the default constructor of the Material class.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_default_constructor();

    /**
     * @brief Tests the parameterized constructor of the Material class.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_parameterized_constructor();

    /**
     * @brief Tests the set and get methods for material properties.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_property_setters_getters();

    /**
     * @brief Tests setting and retrieving the texture of a material.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_texture();

    /**
     * @brief Tests the alpha (transparency) property of a material.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_alpha();

    /**
     * @brief Tests the apply method of the Material class.
     * @return true if the test passes, false otherwise.
     */
    bool test_material_apply();

    /**
     * @brief Runs all tests for the Material class.
     * @return true if all tests pass, false otherwise.
     */
    bool run_material_tests();

}
