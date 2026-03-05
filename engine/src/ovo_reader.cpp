#include <string>
#include <GL/freeglut.h>
#include <iostream>
#include <memory>

#include "ovo_reader.h"
#include "mesh.h"
#include "light.h"
#include "material.h"
#include "vertex.h"
#include "texture.h"
#include "ov_light.h"
#include "ov_object.h"
#include <glm/gtc/packing.hpp>
#include <glm/gtx/string_cast.hpp>
#include "shadow.h"
#include "light_directional.h"
#include "light_omnidirectional.h"
#include "light_spot.h"
#pragma warning(disable : 4996)

///////////
// Helper functions per gestione path
///////////

std::string OvoReader::getSeparator() {
#ifdef _WIN32
	return "\\";
#else
	return "/";
#endif
}

std::string OvoReader::getTexturesPath() {
#ifdef _WIN32
	return "textures\\";
#else
	return "textures/";
#endif
}

OvoReader::OvoReader()
{
	auto defaultMaterial = std::make_shared<Material>();
	materials.insert({ "default", defaultMaterial });
}

OvoReader::~OvoReader() {
	materials.clear();
	tempVertices.clear();
}

std::string _path;
std::unique_ptr<Node> OvoReader::readFile(const char* path) {
	FILE* dat = fopen(path, "rb");
	if (dat == nullptr) {
		std::cout << "ERROR: unable to open file '" << path << "'" << std::endl;
		return nullptr;
	}

	_path = path;

	std::unique_ptr<Node> root = recursiveLoad(dat);
	fclose(dat);

	return root;
}

