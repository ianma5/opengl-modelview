#include "importobj.h"

#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iostream>

struct Vector3 {
    float x, y, z;

    Vector3 operator-(const Vector3& other) const {
        return {x - other.x, y - other.y, z - other.z};
    }

    Vector3 operator+(const Vector3& other) const {
        return {x + other.x, y + other.y, z + other.z};
    }

    Vector3& operator+=(const Vector3& other) {
        x += other.x;
        y += other.y;
        z += other.z;
        return *this;
    }
};

struct Face {
    int i1, i2, i3;
};

enum ShadingMode {
    FLAT,
    GOURAUD
};

Vector3 cross(const Vector3& a, const Vector3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

Vector3 normalize(const Vector3& v) {
    float length = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);

    if (length == 0.0f) {
        return {0.0f, 0.0f, 0.0f};
    }

    return {
        v.x / length,
        v.y / length,
        v.z / length
    };
}

static int parseF(const std::string& part) {
    size_t slashPos = part.find('/');
    if (slashPos == std::string::npos) {
        return std::stoi(part);
    }
    return std::stoi(part.substr(0, slashPos));
}

bool loadFile(const std::string& filename, std::vector<float>& vertices)
{
    ShadingMode mode = GOURAUD;
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cout << "Failed to open OBJ file: " << filename << std::endl;
        return false;
    }

    std::vector<Vector3> positions; // store the vertex positions
    std::vector<Face> faces; // store 3 indices for each face (which in position make up the triangle)
    std::string line;

    // Read positions and triangulated faces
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
        else if (prefix == "f") {
            std::vector<int> faceIndices;
            std::string part;

            while (iss >> part) {
                faceIndices.push_back(parseF(part));
            }

            for (size_t i = 1; i + 1 < faceIndices.size(); i++) {
                faces.push_back({faceIndices[0], faceIndices[i], faceIndices[i + 1]});
            }
        }
    }

    vertices.clear();

    if (mode == FLAT) {
        for (const Face& face : faces) {
            Vector3 p1 = positions[face.i1 - 1];
            Vector3 p2 = positions[face.i2 - 1];
            Vector3 p3 = positions[face.i3 - 1];

            Vector3 e1 = p2 - p1;
            Vector3 e2 = p3 - p1;
            Vector3 faceNormal = normalize(cross(e1, e2));

            vertices.push_back(p1.x);
            vertices.push_back(p1.y);
            vertices.push_back(p1.z);
            vertices.push_back(faceNormal.x);
            vertices.push_back(faceNormal.y);
            vertices.push_back(faceNormal.z);

            vertices.push_back(p2.x);
            vertices.push_back(p2.y);
            vertices.push_back(p2.z);
            vertices.push_back(faceNormal.x);
            vertices.push_back(faceNormal.y);
            vertices.push_back(faceNormal.z);

            vertices.push_back(p3.x);
            vertices.push_back(p3.y);
            vertices.push_back(p3.z);
            vertices.push_back(faceNormal.x);
            vertices.push_back(faceNormal.y);
            vertices.push_back(faceNormal.z);
        }
    }
    else if (mode == GOURAUD) {
        // loop through each triangle to compute the face normal. add that to each of the 3 vertices.
        // normalize all the face normals
        // get the finalized face normals and send them to the array for gouraud shading
        std::vector<Vector3> vertexNormals(positions.size(), {0.0f, 0.0f, 0.0f});

        for (const Face& face : faces) {
            Vector3 p1 = positions[face.i1 - 1];
            Vector3 p2 = positions[face.i2 - 1];
            Vector3 p3 = positions[face.i3 - 1];

            Vector3 e1 = p2 - p1;
            Vector3 e2 = p3 - p1;
            Vector3 faceNormal = normalize(cross(e1, e2));

            vertexNormals[face.i1 - 1] += faceNormal;
            vertexNormals[face.i2 - 1] += faceNormal;
            vertexNormals[face.i3 - 1] += faceNormal;
        }

        for (size_t i = 0; i < vertexNormals.size(); i++) {
            vertexNormals[i] = normalize(vertexNormals[i]);
        }

        // Build final buffer
        for (const Face& face : faces) {
            Vector3 p1 = positions[face.i1 - 1];
            Vector3 p2 = positions[face.i2 - 1];
            Vector3 p3 = positions[face.i3 - 1];

            Vector3 n1 = vertexNormals[face.i1 - 1];
            Vector3 n2 = vertexNormals[face.i2 - 1];
            Vector3 n3 = vertexNormals[face.i3 - 1];

            vertices.push_back(p1.x);
            vertices.push_back(p1.y);
            vertices.push_back(p1.z);
            vertices.push_back(n1.x);
            vertices.push_back(n1.y);
            vertices.push_back(n1.z);

            vertices.push_back(p2.x);
            vertices.push_back(p2.y);
            vertices.push_back(p2.z);
            vertices.push_back(n2.x);
            vertices.push_back(n2.y);
            vertices.push_back(n2.z);

            vertices.push_back(p3.x);
            vertices.push_back(p3.y);
            vertices.push_back(p3.z);
            vertices.push_back(n3.x);
            vertices.push_back(n3.y);
            vertices.push_back(n3.z);
        }
    }

    return true;
}