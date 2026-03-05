#include "chessgame.h"
#include <iostream>
#include <functional>
#include <glm/gtc/matrix_transform.hpp>

ChessGame::ChessGame(int windowWidth, int windowHeight)
   : engine(Engine::getInstance())
   , sceneRoot(nullptr)
   , selectedPiece(nullptr)
   , width(static_cast<float>(windowWidth))
   , height(static_cast<float>(windowHeight))
   , selectionLight(nullptr) {
}

void ChessGame::setupLights() {
    Node* light = engine.getObjectByName("Spotlight");
    if(light) selectionLight = static_cast<SpotLight*>(light);
    selectionLight->setEnabled(false);
}

void ChessGame::initialize() {
   engine.initialize("Chess", static_cast<int>(width), static_cast<int>(height));
   engine.setBackgroundColor(glm::vec3(1.0f, 0.0f, 0.0f));
   setupCallbacks();

   sceneRoot = engine.loadScene("scene.ovo");
   setupCameras();
   setupMenu();
   setupLights();
   updateTextCamera();

   engine.printSceneGraph();
}
void ChessGame::setupMenu() {
    struct MenuEntry {
        MenuText id;
        std::string text;
        glm::vec2 position;
        bool isFreeCamControl;
    };


    float infoStartY = height - 20.0f;
    std::vector<MenuEntry> infoEntries = {
        {MenuText::INFO_HEADER,  "------------ Info ------------", {10.0f, infoStartY}, false},
        {MenuText::FPS,         "FPS: 0",                       {10.0f, infoStartY - 20.0f}, false},
        {MenuText::CAMERA_INFO, "Selected camera: Free Camera", {10.0f, infoStartY - 40.0f}, false},
        {MenuText::MOVSPEED_INFO, "",                          {10.0f, infoStartY - 60.0f}, true},
        {MenuText::ROTSPEED_INFO, "",                          {10.0f, infoStartY - 80.0f}, true}
    };

    float controlsStartY = 180.0f;
    std::vector<MenuEntry> controlEntries = {
        {MenuText::CONTROLS_HEADER,    "------------ Controls ------------",     {10.0f, controlsStartY}, false},
        {MenuText::UNDO_REDO,         "[z/y]: Undo/Redo",                      {10.0f, controlsStartY - 20.0f}, false},
        {MenuText::CAMERA_CHANGE,     "C: Change active camera",               {10.0f, controlsStartY - 40.0f}, false},
        {MenuText::FREECAM_HEADER,    "------------ Free Camera ------------", {10.0f, controlsStartY - 60.0f}, true},
        {MenuText::MOVE_CONTROLS,     "[W/A/S/D]: Move",                       {10.0f, controlsStartY - 80.0f}, true},
        {MenuText::UPDOWN_CONTROLS,   "[Q/E]: Move Up/Down",                   {10.0f, controlsStartY - 100.0f}, true},
        {MenuText::SPEED_CONTROLS,    "[F/G]: Increase/Decrease movement speed", {10.0f, controlsStartY - 120.0f}, true},
        {MenuText::ROTATE_CONTROLS,   "Arrow Keys: Rotate Camera",             {10.0f, controlsStartY - 140.0f}, true},
        {MenuText::ROTSPEED_CONTROLS, "[R/T]: Increase/Decrease rotation speed", {10.0f, controlsStartY - 160.0f}, true}
    };

    for (const auto& entry : infoEntries) {
        int id = engine.addText(
            entry.isFreeCamControl ? "" : entry.text,
            entry.position,
            glm::vec3(1.0f)
        );
        menuTextIds[entry.id] = id;
    }

    for (const auto& entry : controlEntries) {
        int id = engine.addText(
            entry.isFreeCamControl ? "" : entry.text,
            entry.position,
            glm::vec3(1.0f)
        );
        menuTextIds[entry.id] = id;
    }
}

