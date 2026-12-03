// ---------------------------------------------------------------
// Lighting.h - Structures et donnees pour le systeme d'eclairage
// Supporte :
//  - Lumiere directionnelle (lune)
//  - Lumiere ponctuelle (cabane)
//  - Projecteur (faisceau du phare)
// ---------------------------------------------------------------
#pragma once

#include <glm/glm.hpp>

struct DirectionalLight
{
    glm::vec3 direction;      // Direction VERS la lumiere
    glm::vec3 color;
    float     intensity;
    bool      active;

    DirectionalLight()
        : direction(glm::normalize(glm::vec3(-0.4f, 1.0f, 0.3f)))
        , color(0.9f, 0.95f, 1.0f)
        , intensity(0.55f)
        , active(true)
    {
    }
};

struct PointLight
{
    glm::vec3 position;
    glm::vec3 color;
    float     intensity;
    float     range;           // Distance maximale d'attenuation
    bool      active;

    PointLight()
        : position(0.0f, 0.0f, 0.0f)
        , color(1.0f, 0.85f, 0.5f)
        , intensity(1.0f)
        , range(15.0f)
        , active(true)
    {
    }

    // Calcul de l'attenuation selon la distance (formule classique)
    float calculeAttenuation(float distance) const
    {
        float r = distance / range;
        r = glm::clamp(r, 0.0f, 1.0f);
        return (1.0f - r * r);
    }
};

struct Spotlight
{
    glm::vec3 position;
    glm::vec3 direction;      // Direction du projecteur (normalisee)
    glm::vec3 color;
    float     intensity;
    float     cutoff;         // Angle de coupure (en radians)
    float     outerCutoff;    // Angle de transition douce (en radians)
    float     range;
    bool      active;

    Spotlight()
        : position(0.0f, 0.0f, 0.0f)
        , direction(0.0f, -1.0f, 0.0f)
        , color(1.0f, 0.95f, 0.8f)
        , intensity(8.0f)
        , cutoff(glm::radians(25.0f))
        , outerCutoff(glm::radians(34.0f))
        , range(85.0f)
        , active(true)
    {
    }

    float calculeAttenuation(float distance) const
    {
        float r = distance / range;
        r = glm::clamp(r, 0.0f, 1.0f);
        return (1.0f - r * r);
    }
};

struct FogSettings
{
    bool      enabled;
    float     density;        // Entre 0.0 et 1.0
    float     near;           // Distance minimale du brouillard
    float     far;            // Distance maximale du brouillard
    glm::vec3 color;

    FogSettings()
        : enabled(true)
        , density(0.022f)
        , near(8.0f)
        , far(170.0f)
        , color(0.08f, 0.12f, 0.20f)
    {
    }
};

struct Material
{
    glm::vec3 ambient;
    glm::vec3 diffuse;
    glm::vec3 specular;
    float     shininess;

    Material()
        : ambient(0.1f, 0.1f, 0.1f)
        , diffuse(0.8f, 0.8f, 0.8f)
        , specular(0.5f, 0.5f, 0.5f)
        , shininess(32.0f)
    {
    }
};



