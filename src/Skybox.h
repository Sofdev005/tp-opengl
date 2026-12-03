#pragma once
#include "Mesh.h"
#include "Primitives.h"
#include "Shader.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Skybox {
public:
    Skybox() : cube(makeCube()), shader("shaders/skybox.vert", "shaders/skybox.frag") { }
    void dessiner(const glm::mat4& projection, const glm::mat4& view, float time) {
        shader.use();
        shader.setMat4("view", glm::mat4(glm::mat3(view)));
        shader.setMat4("projection", projection);
        shader.setFloat("time", time);
        glDepthFunc(GL_LEQUAL);
        glDepthMask(GL_FALSE);
        glDisable(GL_CULL_FACE);
        cube.dessiner();
        glEnable(GL_CULL_FACE);
        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);
    }
    bool valide() const { return shader.valide(); }
private:
    Mesh cube;
    Shader shader;
    static Mesh makeCube() { auto d=Primitives::cube(); return Mesh(std::move(d.sommets),std::move(d.indices)); }
};