void ChessGame::updateMenuPositions(int windowWidth, int windowHeight) {
    float infoStartY = windowHeight - 20.0f;
    float controlsStartY = 180.0f;

    std::vector<MenuText> infoIds = {
        MenuText::INFO_HEADER,
        MenuText::FPS,
        MenuText::CAMERA_INFO,
        MenuText::MOVSPEED_INFO,
        MenuText::ROTSPEED_INFO
    };

    float infoY = infoStartY;
    for (MenuText id : infoIds) {
        engine.updateTextPosition(menuTextIds[id], glm::vec2(10.0f, infoY));
        infoY -= 20.0f;
    }
    std::vector<MenuText> controlIds = {
        MenuText::CONTROLS_HEADER,
        MenuText::UNDO_REDO,
        MenuText::CAMERA_CHANGE,
        MenuText::FREECAM_HEADER,
        MenuText::MOVE_CONTROLS,
        MenuText::UPDOWN_CONTROLS,
        MenuText::SPEED_CONTROLS,
        MenuText::ROTATE_CONTROLS,
        MenuText::ROTSPEED_CONTROLS
    };

    float controlY = controlsStartY;
    for (MenuText id : controlIds) {
        engine.updateTextPosition(menuTextIds[id], glm::vec2(10.0f, controlY));
        controlY -= 20.0f;
    }
}
void ChessGame::updateTextCamera() {
    Camera* activeCamera = engine.getActiveCamera();
    std::string camText = "Selected camera: " + activeCamera->getName();
    engine.updateText(menuTextIds[MenuText::CAMERA_INFO], camText);

    bool isFreeCam = (activeCamera->getName() == "FreeCamera");

    std::vector<std::pair<MenuText, std::string>> freeCamTexts = {
        {MenuText::FREECAM_HEADER, "------------ Free Camera ------------"},
        {MenuText::MOVE_CONTROLS, "[W/A/S/D]: Move"},
        {MenuText::UPDOWN_CONTROLS, "[Q/E]: Move Up/Down"},
        {MenuText::SPEED_CONTROLS, "[F/G]: Increase/Decrease movement speed"},
        {MenuText::ROTATE_CONTROLS, "Arrow Keys: Rotate Camera"},
        {MenuText::ROTSPEED_CONTROLS, "[R/T]: Increase/Decrease rotation speed"}
    };

    for (const auto& [textId, text] : freeCamTexts) {
        engine.updateText(menuTextIds[textId], isFreeCam ? text : "");
    }

    if (isFreeCam) {
        updateTextMovSpeed();
        updateTextRotSpeed();
    } else {
        engine.updateText(menuTextIds[MenuText::MOVSPEED_INFO], "");
        engine.updateText(menuTextIds[MenuText::ROTSPEED_INFO], "");
    }
}

void ChessGame::updateTextMovSpeed() {
    float movementSpeed = freeCamera->getMoveSpeed();
    std::string movText = "Movement Speed: " + std::to_string(static_cast<int>(movementSpeed));
    engine.updateText(menuTextIds[MenuText::MOVSPEED_INFO], movText);
}

void ChessGame::updateTextRotSpeed() {
    float rotationSpeed = freeCamera->getSensitivity();
    std::string rotText = "Rotation Speed: " + std::to_string(static_cast<int>(rotationSpeed));
    engine.updateText(menuTextIds[MenuText::ROTSPEED_INFO], rotText);
}

void ChessGame::updateTextFPS() {
    float currentFPS = engine.getFPS();
    std::string fpsText = "FPS: " + std::to_string(static_cast<int>(currentFPS));
    engine.updateText(menuTextIds[MenuText::FPS], fpsText);
}

void ChessGame::onRenderFrame() {
    updateTextFPS();
}


