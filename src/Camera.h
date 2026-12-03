#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

class Camera
{
public:
    enum Direction
    {
        AVANT,
        ARRIERE,
        GAUCHE,
        DROITE,
        HAUT,
        BAS
    };

    glm::vec3 position;

    float vitesse = 5.0f;
    float sensibilite = 0.1f;
    float fov = 45.0f;

    Camera(glm::vec3 positionInitiale = glm::vec3(0.0f, 2.0f, 8.0f))
        : position(positionInitiale)
    {
        recalculer();
    }

    glm::mat4 matriceVue() const
    {
        return glm::lookAt(position, position + direction, haut);
    }

    glm::mat4 matriceProjection(float aspectRatio) const
    {
        return glm::perspective(
            glm::radians(fov),
            aspectRatio,
            0.1f,
            500.0f
        );
    }

    void clavier(Direction directionMouvement, float deltaTime)
    {
        float distance = vitesse * deltaTime;

        switch (directionMouvement)
        {
        case AVANT:
            position += direction * distance;
            break;

        case ARRIERE:
            position -= direction * distance;
            break;

        case GAUCHE:
            position -= droite * distance;
            break;

        case DROITE:
            position += droite * distance;
            break;

        case HAUT:
            position += glm::vec3(0.0f, 1.0f, 0.0f) * distance;
            break;

        case BAS:
            position -= glm::vec3(0.0f, 1.0f, 0.0f) * distance;
            break;
        }
    }

    void souris(float dx, float dy, bool clampPitch = true)
    {
        dx *= sensibilite;
        dy *= sensibilite;

        yaw += dx;
        pitch += dy;

        if (clampPitch)
        {
            pitch = std::clamp(pitch, -89.0f, 89.0f);
        }

        recalculer();
    }

    void molette(float offset)
    {
        fov -= offset;
        fov = std::clamp(fov, 1.0f, 75.0f);
    }

private:
    glm::vec3 direction;
    glm::vec3 droite;
    glm::vec3 haut;
    glm::vec3 mondeHaut = glm::vec3(0.0f, 1.0f, 0.0f);

    float yaw = -90.0f;
    float pitch = 0.0f;

    void recalculer()
    {
        glm::vec3 nouvelleDirection;

        nouvelleDirection.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        nouvelleDirection.y = sin(glm::radians(pitch));
        nouvelleDirection.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

        direction = glm::normalize(nouvelleDirection);
        droite = glm::normalize(glm::cross(direction, mondeHaut));
        haut = glm::normalize(glm::cross(droite, direction));
    }
};