std::unique_ptr<Node> OvoReader::recursiveLoad(FILE* dat) {
	unsigned int chunkId, chunkSize, position = 0;

	fread(&chunkId, sizeof(unsigned int), 1, dat);
	fread(&chunkSize, sizeof(unsigned int), 1, dat);

	char* data = new char[chunkSize];
	if (fread(data, sizeof(char), chunkSize, dat) != chunkSize) {
		std::cout << "ERROR: unable to read from file" << std::endl;
		fclose(dat);
		delete[] data;
	}

	if ((OvObject::Type)chunkId == OvObject::Type::O_OBJECT) {
		unsigned int versionId;
		memcpy(&versionId, data + position, sizeof(unsigned int));
		position += sizeof(unsigned int);

		return recursiveLoad(dat);
	}

	if ((OvObject::Type)chunkId == OvObject::Type::O_MATERIAL) {
		char materialName[FILENAME_MAX];
		strcpy(materialName, data + position);
		position += (unsigned int)strlen(materialName) + 1;
		std::string materialName_str(materialName);

		std::cout << "=== Trying to load material: " << materialName_str << std::endl;

		// Colori materiale
		glm::vec3 emission, albedo;
		memcpy(&emission, data + position, sizeof(glm::vec3));
		position += sizeof(glm::vec3);

		memcpy(&albedo, data + position, sizeof(glm::vec3));
		position += sizeof(glm::vec3);

		float roughness;
		memcpy(&roughness, data + position, sizeof(float));
		position += sizeof(float);

		// Valori saltati
		position += sizeof(float); // Metalness
		float alpha;
		memcpy(&alpha, data + position, sizeof(float));
		position += sizeof(float);

		// Nome file texture
		char textureName[FILENAME_MAX];
		strcpy(textureName, data + position);
		position += (unsigned int)strlen(textureName) + 1;
		std::string textureName_str = std::string(textureName);
		std::cout << "== Trying to load texture: " << textureName_str << " ==" << std::endl;

		std::shared_ptr<Material> material = std::make_shared<Material>(materialName_str,
			glm::vec4(emission, 1.0f),
			glm::vec4(albedo * 0.2f, 1.0f),
			glm::vec4(albedo * 0.6f, alpha),
			glm::vec4(albedo * 0.4f, 1.0f),
			(1 - sqrt(roughness)) * 128);

		materials.insert({ material->getName(), material });
		std::shared_ptr<Texture> texture = std::make_shared<Texture>(textureName_str);
		material->setTexture(texture);

		if (textureName_str != "[none]") {
			// Costruzione path completo texture
			std::string texturePath = getTexturesPath() + textureName_str;
			std::cout << "Complete texture path: " << texturePath << std::endl;

			texture->load(texturePath);

			// Verifica esistenza file texture
			FILE* textureFile = fopen(texturePath.c_str(), "rb");
			if (textureFile == nullptr) {
				std::cout << "Texture not found at path: " << texturePath << std::endl;
			}
			else {
				std::cout << "Texture successfully loaded: " << texturePath << std::endl;
				fclose(textureFile);
			}
		}
		else {
			std::cout << "== No texture associated to the material == " << std::endl;
		}

		std::cout << "Material details: " << std::endl;
		std::cout << "Emission: (" << emission.r << ", " << emission.g << ", " << emission.b << ")" << std::endl;
		std::cout << "Albedo: (" << albedo.r << ", " << albedo.g << ", " << albedo.b << ")" << std::endl;
		std::cout << "Roughness: " << roughness << std::endl;
		std::cout << "=========================" << std::endl;
		return recursiveLoad(dat);
	}

	// Nome nodo corrente
	char nodeName[FILENAME_MAX] = "";
	std::cout << "=== Loading node: " << nodeName << " ===" << std::endl;
	strcpy(nodeName, data + position);
	position += (unsigned int)strlen(nodeName) + 1;
	std::string nodeName_str(nodeName);

	// Matrice nodo
	glm::mat4 matrix;
	memcpy(&matrix, data + position, sizeof(glm::mat4));
	position += sizeof(glm::mat4);
	std::cout << "Node local matrix: " << std::endl << glm::to_string(matrix) << std::endl;

	// Numero figli
	int nrOfChildren = 0;
	memcpy(&nrOfChildren, data + position, sizeof(unsigned int));
	position += sizeof(unsigned int);
	std::cout << "Number of children: " << nrOfChildren << std::endl;

	// Parse chunk in base al tipo
	switch ((OvObject::Type)chunkId) {
	case OvObject::Type::O_NODE: {
		std::cout << "Node type: Helper node" << std::endl;
		std::unique_ptr<Node> thisNode = std::make_unique<Node>(nodeName_str);
		thisNode->setLocalMatrix(matrix);

		if (nrOfChildren)
			while (thisNode->getNumberOfChildren() < nrOfChildren) {
				thisNode->addChild(recursiveLoad(dat));
			}

		return thisNode;
	}

	case OvObject::Type::O_MESH: {
		// Target node opzionale
		char targetName[FILENAME_MAX];
		strcpy(targetName, data + position);
		position += (unsigned int)strlen(targetName) + 1;

		std::cout << "Node type: Mesh" << std::endl;
		std::cout << "Mesh Name: " << nodeName_str << std::endl;
		std::cout << "Target (optional): " << targetName << std::endl;

		// Sottotipo mesh
		position += sizeof(unsigned char);

		// Nome materiale
		char materialName[FILENAME_MAX];
		strcpy(materialName, data + position);
		position += (unsigned int)strlen(materialName) + 1;
		std::string materialName_str(materialName);

		std::cout << "Material associated: " << materialName_str << std::endl;

		std::unique_ptr<Mesh> thisMesh;
		if (materialName_str != "[none]") {
			std::shared_ptr<Material> materialAssociated = materials.find(materialName_str)->second;
			thisMesh = std::make_unique<Mesh>(nodeName_str, materialAssociated);
		}
		else {
			thisMesh = std::make_unique<Mesh>(nodeName_str, materials.find("default")->second);
		}
		thisMesh->setLocalMatrix(matrix);

		float radius;
		memcpy(&radius, data + position, sizeof(float));
		position += sizeof(float);

		// Mesh bounding box minimum corner:
		glm::vec3 bBoxMin;
		memcpy(&bBoxMin, data + position, sizeof(glm::vec3));
		position += sizeof(glm::vec3);

		// Mesh bounding box maximum corner:
		glm::vec3 bBoxMax;
		memcpy(&bBoxMax, data + position, sizeof(glm::vec3));
		position += sizeof(glm::vec3);

		// Calculate and display box dimensions
		glm::vec3 dimensions = bBoxMax - bBoxMin;

		std::cout << "Mesh: " << nodeName_str << std::endl;
		std::cout << "  Bounding Box Dimensions:" << std::endl;
		std::cout << "    Width:  " << dimensions.x << std::endl;
		std::cout << "    Height: " << dimensions.y << std::endl;
		std::cout << "    Depth:  " << dimensions.z << std::endl;
		std::cout << "  Bounding Box Center:" << std::endl;
		glm::vec3 center = (bBoxMax + bBoxMin) * 0.5f;
		std::cout << "    X: " << center.x << std::endl;
		std::cout << "    Y: " << center.y << std::endl;
		std::cout << "    Z: " << center.z << std::endl;
		std::cout << "  Bounding Sphere Radius: " << radius << std::endl;
		std::cout << "----------------------------------------" << std::endl;

		// Optional physics properties:
		unsigned char hasPhysics;
		memcpy(&hasPhysics, data + position, sizeof(unsigned char));
		position += sizeof(unsigned char);
		if (hasPhysics)
		{
			/**
			 * Mesh physics properties.
			 */
			struct PhysProps
			{
				// Pay attention to 16 byte alignement (use padding):
				unsigned char type;
				unsigned char contCollisionDetection;
				unsigned char collideWithRBodies;
				unsigned char hullType;

				// Vector data:
				glm::vec3 massCenter;

				// Mesh properties:
				float mass;
				float staticFriction;
				float dynamicFriction;
				float bounciness;
				float linearDamping;
				float angularDamping;
				unsigned int nrOfHulls;
				unsigned int _pad;

				// Pointers:
				void* physObj;
				void* hull;
			};

			PhysProps mp;
			memcpy(&mp, data + position, sizeof(PhysProps));
			position += sizeof(PhysProps);
			// Custom hull(s) used?
			if (mp.nrOfHulls)
			{
				for (unsigned int c = 0; c < mp.nrOfHulls; c++)
				{
					// Hull number of vertices:
					unsigned int nrOfVertices;
					memcpy(&nrOfVertices, data + position, sizeof(unsigned int));
					position += sizeof(unsigned int);
					// Hull number of faces:
					unsigned int nrOfFaces;
					memcpy(&nrOfFaces, data + position, sizeof(unsigned int));
					position += sizeof(unsigned int);
					// Hull centroid:
					position += sizeof(glm::vec3);
					// Iterate through hull vertices:
					for (unsigned int c = 0; c < nrOfVertices; c++)
					{
						position += sizeof(glm::vec3);
					}
					// Iterate through hull faces:
					for (unsigned int c = 0; c < nrOfFaces; c++)
					{
						position += sizeof(unsigned int) * 3;
					}
				}
			}
		}


		// Nr. of LODs:
		unsigned int LODs;
		memcpy(&LODs, data + position, sizeof(unsigned int));
		position += sizeof(unsigned int);

		std::cout << "\tLODs: " << LODs << std::endl;

		for (unsigned int l = 0; l < LODs; l++)
		{

			// Nr. of vertices:
			unsigned int vertices, faces;

			memcpy(&vertices, data + position, sizeof(unsigned int));
			position += sizeof(unsigned int);

			std::cout << "\tNr. of vertices: " << vertices << std::endl;


			// ...and faces:
			memcpy(&faces, data + position, sizeof(unsigned int));
			position += sizeof(unsigned int);

			std::cout << "\tNr. of faces: " << faces << std::endl;

			// Interleaved and compressed vertex/normal/UV/tangent data:
			for (unsigned int c = 0; c < vertices; c++)
			{
				// Vertex coords:
				glm::vec3 vertex;
				memcpy(&vertex, data + position, sizeof(glm::vec3));
				position += sizeof(glm::vec3);

				// Vertex normal:
				unsigned int normalData;
				memcpy(&normalData, data + position, sizeof(unsigned int));
				position += sizeof(unsigned int);

				// Texture coordinates:
				unsigned int textureData;
				memcpy(&textureData, data + position, sizeof(unsigned int));
				position += sizeof(unsigned int);

				// Tangent vector:
				unsigned int tangentData;
				memcpy(&tangentData, data + position, sizeof(unsigned int));
				position += sizeof(unsigned int);



				glm::vec4 normal = glm::unpackSnorm3x10_1x2(normalData);
				Vertex* newVertex = new Vertex(vertex, glm::vec3(normal.x, normal.y, normal.z));
				glm::vec2 uv = glm::unpackHalf2x16(textureData);
				newVertex->setTextureCoordinates(glm::vec2(uv));
				tempVertices.push_back(newVertex);
			}

			// Faces:
			for (unsigned int c = 0; c < faces; c++)
			{
				// Face indexes:
				unsigned int face[3];
				memcpy(face, data + position, sizeof(unsigned int) * 3);
				position += sizeof(unsigned int) * 3;


				for (int i = 0; i < 3; i++)
				{
					thisMesh->addVertex(tempVertices.at(face[i]), l);
				}
			}

			//if the first 4 char are Tree cast a shadow or "streetlamp_body"
			if (thisMesh->getName().substr(0, 4) == "Tree") {
				std::cout << "Shadow of tree" << std::endl;
				thisMesh->addChild(std::make_unique<Shadow>(thisMesh.get()));
			}

			tempVertices.clear();
		}

		// Go recursive when child nodes are avaialble:
		if (nrOfChildren) {
			while (thisMesh->getNumberOfChildren() < nrOfChildren)
			{
				thisMesh->addChild(recursiveLoad(dat));
			}
		}

		// Done:
		return thisMesh;
	}

	case OvObject::Type::O_LIGHT:
	{
		// Optional target node name, or [none] if not used:
		char targetName[FILENAME_MAX];
		strcpy(targetName, data + position);
		position += (unsigned int)strlen(targetName) + 1;

		// Light subtype (see OvLight SUBTYPE enum):
		unsigned char subtype;
		memcpy(&subtype, data + position, sizeof(unsigned char));
		char subtypeName[FILENAME_MAX];
		switch ((OvLight::Subtype)subtype)
		{
		case OvLight::Subtype::DIRECTIONAL: strcpy(subtypeName, "directional"); break;
		case OvLight::Subtype::OMNI: strcpy(subtypeName, "omni"); break;
		case OvLight::Subtype::SPOT: strcpy(subtypeName, "spot"); break;
		default: strcpy(subtypeName, "UNDEFINED");
		}
		position += sizeof(unsigned char);

		// Light color:
		glm::vec3 color;
		memcpy(&color, data + position, sizeof(glm::vec3));
		position += sizeof(glm::vec3);

		// Influence radius:
		float radius;
		memcpy(&radius, data + position, sizeof(float));
		position += sizeof(float);

		// Direction:
		glm::vec3 direction;
		memcpy(&direction, data + position, sizeof(glm::vec3));
		position += sizeof(glm::vec3);

		// Cutoff:
		float cutoff;
		memcpy(&cutoff, data + position, sizeof(float));
		position += sizeof(float);

		// Exponent:
		float spotExponent;
		memcpy(&spotExponent, data + position, sizeof(float));
		position += sizeof(float);

		// Cast shadow flag:
		unsigned char castShadows;
		memcpy(&castShadows, data + position, sizeof(unsigned char));
		position += sizeof(unsigned char);

		// Volumetric lighting flag:
		unsigned char isVolumetric;
		memcpy(&isVolumetric, data + position, sizeof(unsigned char));
		position += sizeof(unsigned char);

		std::unique_ptr<Light> thisLight;
		int nextLightPointer = Light::getNextLightNumber();
		switch ((OvLight::Subtype)subtype)
		{
		case OvLight::Subtype::DIRECTIONAL:
		{
			thisLight = std::make_unique<DirectionalLight>(
				nodeName_str,
				nextLightPointer,
				glm::vec4(glm::vec3(color.x), 1.0f),
				glm::vec4(glm::vec3(color.y), 1.0f),
				glm::vec4(glm::vec3(color.z), 1.0f)
			);
		} break;
		case OvLight::Subtype::OMNI:
		{
			thisLight = std::make_unique<OmnidirectionalLight>(
				nodeName_str,
				nextLightPointer,
				glm::vec4(glm::vec3(color.x), 1.0f),
				glm::vec4(glm::vec3(color.y), 1.0f),
				glm::vec4(glm::vec3(color.z), 1.0f)
			);
		} break;
		case OvLight::Subtype::SPOT:
		{
			thisLight = std::make_unique<SpotLight>(
				nodeName_str,
				nextLightPointer,
				glm::vec4(glm::vec3(color.x), 1.0f),
				glm::vec4(glm::vec3(color.y), 1.0f),
				glm::vec4(glm::vec3(color.z), 1.0f),
				cutoff,
				direction
			);
		} break;
		default:
			thisLight = std::make_unique<Light>(
				nodeName_str,
				nextLightPointer,
				glm::vec4(glm::vec3(color.x), 1.0f),
				glm::vec4(glm::vec3(color.y), 1.0f),
				glm::vec4(glm::vec3(color.z), 1.0f)
			);
		}

		thisLight->setLocalMatrix(matrix);

		// Go recursive when child nodes are avaialble:
		if (nrOfChildren)
			while (thisLight->getNumberOfChildren() < nrOfChildren)
			{
				thisLight->addChild(recursiveLoad(dat));
			}
		// Done:
		return thisLight;
	}
	}
	delete[] data;
	return nullptr;
}