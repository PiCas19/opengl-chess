#pragma once
#include <string>
#include <map>
#include <vector>
#include <memory>

class Node;
class Material;
class Vertex;
class Texture;

class OvoReader {
public:
   OvoReader();
   ~OvoReader();

   std::unique_ptr<Node> readFile(const char* path);

private:
   std::unique_ptr<Node> recursiveLoad(FILE* dat);

   std::map<std::string, std::shared_ptr<Material>> materials;
   std::vector<Vertex*> tempVertices;

   std::string getSeparator();
   std::string getTexturesPath();

   std::string _path;
};