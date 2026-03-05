#include "engine.h"
#include <GL/freeglut.h>
#include <FreeImage.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp>
#include <iostream>
#include "camera.h"
#include "node.h"
#include "ovo_reader.h"
#include "list.h"

class Engine::Impl {
public:
	bool initialized = false;
	int windowId = 0;
	std::unique_ptr<Node> sceneRoot;
	std::vector<Camera*> cameras;
	int activeCameraIndex = 0;
	struct {
		float r = 0.0f, g = 0.0f, b = 0.0f, a = 1.0f;
	} backgroundColor;
	glm::mat4 perspective{ 1.0f };
	glm::mat4 ortho{ 1.0f };
	MouseCallback mouseCallback = nullptr;
	KeyCallback keyCallback = nullptr;
	ResizeCallback resizeCallback = nullptr;
	IdleCallback idleCallback = nullptr;
	DisplayCallback displayCallback = nullptr;
	List renderList;
	OvoReader reader;
	bool pickingMode = false;
	double lastTime = 0.0;
	int frameCount = 0;
	float fps = 0.0f;

	struct TextInfo {
		int textId = 0;
		std::string text = "";
		glm::vec2 position = glm::vec2(1.0f);
		glm::vec3 color = glm::vec3(1.0f, 1.0f, 1.0f);
		float scale = 0;
	};

	int nextTextId = 1;
	std::vector<TextInfo> textsToRender;

	Node* ensureRoot() {
		if (!sceneRoot) {
			sceneRoot = std::make_unique<Node>("Root");
		}
		return sceneRoot.get();
	}

	Camera* getActiveCamera() {
		return cameras.at(activeCameraIndex);
	}

	void render() {
		glClearColor(backgroundColor.r, backgroundColor.g, backgroundColor.b, backgroundColor.a);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		if (!cameras.empty() && activeCameraIndex < static_cast<int>(cameras.size())) {
			Camera* cam = cameras[activeCameraIndex];
			glMatrixMode(GL_PROJECTION);
			glLoadMatrixf(glm::value_ptr(cam->getProjection()));
			glMatrixMode(GL_MODELVIEW);
			glLoadMatrixf(glm::value_ptr(cam->getInverseCameraMat()));
			renderList.render(cam->getInverseCameraMat(), pickingMode ? (void*)1 : nullptr);
		}
	}

	void renderTexts();
	void renderFrame();

	Node* getObjectById(int id) {
		return renderList.getObjectById(id);
	}
	Node* getObjectByName(const std::string& name) {
		return renderList.getObjectByName(name);
	}
	std::vector<Node*> getObjectsByNameContaining(const std::string& name) {
		return renderList.getObjectsByNameContaining(name);
	}
};

Node* Engine::getObjectById(int id) const {
	return pimpl->getObjectById(id);
}
Node* Engine::getObjectByName(const std::string& name) const {
	return pimpl->getObjectByName(name);
}
std::vector<Node*> Engine::getObjectsByNameContaining(const std::string& name)const {
	return pimpl->getObjectsByNameContaining(name);
}

void Engine::Impl::renderFrame() {
	render();
}

Camera* Engine::getActiveCamera() const {
	return pimpl->getActiveCamera();
}
int Engine::addText(const std::string& text,
	const glm::vec2& position,
	const glm::vec3& color,
	float scale)
{
	Engine::Impl::TextInfo info;
	info.textId = pimpl->nextTextId++;
	info.text = text;
	info.position = position;
	info.color = color;
	info.scale = scale;

	pimpl->textsToRender.push_back(std::move(info));

	return info.textId;
}

Engine& Engine::getInstance() {
	static Engine instance;
	return instance;
}

Engine::Engine() : pimpl(std::make_unique<Impl>()) {}
Engine::~Engine() = default;


bool Engine::initialize(const char* windowTitle, int windowWidth, int windowHeight) {
	if (!pimpl->initialized) {
		FreeImage_Initialise();
		int argc = 1;
		char* argv[] = { (char*)"Engine" };
		glutInit(&argc, argv);
		glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
		glutInitWindowSize(windowWidth, windowHeight);

		pimpl->windowId = glutCreateWindow(windowTitle);
		glutCloseFunc([]() {
			auto& engine = Engine::getInstance();
			engine.pimpl->initialized = false;
			});

		glEnable(GL_DEPTH_TEST);
		glClearDepth(1.0f);
		glDepthFunc(GL_LESS);

		glEnable(GL_CULL_FACE);
		glShadeModel(GL_SMOOTH);
		glEnable(GL_TEXTURE_2D);
		glEnable(GL_NORMALIZE);

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glutDisplayFunc([] {});



		pimpl->initialized = true;
		pimpl->lastTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0;
	}
	return pimpl->initialized;
}

void Engine::shutdown() {
	FreeImage_DeInitialise();
	if (pimpl->windowId != 0) {
		glutDestroyWindow(pimpl->windowId);
	}
	pimpl->initialized = false;
}

