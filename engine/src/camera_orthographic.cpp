#include "camera_orthographic.h"
#include <glm/gtc/matrix_transform.hpp>

/**
 * @class OrthographicCamera
 * @brief Represents an orthographic camera in the scene graph.
 *
 * This camera uses an orthographic projection, defined by left, right, bottom,
 * top, near, and far planes.
 */

/**
 * @brief Constructs an OrthographicCamera with specified projection parameters.
 *
 * @param left The left plane of the orthographic projection.
 * @param right The right plane of the orthographic projection.
 * @param bottom The bottom plane of the orthographic projection.
 * @param top The top plane of the orthographic projection.
 * @param near The near clipping plane distance.
 * @param far The far clipping plane distance.
 */
OrthographicCamera::OrthographicCamera(float left, float right, float bottom, float top, float near, float far)
   : left(left), right(right), bottom(bottom), top(top) {
   setNearPlane(near);
   setFarPlane(far);
   updateProjection();
}

/**
 * @brief Updates the orthographic projection matrix.
 *
 * Computes a new orthographic projection matrix using the specified
 * planes and updates the camera's projection matrix.
 */
void OrthographicCamera::updateProjection() {
   setProjectionMatrix(glm::ortho(left, right, bottom, top, getNearPlane(), getFarPlane()));
}

/**
 * @brief Clones the current OrthographicCamera object.
 *
 * Creates a deep copy of the current camera, including its local matrix
 * and children nodes.
 *
 * @return A pointer to the newly cloned OrthographicCamera.
 */
Node* OrthographicCamera::clone() const {
   auto cloned = std::make_unique<OrthographicCamera>(
      getLeft(), getRight(), getBottom(), getTop(),
      getNearPlane(), getFarPlane()
   );

   // Copy the local transformation matrix.
   cloned->setLocalMatrix(getLocalMatrix());

   // Clone and attach all child nodes.
   for (const auto& child : getChildren()) {
      cloned->addChild(std::unique_ptr<Node>(child->clone()));
   }

   return cloned.release();
}
