#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include "Shader.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

// Gestion du mode filaire avec la touche F
bool wireframeMode = false;

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
    if (key == GLFW_KEY_F && action == GLFW_PRESS) {
        wireframeMode = !wireframeMode;
        if (wireframeMode) {
            glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
            std::cout << "Mode filaire ON\n";
        }
        else {
            glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
            std::cout << "Mode filaire OFF\n";
        }
    }
}

int main() {
    if (!glfwInit()) {
        std::cout << "Échec initialisation GLFW\n";
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "TP2 OpenGL - Niveau 6", NULL, NULL);
    if (window == NULL) {
        std::cout << "Échec création fenêtre GLFW\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, key_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Échec initialisation GLAD\n";
        return -1;
    }

    Shader ourShader("shaders/triangle.vert", "shaders/triangle.frag");

    // --- FORME 1 : Base (4 sommets, 6 indices) ---
    float baseVertices[] = {
         0.4f, -0.2f, 0.0f,  0.2f, 0.6f, 0.9f,  // 0: Bas Droit
         0.4f, -0.7f, 0.0f,  0.1f, 0.4f, 0.8f,  // 1: Haut Droit
        -0.4f, -0.7f, 0.0f,  0.1f, 0.4f, 0.8f,  // 2: Haut Gauche
        -0.4f, -0.2f, 0.0f,  0.2f, 0.6f, 0.9f   // 3: Bas Gauche
    };
    unsigned int baseIndices[] = { 0, 1, 3, 1, 2, 3 };

    // --- FORME 2 : Toit / Pointe (3 sommets, 3 indices) ---
    float roofVertices[] = {
         0.0f,  0.4f, 0.0f,  0.9f, 0.3f, 0.2f,  // 4: Sommet haut
         0.5f, -0.2f, 0.0f,  0.8f, 0.2f, 0.1f,  // 5: Bas Droit
        -0.5f, -0.2f, 0.0f,  0.8f, 0.2f, 0.1f   // 6: Bas Gauche
    };
    unsigned int roofIndices[] = { 0, 1, 2 };

    // --- FORME 3 : Porte / Élément central (4 sommets, 6 indices -> Total = 11 sommets) ---
    float doorVertices[] = {
         0.15f, -0.2f, 0.0f,  1.0f, 0.9f, 0.2f,
         0.15f, -0.5f, 0.0f,  1.0f, 0.7f, 0.1f,
        -0.15f, -0.5f, 0.0f,  1.0f, 0.7f, 0.1f,
        -0.15f, -0.2f, 0.0f,  1.0f, 0.9f, 0.2f
    };
    unsigned int doorIndices[] = { 0, 1, 3, 1, 2, 3 };

    // --- Configuration VAO/VBO/EBO Forme 1 ---
    unsigned int VAO1, VBO1, EBO1;
    glGenVertexArrays(1, &VAO1); glGenBuffers(1, &VBO1); glGenBuffers(1, &EBO1);
    glBindVertexArray(VAO1);
    glBindBuffer(GL_ARRAY_BUFFER, VBO1);
    glBufferData(GL_ARRAY_BUFFER, sizeof(baseVertices), baseVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO1);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(baseIndices), baseIndices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // --- Configuration VAO/VBO/EBO Forme 2 ---
    unsigned int VAO2, VBO2, EBO2;
    glGenVertexArrays(1, &VAO2); glGenBuffers(1, &VBO2); glGenBuffers(1, &EBO2);
    glBindVertexArray(VAO2);
    glBindBuffer(GL_ARRAY_BUFFER, VBO2);
    glBufferData(GL_ARRAY_BUFFER, sizeof(roofVertices), roofVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO2);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(roofIndices), roofIndices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // --- Configuration VAO/VBO/EBO Forme 3 ---
    unsigned int VAO3, VBO3, EBO3;
    glGenVertexArrays(1, &VAO3); glGenBuffers(1, &VBO3); glGenBuffers(1, &EBO3);
    glBindVertexArray(VAO3);
    glBindBuffer(GL_ARRAY_BUFFER, VBO3);
    glBufferData(GL_ARRAY_BUFFER, sizeof(doorVertices), doorVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO3);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(doorIndices), doorIndices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    // Boucle de rendu
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.15f, 0.15f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ourShader.use();

        // Envoi du temps pour l'animation
        float timeValue = (float)glfwGetTime();
        ourShader.setFloat("u_time", timeValue);

        // Dessin des 3 formes
        glBindVertexArray(VAO1);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glBindVertexArray(VAO2);
        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);

        glBindVertexArray(VAO3);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Nettoyage mémoire
    glDeleteVertexArrays(1, &VAO1); glDeleteBuffers(1, &VBO1); glDeleteBuffers(1, &EBO1);
    glDeleteVertexArrays(1, &VAO2); glDeleteBuffers(1, &VBO2); glDeleteBuffers(1, &EBO2);
    glDeleteVertexArrays(1, &VAO3); glDeleteBuffers(1, &VBO3); glDeleteBuffers(1, &EBO3);

    glfwTerminate();
    return 0;
}