void ChessGame::setupCameras() {
    auto mainCamera = std::make_unique<PerspectiveCamera>(45.0f, width / height, 0.1f, 10000.0f);
    Camera* camPtr = dynamic_cast<Camera*>(engine.addNode(std::move(mainCamera)));
    freeCamera = std::make_unique<FreeCamera>(
        glm::vec3(-50.0f, 50.0f, 0.0f),
        glm::vec3(0.0f, 0.0f, 1.0f),
        glm::vec3(0.0f, 1.0f, 0.0f),
        glm::vec3(-65.0f, 10.0f, -50.0f),
        glm::vec3(60.0f, 125.0f, 50.0f),
        0.0f,
        0.0f,
        5.0f,
        1.0f
    );
    camPtr->setName("FreeCamera");
    freeCamera->setCamera(camPtr);

    float fov = 45.0f;
    float aspectRatio = width / height;
    float nearPlane = 0.1f;
    float farPlane = 10000.0f;

    auto blackPlayerCam = std::make_unique<PerspectiveCamera>(
        glm::radians(fov),
        aspectRatio,
        nearPlane,
        farPlane
    );

    glm::mat4 black_transform = glm::mat4(1.0f);
    black_transform = glm::translate(black_transform, glm::vec3(0.0f, 78.0f, 20.0f));
    black_transform = glm::rotate(black_transform, glm::radians(60.0f), glm::vec3(-1.0f, 0.0f, 0.0f));
    blackPlayerCam->setLocalMatrix(black_transform);
    blackPlayerCam->setName("BlackPlayerCamera");
    engine.addNode(std::move(blackPlayerCam));

    auto whitePlayerCam = std::make_unique<PerspectiveCamera>(
        glm::radians(fov),
        aspectRatio,
        nearPlane,
        farPlane
    );

    glm::mat4 white_transform_mat = glm::mat4(1.0f);
    white_transform_mat = glm::scale(white_transform_mat, glm::vec3(-1.0f, 1.0f, -1.0f));
    white_transform_mat = glm::translate(white_transform_mat, glm::vec3(0.0f, 78.0f, 20.0f));
    white_transform_mat = glm::rotate(white_transform_mat, glm::radians(60.0f), glm::vec3(-1.0f, 0.0f, 0.0f));
    whitePlayerCam->setLocalMatrix(white_transform_mat);
    whitePlayerCam->setName("WhitePlayerCamera");
    engine.addNode(std::move(whitePlayerCam));
}

void ChessGame::setupCallbacks() {
   engine.setKeyCallback([this](Engine::KeyCode code, char rawChar) {
      onKeyPressed(code, rawChar);
   });

   engine.setMouseCallback([this](Node* selection, Engine::MouseButton button, bool pressed) {
      onMousePressed(selection, button, pressed);
   });

   engine.setResizeCallback([this](int width, int height) {
      this->width = static_cast<float>(width);
      this->height = static_cast<float>(height);

      float aspectRatio = static_cast<float>(width) / static_cast<float>(height);

      auto cameras = engine.getCameras();
      for (auto cam : cameras) {
         if (auto perspCam = dynamic_cast<PerspectiveCamera*>(cam)) {
            perspCam->setAspectRatio(aspectRatio);
         }
      }
      updateMenuPositions(width, height);
   });
   engine.setDisplayCallback([this]() {
      onRenderFrame();
   });
}

void ChessGame::saveMove(Node* piece, Node* source, Node* destination) {
   if (!piece || !source || !destination) return;
   auto memento = std::make_unique<MoveMemento>(piece, source, destination);
   undoRedoManager.saveMove(std::move(memento));
}

void ChessGame::undoMove() {
   auto memento = undoRedoManager.undo();
   if (memento) {
      performUndo(*memento);
   }
}

void ChessGame::redoMove() {
   auto memento = undoRedoManager.redo();
   if (memento) {
      performRedo(*memento);
   }
}

void ChessGame::performUndo(const MoveMemento& memento) {
   Node* piece = memento.getPiece();
   Node* source = memento.getSource();
   Node* destination = memento.getDestination();

   if (!piece || !source || !destination) return;
   std::unique_ptr<Node> removedPiece = destination->removeChild(piece);
   if (removedPiece) {
      source->addChild(std::move(removedPiece));
   }
}

