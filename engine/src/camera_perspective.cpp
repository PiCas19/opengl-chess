#include "camera_perspective.h"
#include <glm/gtc/matrix_transform.hpp>

/**
 * @brief Constructs a PerspectiveCamera with specified parameters.
 *
 * Initializes the field of view (FOV), aspect ratio, near clipping plane, and
 * far clipping plane. Automatically updates the projection matrix upon creation.
 *
 * @param fov The field of view in degrees.
 * @param aspectRatio The aspect ratio of the viewport (width/height).
 * @param nearPlane The near clipping plane distance.
 * @param farPlane The far clipping plane distance.
 */
PerspectiveCamera::PerspectiveCamera(float fov, float aspectRatio, float nearPlane, float farPlane)
   : fov(fov), aspectRatio(aspectRatio) {
   setNearPlane(nearPlane);
   setFarPlane(farPlane);
   updateProjection();
}

/**
 * @brief Updates the perspective projection matrix.
 *
 * Recomputes the projection matrix using the current field of view (FOV),
 * aspect ratio, and near/far clipping planes. The computed matrix is then
 * set as the camera's projection matrix.
 */
void PerspectiveCamera::updateProjection() {
   setProjectionMatrix(glm::perspective(glm::radians(fov), aspectRatio, getNearPlane(), getFarPlane()));
}

/**
 * @brief Clones the current PerspectiveCamera object.
 *
 * Creates a deep copy of the current camera, including its field of view,
 * aspect ratio, near and far clipping planes, local matrix, and child nodes.
 *
 * @return A pointer to the newly cloned PerspectiveCamera object.
 */
Node* PerspectiveCamera::clone() const {
   auto cloned = std::make_unique<PerspectiveCamera>(
      getFov(), getAspectRatio(),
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
