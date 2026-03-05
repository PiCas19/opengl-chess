#include "free_camera.h"
#include "camera.h"
#include <iostream>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/string_cast.hpp>

FreeCamera::FreeCamera(const glm::vec3& startPos,
   const glm::vec3& startFront,
   const glm::vec3& up,
    const glm::vec3& minBound,
    const glm::vec3& maxBound,
   float startYaw,
   float startPitch,
   float moveSpeed,
   float sensitivity
   )
   : cameraPos(startPos)
   , cameraFront(glm::normalize(startFront))
   , cameraUp(glm::normalize(up))
   , minBound(minBound)
   , maxBound(maxBound)
   , yaw(startYaw)
   , pitch(startPitch)
   , moveSpeed(moveSpeed)
   , sensitivity(sensitivity)
   , camera(nullptr)
{
   updateCameraVectors();
}



void FreeCamera::setCamera(Camera* cam) {
   camera = cam;
   applyToCamera();
}

void clamp(float& value, float min, float max) {
    if (value < min) value = min;
    else if (value > max) value = max;
}

void FreeCamera::clampPosition() {
    clamp(cameraPos.x, minBound.x, maxBound.x);
    clamp(cameraPos.y, minBound.y, maxBound.y);
    clamp(cameraPos.z, minBound.z, maxBound.z);
}

void FreeCamera::moveForward(float delta) {
    cameraPos += cameraFront * (moveSpeed * delta);
    clampPosition();
    applyToCamera();
}

void FreeCamera::moveBackward(float delta) {
    cameraPos -= cameraFront * (moveSpeed * delta);
    clampPosition();
    applyToCamera();
}

void FreeCamera::moveLeft(float delta) {
    cameraPos -= cameraRight * (moveSpeed * delta);
    clampPosition();
    applyToCamera();
}

void FreeCamera::moveRight(float delta) {
    cameraPos += cameraRight * (moveSpeed * delta);
    clampPosition();
    applyToCamera();
}

void FreeCamera::moveUp(float delta) {
    cameraPos += cameraUp * (moveSpeed * delta);
    clampPosition();
    applyToCamera();
}

void FreeCamera::moveDown(float delta) {
    cameraPos -= cameraUp * (moveSpeed * delta);
    clampPosition();
    applyToCamera();
}



void FreeCamera::updateMovementSpeed(float delta) {
    moveSpeed += delta;
    clamp(moveSpeed, 1.0f, 10.0f);
}

void FreeCamera::updateRotationSpeed(float delta) {
    sensitivity += delta;
    clamp(sensitivity, 1.0f, 10.0f);
}

void FreeCamera::rotateYaw(float delta) {
   yaw += delta * sensitivity;
   if (yaw >= 360.0f)
      yaw -= 360.0f;
   if (yaw < 0.0f)
      yaw += 360.0f;

   updateCameraVectors();
}

void FreeCamera::rotatePitch(float delta) {
   pitch += delta * sensitivity;
   if (pitch > 89.0f)
      pitch = 89.0f;
   if (pitch < -89.0f)
      pitch = -89.0f;

   updateCameraVectors();
}

void FreeCamera::setMoveSpeed(float speed) {
   moveSpeed = speed;
}

void FreeCamera::setSensitivity(float sens) {
   sensitivity = sens;
}

float FreeCamera::getMoveSpeed(){
    return moveSpeed;
}
float FreeCamera::getSensitivity(){
    return sensitivity;
}
void FreeCamera::updateCameraVectors() {
   glm::vec3 front;
   front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
   front.y = sin(glm::radians(pitch));
   front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
   cameraFront = glm::normalize(front);

   cameraRight = glm::normalize(glm::cross(cameraFront, glm::vec3(0.0f, 1.0f, 0.0f)));

   cameraUp = glm::normalize(glm::cross(cameraRight, cameraFront));

   applyToCamera();
}


void FreeCamera::applyToCamera() {
   if (camera) {
      glm::mat4 view = glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
      camera->setLocalMatrix(glm::inverse(view));
   }
}

glm::mat4 FreeCamera::getViewMatrix() const {
   return glm::lookAt(cameraPos, cameraPos + cameraFront, cameraUp);
}

void FreeCamera::printInfo() const {
    std::cout<<"Camera Matrix:"<<std::endl;
    std::cout<<glm::to_string(camera->getLocalMatrix())<<std::endl;

   std::cout << "Camera Position: ("
      << cameraPos.x << ", "
      << cameraPos.y << ", "
      << cameraPos.z << ")\n";
   std::cout << "Camera Front: ("
      << cameraFront.x << ", "
      << cameraFront.y << ", "
      << cameraFront.z << ")\n";
   std::cout << "Camera Up: ("
      << cameraUp.x << ", "
      << cameraUp.y << ", "
      << cameraUp.z << ")\n";
   std::cout << "Yaw: " << yaw << ", Pitch: " << pitch << "\n";
   std::cout << "MoveSpeed: " << moveSpeed
      << ", Sensitivity: " << sensitivity << "\n";

   std::cout << "------------------------\n";
}
