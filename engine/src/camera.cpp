#include "camera.h"
#include <glm/gtc/matrix_transform.hpp>

/**
 * @brief Default constructor for the Camera class.
 *
 * Initializes the projection matrix to an identity matrix, the near clipping plane to 0.1,
 * and the far clipping plane to 100.0.
 */
Camera::Camera()
   : projectionMatrix(1.0f), nearPlane(0.1f), farPlane(100.0f) {
}