void ChessGame::performRedo(const MoveMemento& memento) {
   Node* piece = memento.getPiece();
   Node* source = memento.getSource();
   Node* destination = memento.getDestination();

   if (!piece || !source || !destination) return;
   std::unique_ptr<Node> removedPiece = source->removeChild(piece);
   if (removedPiece) {
      destination->addChild(std::move(removedPiece));
   }
}

void ChessGame::updateSelectionLight() {
   if (selectedPiece) {
      if (selectionLight) {
         selectionLight->setEnabled(true);
         Node* currentParent = selectionLight->getParent();
         if (currentParent && currentParent != selectedPiece) {
            std::unique_ptr<Node> movedLight = currentParent->removeChild(selectionLight);
            if (movedLight) {
               selectedPiece->addChild(std::move(movedLight));
            }
         }
      }
   } else {
      if (selectionLight) {
         selectionLight->setEnabled(false);
      }
   }
}

void ChessGame::onMousePressed(Node* selection, Engine::MouseButton mouseButton, bool pressed) {
   if (!selection || !pressed) return;

   if (selection->getName().substr(0, 11) == "chess_piece") {
      selectedPiece = selection;
      updateSelectionLight();
      return;
   }

   if (selection->getName().substr(0, 4) == "Tile") {
      if (selectedPiece && selection->getChildren().empty()) {
         Node* sourceParent = selectedPiece->getParent();
         Node* destinationParent = selection;

         if (sourceParent && destinationParent && sourceParent != destinationParent) {
            saveMove(selectedPiece, sourceParent, destinationParent);

            std::unique_ptr<Node> movedPiece = sourceParent->removeChild(selectedPiece);
            if (movedPiece) {
               destinationParent->addChild(std::move(movedPiece));
               engine.printSceneGraph();
            }
         }
      }
      updateSelectionLight();
      return;
   }

   if (selectedPiece) {
      selectedPiece = nullptr;
      updateSelectionLight();
   }
}

void ChessGame::onKeyPressed(Engine::KeyCode code, char rawChar) {
   if (rawChar != '\0') {
      switch (rawChar) {
      case 'w': case 'W':
         freeCamera->moveForward(1.0f);
         break;
      case 'a': case 'A':
         freeCamera->moveLeft(1.0f);
         break;
      case 's': case 'S':
         freeCamera->moveBackward(1.0f);
         break;
      case 'd': case 'D':
         freeCamera->moveRight(1.0f);
         break;
      case 'q': case 'Q':
         freeCamera->moveDown(1.0f);
         break;
      case 'e': case 'E':
         freeCamera->moveUp(1.0f);
         break;
      case 'f': case 'F':
         freeCamera->updateMovementSpeed(1.0f);
         updateTextCamera();
         break;
      case 'g': case 'G':
         freeCamera->updateMovementSpeed(-1.0f);
         updateTextCamera();
         break;
      case 'r': case 'R':
         freeCamera->updateRotationSpeed(1.0f);
         updateTextRotSpeed();
         break;
      case 't': case 'T':
         freeCamera->updateRotationSpeed(-1.0f);
         updateTextRotSpeed();
         break;
      case 'c': case 'C':
         engine.setNextCamera();
         updateTextCamera();
         break;
      case 'z': case 'Z':
         undoMove();
         break;
      case 'y': case 'Y':
         redoMove();
         break;
      }
      freeCamera->printInfo();
   }
   else {
      switch (code) {
      case Engine::KeyCode::ArrowUp:
         freeCamera->rotatePitch(1.0f);
         break;
      case Engine::KeyCode::ArrowDown:
         freeCamera->rotatePitch(-1.0f);
         break;
      case Engine::KeyCode::ArrowLeft:
         freeCamera->rotateYaw(-1.0f);
         break;
      case Engine::KeyCode::ArrowRight:
         freeCamera->rotateYaw(1.0f);
         break;
      }
   }
   freeCamera->printInfo();
}

void ChessGame::run() {
   engine.run();
}

void ChessGame::shutdown() {
   engine.shutdown();
}