void Engine::run() {
	while (pimpl->initialized) {
		glutMainLoopEvent();
		update();
	}
}

bool Engine::removeNode(int nodeId) {
	Node* nodeToRemove = pimpl->getObjectById(nodeId);
	if (!nodeToRemove || nodeToRemove == pimpl->sceneRoot.get()) {
		return false;
	}

	Node* parent = nodeToRemove->getParent();
	if (!parent) {
		return false;
	}

	pimpl->renderList.removeEntry(nodeId);

	std::unique_ptr<Node> removedNode = parent->removeChild(nodeToRemove);
	if (!removedNode) {
		return false;
	}

	while (removedNode->getNumberOfChildren() > 0) {
		std::unique_ptr<Node> child = removedNode->removeChild(removedNode->getChildAt(0));
		if (child) {
			pimpl->sceneRoot->addChild(std::move(child));
		}
	}

	return true;
}
void Engine::update() {
	double currentTime = glutGet(GLUT_ELAPSED_TIME) / 1000.0;
	pimpl->frameCount++;

	if (currentTime - pimpl->lastTime >= 1.0) {
		pimpl->fps = static_cast<float>(
			pimpl->frameCount / (currentTime - pimpl->lastTime)
			);
		pimpl->frameCount = 0;
		pimpl->lastTime = currentTime;
	}
	if (pimpl->displayCallback) {
		pimpl->displayCallback();
	}

	pimpl->render();
	pimpl->renderTexts();
	glutSwapBuffers();
}
float Engine::getFPS() const {
	return pimpl->fps;
}

int Engine::setNextCamera() {
	if (pimpl->cameras.empty()) {
		std::cerr << "No cameras available to switch to.\n";
		return 0;
	}
	pimpl->activeCameraIndex = (pimpl->activeCameraIndex + 1) % pimpl->cameras.size();
	return pimpl->activeCameraIndex;
}

std::vector<Camera*> Engine::getCameras() {
	return pimpl->cameras;
}

void Engine::setDisplayCallback(DisplayCallback callback) {
	pimpl->displayCallback = callback;
}

void Engine::setMouseCallback(MouseCallback callback) {
	pimpl->mouseCallback = callback;
	glutMouseFunc([](int button, int state, int x, int y) {
		auto& engine = Engine::getInstance();
		if (engine.pimpl->mouseCallback && button == GLUT_LEFT_BUTTON) {
			Node* selectedNode = nullptr;
			bool pressed = (state == GLUT_DOWN);
			if (pressed) {
				glPushAttrib(GL_ALL_ATTRIB_BITS);
				engine.pimpl->pickingMode = true;
				glDisable(GL_LIGHTING);
				glDisable(GL_TEXTURE_2D);
				glDisable(GL_BLEND);
				glDisable(GL_FOG);
				glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
				glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
				engine.pimpl->render();
				unsigned char pixel[4] = "";
				int windowHeight = glutGet(GLUT_WINDOW_HEIGHT);
				glReadPixels(x, windowHeight - y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
				int id = (pixel[0] << 16) | (pixel[1] << 8) | pixel[2];
				selectedNode = engine.pimpl->renderList.getObjectById(id);
				engine.pimpl->pickingMode = false;
				glPopAttrib();
			}
			engine.pimpl->mouseCallback(selectedNode, MouseButton::Left, pressed);
			glutPostRedisplay();
		}
		});
}

void Engine::setIdleCallback(IdleCallback callback) {
	pimpl->idleCallback = callback;
	glutIdleFunc([] {
		auto& engine = Engine::getInstance();
		engine.pimpl->idleCallback();
		});
}


void Engine::setKeyCallback(KeyCallback callback) {
	pimpl->keyCallback = callback;
	glutKeyboardFunc([](unsigned char key, int, int) {
		auto& engine = Engine::getInstance();
		if (engine.pimpl->keyCallback) {
			KeyCode code = KeyCode::None;
			switch (key) {
			case 27:  code = KeyCode::Esc;   break;
			case 13:  code = KeyCode::Enter; break;
			case 32:  code = KeyCode::Space; break;
			}
			engine.pimpl->keyCallback(code, static_cast<char>(key));
		}
		});

	glutSpecialFunc([](int special, int, int) {
		auto& engine = Engine::getInstance();
		if (engine.pimpl->keyCallback) {
			KeyCode code = KeyCode::None;
			switch (special) {
			case GLUT_KEY_UP:    code = KeyCode::ArrowUp;    break;
			case GLUT_KEY_DOWN:  code = KeyCode::ArrowDown;  break;
			case GLUT_KEY_LEFT:  code = KeyCode::ArrowLeft;  break;
			case GLUT_KEY_RIGHT: code = KeyCode::ArrowRight; break;
			}
			engine.pimpl->keyCallback(code, '\0');
		}
		});
}


void Engine::setResizeCallback(ResizeCallback callback) {
	pimpl->resizeCallback = callback;
	glutReshapeFunc([](int width, int height) {
		auto& engine = Engine::getInstance();
		if (engine.pimpl->resizeCallback) {
			engine.pimpl->resizeCallback(width, height);
		}
		glViewport(0, 0, width, height);
		engine.pimpl->perspective = glm::perspective(glm::radians(45.0f),
			static_cast<float>(width) / static_cast<float>(height), 0.1f, 1000.0f);
		engine.pimpl->ortho = glm::ortho(0.0f, static_cast<float>(width),
			0.0f, static_cast<float>(height), -1.0f, 1.0f);
		for (auto& cam : engine.pimpl->cameras) {
			if (cam) {
				cam->setProjectionMatrix(engine.pimpl->perspective);
			}
		}
		});
}

void Engine::setBackgroundColor(const glm::vec3& color) {
	pimpl->backgroundColor.r = color.r;
	pimpl->backgroundColor.g = color.g;
	pimpl->backgroundColor.b = color.b;
}


void Engine::Impl::renderTexts() {
	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadMatrixf(glm::value_ptr(ortho));

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glDisable(GL_DEPTH_TEST);
	glDisable(GL_LIGHTING);

	for (auto& t : textsToRender) {
		glColor3f(t.color.r, t.color.g, t.color.b);
		glRasterPos2f(t.position.x, t.position.y);
		for (char c : t.text) {
			glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
		}
	}

	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);

	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
}

