#pragma once

#include "engine.h"

/**
 * @namespace test
 * @brief Contains test functions for the Engine class.
 */
namespace test {

    /**
     * @brief Tests the initialization of the Engine.
     *
     * Ensures that the Engine is initialized correctly with a window and OpenGL context.
     *
     * @return true if the test passes, false otherwise.
     */
    bool test_engine_initialize();

    /**
     * @brief Tests adding and retrieving nodes in the Engine.
     *
     * Verifies that nodes can be added to the scene graph and retrieved by ID or name.
     *
     * @return true if the test passes, false otherwise.
     */
    bool test_engine_add_and_get_nodes();

    /**
     * @brief Tests the text rendering functionality of the Engine.
     *
     * Verifies that texts can be added, updated, and rendered.
     *
     * @return true if the test passes, false otherwise.
     */
    bool test_engine_text_rendering();

    /**
     * @brief Tests the scene graph rendering in the Engine.
     *
     * Ensures that the scene graph is rendered without errors.
     *
     * @return true if the test passes, false otherwise.
     */
    bool test_engine_scene_rendering();

    /**
     * @brief Runs all tests for the Engine class.
     *
     * Executes all individual tests for the Engine class and outputs the results.
     *
     * @return true if all tests pass, false otherwise.
     */
    bool run_engine_tests();

}
