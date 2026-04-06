#include "importobj.h"

#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>

struct Vector3 {
    float x, y, z;
};

struct Vector2 {
    float u, v;
};

struct Face {
    int v;
    int vt;
    int vn;
};

static Face parseFace(const std::string& part) {
    Face idx{0, 0, 0};

    std::stringstream ss(part);
    std::string token;

    // vertex index
    if (std::getline(ss, token, '/')) {
        if (!token.empty()) idx.v = std::stoi(token);
    }

    // texture coordinates (uv) index
    if (std::getline(ss, token, '/')) {
        if (!token.empty()) idx.vt = std::stoi(token);
    }

    // normal index
    if (std::getline(ss, token, '/')) {
        if (!token.empty()) idx.vn = std::stoi(token);
    }

    return idx;
}

bool loadFile(const std::string& filename, std::vector<float>& vertices)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Failed to open OBJ file: " << filename << std::endl;
        return false;
    }

    std::vector<Vector3> positions;
    std::vector<Vector3> normals;
    std::vector<Vector2> texturecoords;
    std::string line;

    vertices.clear();

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;

        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v") {
            Vector3 p;
            iss >> p.x >> p.y >> p.z;
            positions.push_back(p);
        }
        else if (prefix == "vt") {
            Vector2 uv;
            iss >> uv.u >> uv.v;
            texturecoords.push_back(uv);
        }
        else if (prefix == "vn") {
            Vector3 n;
            iss >> n.x >> n.y >> n.z;
            normals.push_back(n);
        }
        else if (prefix == "f") {
            std::vector<Face> faceIndices;
            std::string part;

            while (iss >> part) {
                faceIndices.push_back(parseFace(part));
            }

            // triangulate polygon faces using fan triangulation for models that might have quads
            // for the cube its not needed but good for other models
            for (size_t i = 1; i + 1 < faceIndices.size(); i++) {
                Face f1 = faceIndices[0];
                Face f2 = faceIndices[i];
                Face f3 = faceIndices[i + 1];

                Vector3 p1 = positions[f1.v - 1];
                Vector3 p2 = positions[f2.v - 1];
                Vector3 p3 = positions[f3.v - 1];

                Vector3 n1 = normals[f1.vn - 1];
                Vector3 n2 = normals[f2.vn - 1];
                Vector3 n3 = normals[f3.vn - 1];

                Vector2 uv1 = texturecoords[f1.vt - 1];
                Vector2 uv2 = texturecoords[f2.vt - 1];
                Vector2 uv3 = texturecoords[f3.vt - 1];

                // vertex 1
                vertices.push_back(p1.x);
                vertices.push_back(p1.y);
                vertices.push_back(p1.z);
                vertices.push_back(n1.x);
                vertices.push_back(n1.y);
                vertices.push_back(n1.z);
                vertices.push_back(uv1.u);
                vertices.push_back(uv1.v);

                // vertex 2
                vertices.push_back(p2.x);
                vertices.push_back(p2.y);
                vertices.push_back(p2.z);
                vertices.push_back(n2.x);
                vertices.push_back(n2.y);
                vertices.push_back(n2.z);
                vertices.push_back(uv2.u);
                vertices.push_back(uv2.v);

                // vertex 3
                vertices.push_back(p3.x);
                vertices.push_back(p3.y);
                vertices.push_back(p3.z);
                vertices.push_back(n3.x);
                vertices.push_back(n3.y);
                vertices.push_back(n3.z);
                vertices.push_back(uv3.u);
                vertices.push_back(uv3.v);
            }
        }
    }
    return true;
}