Node* Engine::loadScene(const std::string& filepath) {
	auto rootFromFile = pimpl->reader.readFile(filepath.c_str());
	if (rootFromFile) {
		pimpl->sceneRoot = std::move(rootFromFile);
		pimpl->renderList.addEntry(pimpl->sceneRoot.get());
		return pimpl->sceneRoot.get();
	}
}

Node* Engine::addNode(std::unique_ptr<Node> node) {
	if (!node) return nullptr;

	Node* parent = pimpl->ensureRoot();
	Node* raw = node.get();

	parent->addChild(std::move(node));

	pimpl->renderList.addEntry(raw);

	if (auto camPtr = dynamic_cast<Camera*>(raw)) {
		pimpl->cameras.push_back(camPtr);
	}

	return raw;
}

Node* Engine::addNode(std::unique_ptr<Node> node, int parentId) {
	if (!node) return nullptr;

	Node* parent = pimpl->ensureRoot()->findById(parentId);
	Node* raw = node.get();

	if (parent != nullptr) {
		parent->addChild(std::move(node));
	}
	else {
		pimpl->sceneRoot->addChild(std::move(node));
	}

	pimpl->renderList.addEntry(raw);

	if (auto camPtr = dynamic_cast<Camera*>(raw)) {
		pimpl->cameras.push_back(camPtr);
	}

	return raw;
}

Node* Engine::addNode(std::unique_ptr<Node> node, const std::string& parentName) {
	if (!node) return nullptr;

	auto foundNodes = pimpl->ensureRoot()->findByName(parentName);

	Node* parent = (!foundNodes.empty() ? foundNodes[0] : pimpl->sceneRoot.get());
	Node* raw = node.get();

	if (parent != nullptr) {
		parent->addChild(std::move(node));
	}
	else {
		pimpl->sceneRoot->addChild(std::move(node));
	}

	pimpl->renderList.addEntry(raw);

	if (auto camPtr = dynamic_cast<Camera*>(raw)) {
		pimpl->cameras.push_back(camPtr);
	}

	return raw;
}


void Engine::setActiveCamera(int index) {
	if (index >= 0 && index < static_cast<int>(pimpl->cameras.size())) {
		pimpl->activeCameraIndex = static_cast<size_t>(index);
	}
}

void printSceneGraphRecursive(Node* node, int depth) {
	if (!node) return;
	for (int i = 0; i < depth; ++i) {
		std::cout << "  ";
	}
	std::cout << "- Node: " << node->getName() << " (ID: " << node->getId() << ")\n";
	for (int i = 0; i < node->getNumberOfChildren(); ++i) {
		printSceneGraphRecursive(node->getChildAt(i), depth + 1);
	}
}

void Engine::updateText(int textId, const std::string& newText) {
	for (auto& textInfo : pimpl->textsToRender) {
		if (textInfo.textId == textId) {
			textInfo.text = newText;
			break;
		}
	}
}


void Engine::updateTextPosition(int textId, glm::vec2 newPos) {
	for (auto& textInfo : pimpl->textsToRender) {
		if (textInfo.textId == textId) {
			textInfo.position = newPos;
			break;
		}
	}
}

void Engine::printSceneGraph() {
	Node* root = pimpl->sceneRoot.get();
	if (!root) {
		std::cout << "Scene graph is empty.\n";
		return;
	}
	std::cout << "Scene Graph:\n";
	printSceneGraphRecursive(root, 0);
}

