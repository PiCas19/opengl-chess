#pragma once
#include "mesh.h"
#include <cassert>
#include <string>
#include <glm/mat4x4.hpp>
#include <memory>

namespace test {

    /**
     * @brief Tests the constructor of the Mesh class.
     * @return true if the test passes, false otherwise.
     */
    bool test_mesh_constructor();

    /**
     * @brief Tests adding vertices to the Mesh class.
     * @return true if the test passes, false otherwise.
     */
    bool test_mesh_add_vertex();

    /**
     * @brief Tests retrieving vertices by level of detail (LOD).
     * @return true if the test passes, false otherwise.
     */
    bool test_mesh_get_vertices_by_lod();

    /**
     * @brief Tests the render method of the Mesh class.
     * @return true if the test passes, false otherwise.
     */
    bool test_mesh_render();

    /**
     * @brief Tests retrieving the material of the Mesh class.
     * @return true if the test passes, false otherwise.
     */
    bool test_mesh_get_material();

    /**
     * @brief Tests retrieving vertex colors by ID.
     * @return true if the test passes, false otherwise.
     */
    bool test_mesh_get_color_by_id();

    /**
     * @brief Runs all tests for the Mesh class.
     * @return true if all tests pass, false otherwise.
     */
    bool run_mesh_tests();

}
