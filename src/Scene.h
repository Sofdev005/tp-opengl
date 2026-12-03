// Scene composed from the authored GLB plus the procedural ocean shader.
#pragma once
#include "Mesh.h"
#include "Model.h"
#include "Shader.h"
#include "Primitives.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <fstream>
#include <iostream>
#include <vector>

class Scene {
public:
    Scene() : ocean(makeOcean()) {
        modelLoaded = island.charger("models/LightHouseIsland.glb");
        if (!modelLoaded) std::cerr << "Scene: models/LightHouseIsland.glb could not be loaded." << std::endl;
        std::ifstream saved("assets/lighthouse_beacon_v2.txt");
        if (saved) saved >> beaconOffset.x >> beaconOffset.y >> beaconOffset.z;
    }

    glm::vec3 beaconPosition() const {
        Model::Bounds lantern;
        if (!modelLoaded || !island.boundsForNode("Lantern_Room", lantern))
            return glm::vec3(-3.5f, 5.0f, -1.0f) + beaconOffset;
        const glm::vec3 localCenter = (lantern.minimum + lantern.maximum) * 0.5f;
        return glm::vec3(-3.5f, 0.0f, -1.0f) + localCenter * 0.5f + beaconOffset;
    }
    glm::vec3 beaconOffsetValue() const { return beaconOffset; }
    void moveBeacon(const glm::vec3& d) { beaconOffset += d; }
    bool saveBeaconPosition() const {
        std::ofstream f("assets/lighthouse_beacon_v2.txt", std::ios::trunc);
        if (!f) return false;
        f << beaconOffset.x << ' ' << beaconOffset.y << ' ' << beaconOffset.z << '\n';
        return f.good();
    }

    std::vector<glm::vec3> houseLightPositions() const {
        std::vector<glm::vec3> out;
        if (!modelLoaded) return out;
        for (const auto& b : island.houseBoundsList()) {
            glm::vec3 p = (b.minimum + b.maximum) * 0.5f;
            p.y = b.minimum.y + (b.maximum.y - b.minimum.y) * 0.62f;
            out.push_back(glm::vec3(-3.5f, 0.0f, -1.0f) + p * 0.5f);
        }
        return out;
    }
    std::vector<glm::vec3> sparkleOrigins() const {
        std::vector<glm::vec3> out;
        if (!modelLoaded) return out;
        for (const auto& b : island.houseBoundsList()) {
            const glm::vec3 center = (b.minimum + b.maximum) * 0.5f;
            glm::vec3 p(-3.5f + center.x * 0.5f,
                0.0f + b.maximum.y * 0.5f + 0.22f,
                -1.0f + center.z * 0.5f);
            out.push_back(p);
        }
        return out;
    }

    void dessiner(Shader& shader, float time) {
        shader.setFloat("time", time);
        glm::mat4 water(1.0f);
        float waterY = -2.25f;
        Model::Bounds terrain;
        if (modelLoaded && island.boundsForNode("Island_Terrain", terrain))
            waterY = terrain.minimum.y * 0.5f - 0.08f;
        water = glm::translate(water, glm::vec3(0.0f, waterY, 0.0f));
        water = glm::scale(water, glm::vec3(180.0f, 1.0f, 180.0f));
        setModel(shader, water);
        shader.setVec3("objectColor", glm::vec3(0.035f, 0.15f, 0.23f));
        shader.setVec3("objectSpecular", glm::vec3(0.85f, 0.95f, 1.0f));
        shader.setFloat("shininess", 110.0f);
        shader.setBool("objectEmissive", false);
        shader.setBool("waterSurface", true);
        const GLboolean cull = glIsEnabled(GL_CULL_FACE);
        glDisable(GL_CULL_FACE); ocean.dessiner();
        if (cull) glEnable(GL_CULL_FACE);
        shader.setBool("waterSurface", false);

        if (modelLoaded) {
            glm::mat4 model(1.0f);
            model = glm::translate(model, glm::vec3(-3.5f, 0.0f, -1.0f));
            model = glm::scale(model, glm::vec3(0.5f));
            setModel(shader, model);
            shader.setVec3("objectSpecular", glm::vec3(0.25f));
            shader.setFloat("shininess", 28.0f);
            shader.setBool("objectEmissive", false);
            island.dessiner(shader);
        }
    }
private:
    Mesh ocean;
    Model island;
    bool modelLoaded = false;
    glm::vec3 beaconOffset{0.0f};

    static Mesh makeOcean() {
        constexpr unsigned int cells = 192;
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        vertices.reserve((cells + 1) * (cells + 1));
        indices.reserve(cells * cells * 6);
        for (unsigned int z = 0; z <= cells; ++z) {
            for (unsigned int x = 0; x <= cells; ++x) {
                const float u = static_cast<float>(x) / cells;
                const float v = static_cast<float>(z) / cells;
                vertices.push_back({glm::vec3(u - 0.5f, 0.0f, v - 0.5f),
                    glm::vec3(0.0f, 1.0f, 0.0f), glm::vec2(u, v)});
            }
        }
        const unsigned int row = cells + 1;
        for (unsigned int z = 0; z < cells; ++z) {
            for (unsigned int x = 0; x < cells; ++x) {
                const unsigned int a = z * row + x;
                const unsigned int b = a + 1;
                const unsigned int c = a + row;
                const unsigned int d = c + 1;
                // Counter-clockwise from above so lighting normals face the sky.
                indices.insert(indices.end(), {a, c, b, b, c, d});
            }
        }
        return Mesh(std::move(vertices), std::move(indices));
    }
    static void setModel(Shader& s, const glm::mat4& m) {
        s.setMat4("model",m);
        s.setMat3("normalMatrix",glm::mat3(glm::transpose(glm::inverse(m))));
    }
};
