// ---------------------------------------------------------------
// Transform.h - Hiérarchie de transformations sur 3 niveaux
// Phare : Tour (parent) -> Lanterne (enfant) -> Mecanisme de faisceau (petit-enfant)
// ---------------------------------------------------------------
#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>
#include <memory>

class Transform
{
public:
    Transform(const glm::vec3& position = glm::vec3(0.0f),
              const glm::vec3& rotation = glm::vec3(0.0f),
              const glm::vec3& scale = glm::vec3(1.0f))
        : localPosition(position)
        , localRotation(rotation)
        , localScale(scale)
        , parent(nullptr)
    {
    }

    // Position, rotation et echelle locales
    glm::vec3 localPosition;
    glm::vec3 localRotation;   // en radians (Euler)
    glm::vec3 localScale;

    // Parent
    Transform* parent;

    // Enfants
    std::vector<Transform*> children;

    void addChild(Transform* child)
    {
        if (child)
        {
            child->parent = this;
            children.push_back(child);
        }
    }

    // Calcul de la matrice de transformation locale
    glm::mat4 getLocalMatrix() const
    {
        glm::mat4 m(1.0f);
        m = glm::translate(m, localPosition);

        // Rotation ZYX (Euler angles)
        m = glm::rotate(m, localRotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
        m = glm::rotate(m, localRotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
        m = glm::rotate(m, localRotation.x, glm::vec3(1.0f, 0.0f, 0.0f));

        m = glm::scale(m, localScale);
        return m;
    }

    // Calcul de la matrice mondiale (compose avec le parent)
    glm::mat4 getWorldMatrix() const
    {
        glm::mat4 localMatrix = getLocalMatrix();

        if (parent)
            return parent->getWorldMatrix() * localMatrix;
        return localMatrix;
    }

    // Obtenir la position mondiale
    glm::vec3 getWorldPosition() const
    {
        return glm::vec3(getWorldMatrix()[3]);
    }

    // Obtenir la direction (axe Z) en coordonnees mondiales
    glm::vec3 getWorldForward() const
    {
        return glm::normalize(glm::vec3(getWorldMatrix() * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f)));
    }
};

// Hierarchie specifique au phare
class LighthouseTransforms
{
public:
    Transform tower;      // Parent : tour du phare
    Transform lantern;    // Enfant : salle de la lanterne
    Transform beam;       // Petit-enfant : mecanisme du faisceau

    LighthouseTransforms()
        : tower(glm::vec3(-3.5f, 0.0f, -1.0f))
        , lantern(glm::vec3(0.0f, 10.0f, 0.0f))
        , beam(glm::vec3(0.0f, 0.5f, 0.0f))
    {
        tower.addChild(&lantern);
        lantern.addChild(&beam);
    }

    void updateBeamRotation(float timeInSeconds)
    {
        // Le faisceau tourne autour de l'axe Y
        beam.localRotation.y = timeInSeconds * 2.0f;  // 2 radians par seconde
    }

    glm::vec3 getBeamWorldPosition() const
    {
        return beam.getWorldPosition();
    }

    glm::vec3 getBeamWorldDirection() const
    {
        return beam.getWorldForward();
    }
};

