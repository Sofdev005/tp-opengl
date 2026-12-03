#pragma once
#include "Shader.h"
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <cstddef>
#include <vector>

class Rain {
    struct Drop { glm::vec3 position; float seed; };
public:
    Rain() : shader("shaders/rain.vert", "shaders/rain.frag") {
        constexpr int count = 2700;
        std::vector<Drop> drops;
        drops.reserve(count);
        unsigned int state = 0x48a31u;
        auto random = [&]() {
            state = state * 1664525u + 1013904223u;
            return static_cast<float>((state >> 8) & 0x00ffffffu) / 16777215.0f;
        };
        for (int i = 0; i < count; ++i)
            drops.push_back({glm::vec3((random() - 0.5f) * 52.0f,
                                       (random() - 0.5f) * 34.0f,
                                       (random() - 0.5f) * 52.0f), random() * 80.0f});
        dropCount = static_cast<GLsizei>(drops.size());
        glGenVertexArrays(1, &vao); glGenBuffers(1, &vbo);
        glBindVertexArray(vao); glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(drops.size() * sizeof(Drop)),
                     drops.data(), GL_STATIC_DRAW);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Drop), (void*)offsetof(Drop, position));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(1, 1, GL_FLOAT, GL_FALSE, sizeof(Drop), (void*)offsetof(Drop, seed));
        glBindVertexArray(0);
    }
    ~Rain() { if (vbo) glDeleteBuffers(1, &vbo); if (vao) glDeleteVertexArrays(1, &vao); }
    Rain(const Rain&) = delete; Rain& operator=(const Rain&) = delete;

    void draw(const glm::vec3& camera, const glm::mat4& view,
              const glm::mat4& projection, float time) {
        shader.use();
        shader.setMat4("view", view); shader.setMat4("projection", projection);
        shader.setFloat("time", time); shader.setVec3("cameraPos", camera);
        glEnable(GL_PROGRAM_POINT_SIZE); glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        glBindVertexArray(vao); glDrawArrays(GL_POINTS, 0, dropCount); glBindVertexArray(0);
        glDepthMask(GL_TRUE); glDisable(GL_BLEND); glDisable(GL_PROGRAM_POINT_SIZE);
    }
private:
    GLuint vao = 0, vbo = 0;
    GLsizei dropCount = 0;
    Shader shader;
};
